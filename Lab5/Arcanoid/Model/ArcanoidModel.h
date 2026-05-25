#pragma once
#include <vector>
#include <algorithm>
#include <cmath>
#include <optional>

#include "IObserver.h"
#include "../../../Utils/Size2D.h"
#include "../../../Utils/Random/Random.h"
#include "Entity/Ball.h"
#include "Entity/Cube.h"
#include "Entity/Racket.h"
#include "Entity/Bonus.h"
#include "Entity/Bullet.h"

class ArcanoidModel
{
public:
    using Field = std::vector<std::vector<std::optional<Cube>>>;
    struct State
    {
        unsigned lives;
        unsigned score;
        unsigned level = 1;

        std::vector<Ball> balls;
        std::vector<Bonus> bonuses;
        std::vector<Bullet> bullets;

        Racket racket;
        Field field;
        Size2D cubeSize;

        double fieldWidth;
        double fieldHeight;
        double fieldSpacing;

        double racketWidthMult = 1.0;
        double ballSpeedMult = 1.0;
        bool canStick = false;
        bool canShoot = false;
    };
    using StatePtr = std::shared_ptr<State>;

    ArcanoidModel(
        unsigned lives,
        Ball ballTemplate,
        Racket racket,
        const unsigned fieldRows,
        const unsigned fieldColumns,
        Size2D cubeSize,
        double fieldWidth,
        double fieldHeight,
        double fieldSpacing
    )
    : m_ballTemplate(ballTemplate),
    m_cubeSize(cubeSize),
    m_fieldSpacing(fieldSpacing),m_initialRows(fieldRows),
    m_initialCols(fieldColumns)
    {
        m_state = std::make_shared<State>(State{
            lives,
            0,
            1,
            {ballTemplate},
            {},
            {},
            racket,
            CreateField(fieldRows, fieldColumns),
            cubeSize,
            fieldWidth,
            fieldHeight,
            fieldSpacing
        });
        m_baseRacketWidth = racket.width;
        ResetBallsAndRacket();
    }

    void Subscribe(IObserver<StatePtr>* observer)
    {
        m_observers.push_back(observer);
        observer->Notify(m_state);
    }

    void Update(const double deltaTime)
    {
        UpdateTimers(deltaTime);
        UpdateBullets(deltaTime);
        UpdateBonuses(deltaTime);
        UpdateBalls(deltaTime);
        CheckLevelComplete();
        Notify();
    }

    void UpdateRacket(double xDelta)
    {
        auto& racket = m_state->racket;
        racket.position.x += xDelta;

        double currentWidth = racket.width * m_state->racketWidthMult;
        double limit = (m_state->fieldWidth / 2.0) - (currentWidth / 2.0);
        racket.position.x = std::clamp(racket.position.x, -limit, limit);
        Notify();
    }

    void Action()
    {
        bool unstuckAny = false;
        for (auto& ball : m_state->balls)
        {
            if (ball.isStuck)
            {
                ball.isStuck = false;
                ball.velocity = {0.0, 10.0};
                unstuckAny = true;
            }
        }

        if (!unstuckAny && m_state->canShoot && m_shootCooldown <= 0.0)
        {
            double racketWidth = m_state->racket.width * m_state->racketWidthMult;
            m_state->bullets.push_back({
                {m_state->racket.position.x - racketWidth / 2 + 0.2, m_state->racket.position.y}
            });
            m_state->bullets.push_back({
                {m_state->racket.position.x + racketWidth / 2 - 0.2, m_state->racket.position.y}
            });
            m_shootCooldown = 0.5;
        }
    }

private:
    std::vector<IObserver<StatePtr>*> m_observers;
    StatePtr m_state;
    Ball m_ballTemplate;
    Size2D m_cubeSize;
    double m_fieldSpacing;
    unsigned m_initialRows;
    unsigned m_initialCols;
    double m_baseRacketWidth;

    double m_speedTimer = 0;
    double m_expandTimer = 0;
    double m_abilityTimer = 0;
    double m_shootCooldown = 0;

    void Notify() const
    {
        for (const auto& observer : m_observers)
        {
            observer->Notify(m_state);
        }
    }

    void UpdateTimers(const double dt)
    {
        if (m_shootCooldown > 0)
        {
            m_shootCooldown -= dt;
        }

        if (m_speedTimer > 0)
        {
            m_speedTimer -= dt;
            if (m_speedTimer <= 0)
            {
                m_state->ballSpeedMult = 1.0;
            }
        }
        if (m_expandTimer > 0)
        {
            m_expandTimer -= dt;
            if (m_expandTimer <= 0)
            {
                m_state->racketWidthMult = 1.0;
            }
        }
        if (m_abilityTimer > 0)
        {
            m_abilityTimer -= dt;
            if (m_abilityTimer <= 0)
            {
                m_state->canShoot = false;
                m_state->canStick = false;
                for(auto& b : m_state->balls)
                {
                    b.isStuck = false;
                }
            }
        }
    }

    void UpdateBullets(const double dt)
    {
        for (auto& b : m_state->bullets)
        {
            b.position.y += b.speed * dt;
        }

        for (auto it = m_state->bullets.begin(); it != m_state->bullets.end();)
        {
            bool destroyed = false;
            if (it->position.y > m_state->fieldHeight)
            {
                destroyed = true;
            }

            if (!destroyed)
            {
                for (unsigned row = 0; row < m_state->field.size() && !destroyed; ++row)
                {
                    for (unsigned column = 0; column < m_state->field[row].size() && !destroyed; ++column)
                    {
                        if (!m_state->field[row][column].has_value()) continue;

                        double cx = -m_state->fieldWidth / 2 + column * (m_cubeSize.width + m_fieldSpacing) + m_cubeSize.width / 2;
                        double cy = m_state->fieldHeight - (row * (m_cubeSize.height + m_fieldSpacing) + m_cubeSize.height / 2);

                        if (std::abs(it->position.x - cx) < (m_cubeSize.width / 2 + it->width / 2) &&
                            std::abs(it->position.y - cy) < (m_cubeSize.height / 2 + it->height / 2))
                        {
                            m_state->field[row][column]->hp--;
                            if (m_state->field[row][column]->hp <= 0)
                            {
                                SpawnBonusIfLucky(cx, cy);
                                m_state->field[row][column] = std::nullopt;
                                m_state->score += 10;
                            }
                            destroyed = true;
                        }
                    }
                }
            }
            if (destroyed)
            {
                it = m_state->bullets.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

    void UpdateBonuses(const double dt)
    {
        auto& racket = m_state->racket;
        double currentRacketWidth = racket.width * m_state->racketWidthMult;

        for (auto it = m_state->bonuses.begin(); it != m_state->bonuses.end();)
        {
            it->position.y -= it->speed * dt;

            bool collected = false;
            if (it->position.y - it->size / 2 <= racket.position.y + racket.height / 2 &&
                it->position.y + it->size / 2 >= racket.position.y - racket.height / 2 &&
                it->position.x >= racket.position.x - currentRacketWidth / 2 &&
                it->position.x <= racket.position.x + currentRacketWidth / 2)
            {
                ApplyBonus(it->type);
                m_state->score += 50;
                collected = true;
            }

            if (collected || it->position.y < 0)
            {
                it = m_state->bonuses.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

    void UpdateBalls(const double dt)
    {
        auto& racket = m_state->racket;
        double currentRacketWidth = racket.width * m_state->racketWidthMult;
        double halfFieldWidth = m_state->fieldWidth / 2;

        for (auto it = m_state->balls.begin(); it != m_state->balls.end();)
        {
            auto& ball = *it;

            if (ball.isStuck)
            {
                ball.position.x = racket.position.x + ball.stuckOffsetX;
                ball.position.y = racket.position.y + racket.height / 2 + ball.radius;
                ++it;
                continue;
            }

            ball.position.x += ball.velocity.x * m_state->ballSpeedMult * dt;
            ball.position.y += ball.velocity.y * m_state->ballSpeedMult * dt;

            // поменять halfFieldWidth и halfFieldHeight на нормальную системную координат

            if (ball.position.x - ball.radius < -halfFieldWidth)
            {
                ball.position.x = -halfFieldWidth + ball.radius;
                ball.velocity.x *= -1;
            }
            else if (ball.position.x + ball.radius > halfFieldWidth)
            {
                ball.position.x = halfFieldWidth - ball.radius;
                ball.velocity.x *= -1;
            }
            else if (ball.position.y + ball.radius > m_state->fieldHeight)
            {
                ball.position.y = m_state->fieldHeight - ball.radius;
                ball.velocity.y *= -1;
            }

            if (ball.velocity.y < 0 &&
                ball.position.x >= racket.position.x - currentRacketWidth / 2 &&
                ball.position.x <= racket.position.x + currentRacketWidth / 2 &&
                ball.position.y - ball.radius < racket.position.y + racket.height / 2)
            {
                ball.position.y = racket.position.y + racket.height / 2 + ball.radius;

                if (m_state->canStick)
                {
                    ball.isStuck = true;
                    ball.stuckOffsetX = ball.position.x - racket.position.x;
                }
                else
                {
                    ball.velocity.y *= -1;
                    double hitCoef = (ball.position.x - racket.position.x) / (currentRacketWidth / 2);
                    ball.velocity.x = hitCoef * 15;
                }
            }

            bool hitOccurred = false;
            for (unsigned row = 0; row < m_state->field.size() && !hitOccurred; ++row)
            {
                for (unsigned column = 0; column < m_state->field[row].size() && !hitOccurred; ++column)
                {
                    if (!m_state->field[row][column].has_value()) continue;

                    double centerX = -halfFieldWidth + column * (m_cubeSize.width + m_fieldSpacing) + m_cubeSize.width / 2;
                    double centerY = m_state->fieldHeight - (row * (m_cubeSize.height + m_fieldSpacing) + m_cubeSize.height / 2);

                    double closestX = std::clamp(ball.position.x, centerX - m_cubeSize.width / 2, centerX + m_cubeSize.width / 2);
                    double closestY = std::clamp(ball.position.y, centerY - m_cubeSize.height / 2, centerY + m_cubeSize.height / 2);

                    double distanceX = ball.position.x - closestX;
                    double distanceY = ball.position.y - closestY;

                    if ((distanceX * distanceX + distanceY * distanceY) <= (ball.radius * ball.radius))
                    {
                        hitOccurred = true;
                        if (std::abs(distanceX) > std::abs(distanceY))
                        {
                            ball.velocity.x *= -1;
                        }
                        else
                        {
                            ball.velocity.y *= -1;
                        }

                        m_state->field[row][column]->hp--;
                        m_state->score += 10;

                        if (m_state->field[row][column]->hp <= 0)
                        {
                            SpawnBonusIfLucky(centerX, centerY);
                            m_state->field[row][column] = std::nullopt;
                        }
                    }
                }
            }

            if (ball.position.y < 0)
            {
                it = m_state->balls.erase(it);
            }
            else
            {
                ++it;
            }
        }

        if (m_state->balls.empty())
        {
            m_state->lives--;
            if (m_state->lives > 0)
            {
                ResetBallsAndRacket();
            }
        }
    }

    void ApplyBonus(const BonusType type)
    {
        switch(type)
        {
            case BonusType::LIFE:
                m_state->lives++;
                break;
            case BonusType::SLOW:
                m_state->ballSpeedMult = 0.6;
                m_speedTimer = 15.0;
                break;
            case BonusType::FAST:
                m_state->ballSpeedMult = 1.4;
                m_speedTimer = 15.0;
                break;
            case BonusType::EXPAND:
                m_state->racketWidthMult = 1.5;
                m_expandTimer = 15.0;
                break;
            case BonusType::SHRINK:
                m_state->racketWidthMult = 0.6;
                m_expandTimer = 15.0;
                break;
            case BonusType::STICKY:
                m_state->canStick = true;
                m_state->canShoot = false;
                m_abilityTimer = 15.0;
                break;
            case BonusType::SHOOT:
                m_state->canShoot = true;
                m_state->canStick = false;
                m_abilityTimer = 15.0;
                break;
            case BonusType::TRIPLE:
                SplitBalls();
                break;
        }
    }

    void SplitBalls()
    {
        size_t currentCount = m_state->balls.size();
        for (size_t i = 0; i < currentCount; ++i)
        {
            Ball b1 = m_state->balls[i];
            Ball b2 = m_state->balls[i];
            b1.velocity.x -= 3.0;
            b1.isStuck = false;
            b2.velocity.x += 3.0;
            b2.isStuck = false;
            m_state->balls.push_back(b1);
            m_state->balls.push_back(b2);
        }
    }

    void SpawnBonusIfLucky(double x, double y)
    {
        if (Random::GetRandomInt(1, 100) <= 25)
        {
            const auto type = static_cast<BonusType>(Random::GetRandomInt(0, 7));
            m_state->bonuses.push_back({{x, y}, type});
        }
    }

    void CheckLevelComplete()
    {
        for (const auto& row : m_state->field)
        {
            for (const auto& cube : row)
            {
                if (cube.has_value())
                {
                    return;
                }
            }
        }
        m_state->level++;
        m_state->field = CreateField(m_initialRows + m_state->level - 1, m_initialCols);
        ResetBallsAndRacket();
    }

    static Field CreateField(const unsigned rowsCount, const unsigned columnsCount)
    {
        Field field;
        field.reserve(rowsCount);
        for (unsigned r = 0; r < rowsCount; ++r)
        {
            std::vector<std::optional<Cube>> row;
            row.reserve(columnsCount);
            for (unsigned c = 0; c < columnsCount; ++c)
            {
                auto color = static_cast<CubeColor>(Random::GetRandomInt(0, CubeColorsCount - 1));
                unsigned hp = (color == CubeColor::BLACK || color == CubeColor::WHITE) ? 2 : 1;
                row.emplace_back(Cube{color, hp});
            }
            field.emplace_back(std::move(row));
        }
        return field;
    }

    void ResetBallsAndRacket()
    {
        m_state->racket.position = {0.0, 1.0};
        m_state->racketWidthMult = 1.0;
        m_state->ballSpeedMult = 1.0;
        m_state->canStick = false;
        m_state->canShoot = false;
        m_state->bonuses.clear();
        m_state->bullets.clear();

        Ball startBall;
        startBall.radius = m_ballTemplate.radius;
        startBall.position = {0.0, 2.0};
        startBall.velocity = {0.0, 10.0};
        startBall.isStuck = true;
        startBall.stuckOffsetX = 0.0;

        m_state->balls = {startBall};
    }
};