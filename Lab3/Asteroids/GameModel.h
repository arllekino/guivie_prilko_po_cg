#pragma once
#include <vector>
#include <algorithm>
#include "Entity/Asteroid.h"
#include "Entity/Bullet.h"
#include "Entity/Particle.h"
#include "Entity/Ship.h"
#include "../../Utils/Random.h"

class GameModel
{
public:
    enum class GameState
    {
        PLAYING, GAME_OVER
    };

    enum class GameEvent
    {
        PLAYER_FIRED,
        ASTEROID_DESTROYED,
        SHIP_DESTROYED
    };


    GameModel(const int width, const int height)
        : m_screenWidth(width),
        m_screenHeight(height),
        m_state(GameState::PLAYING)
    {
    }

    void Init()
    {
        Reset();
    }

    void CommandThrust(bool isThrusting)
    {
        if(m_ship.IsAlive())
        {
            m_ship.SetThrusting(isThrusting);
        }
    }

    void CommandRotateLeft(bool isRotating)
    {
        if(m_ship.IsAlive())
        {
            m_ship.SetRotatingLeft(isRotating);
        }
    }

    void CommandRotateRight(bool isRotating)
    {
        if(m_ship.IsAlive())
        {
            m_ship.SetRotatingRight(isRotating);
        }
    }

    void CommandFire()
    {
        if (m_state == GameState::PLAYING && m_ship.IsAlive())
        {
            m_events.push_back(GameEvent::PLAYER_FIRED);
            Vector2f bulletPos = Transform(Vector2f(1.0f, 0.0f), m_ship.GetPosition(), m_ship.GetAngle(), 15.0f);
            Vector2f bulletVel(std::cos(m_ship.GetAngle()) * 8.0f, std::sin(m_ship.GetAngle()) * 8.0f);
            m_bullets.emplace_back(bulletPos, bulletVel);
        }
    }

    void CommandRestart()
    {
        if (m_state == GameState::GAME_OVER)
        {
            Reset();
        }
    }

    void Update(const float deltaTime)
    {
        if (m_state == GameState::GAME_OVER) return;

        m_ship.Update(deltaTime, m_screenWidth, m_screenHeight);

        if (m_ship.IsAlive() && m_ship.IsThrusting())
        {
            const float fireAngle = m_ship.GetAngle() + static_cast<float>(M_PI) + Random::GetRandomFloat(0.0f, 1.0f) - 0.5f;
            Vector2f fireVel = { std::cos(fireAngle) * 2.0f, std::sin(fireAngle) * 2.0f };
            m_particles.emplace_back(
                Transform(Vector2f(-0.5f, 0.0f), m_ship.GetPosition(), m_ship.GetAngle(), 15.0f), fireVel, 0.2f
            );
        }

        UpdateAsteroids(deltaTime);
        UpdateBullets(deltaTime);
        UpdateParticles(deltaTime);
        CheckCollisions();

        if (m_asteroids.empty())
        {
            for (int i = 0; i < 5; ++i)
            {
                m_asteroids.emplace_back(
                    Vector2f(
                        static_cast<float>(Random::GetRandomInt(0, m_screenWidth)),
                        static_cast<float>(Random::GetRandomInt(0, 100))
                    ), 3
                );
            }
        }
    }

    int GetScore() const
    {
        return m_score;
    }

    int GetLives() const
    {
        return m_lives;
    }

    GameState GetState() const
    {
        return m_state;
    }

    const Ship& GetShip() const
    {
        return m_ship;
    }

    const std::vector<Asteroid>& GetAsteroids() const
    {
        return m_asteroids;
    }

    const std::vector<Bullet>& GetBullets() const
    {
        return m_bullets;
    }

    const std::vector<Particle>& GetParticles() const
    {
        return m_particles;
    }

    std::vector<GameEvent> ConsumeEvents()
    {
        auto events = std::move(m_events);
        m_events.clear();
        return events;
    }
private:
    int m_screenWidth;
    int m_screenHeight;
    int m_score{};
    int m_lives{};
    GameState m_state;
    std::vector<GameEvent> m_events;

    Ship m_ship;
    std::vector<Asteroid> m_asteroids;
    std::vector<Bullet> m_bullets;
    std::vector<Particle> m_particles;

    void Reset()
    {
        m_score = 0;
        m_lives = 3;
        m_state = GameState::PLAYING;
        m_ship = Ship();
        m_ship.SetPosition(Vector2f(static_cast<float>(m_screenWidth) / 2.0f, static_cast<float>(m_screenHeight) / 2.0f));

        m_asteroids.clear();
        m_bullets.clear();
        m_particles.clear();

        for (int i = 0; i < 4; i++)
        {
            m_asteroids.emplace_back(
                Vector2f(static_cast<float>(Random::GetRandomInt(0, m_screenWidth)), 0.0f), 3
            );
        }
    }

    void SpawnExplosion(Vector2f pos)
    {
        for (int i = 0; i < 10; ++i)
        {
            float ang = Random::GetRandomFloat(0.0f, 360.0f) * static_cast<float>(M_PI) / 180.0f;
            float spd = Random::GetRandomFloat(0.0f, 2.0f);
            float lifetime = 30.0f;
            m_particles.emplace_back(pos, Vector2f(std::cos(ang) * spd, std::sin(ang) * spd), lifetime);
        }
    }

    void CheckCollisions()
    {
        std::vector<Asteroid> newAsteroids;

        for (auto& asteroid : m_asteroids)
        {
            bool destroyed = false;

            for (auto& bullet : m_bullets)
            {
                if (bullet.GetLifeTime() > 0 && asteroid.ContainsPoint(bullet.GetPosition()))
                {
                    destroyed = true;
                    bullet.SetLifeTime(0);
                    m_score += static_cast<int>(asteroid.GetSize()) * 100;
                    break;
                }
            }

            if (!destroyed && m_ship.IsAlive())
            {
                const auto shipShape = m_ship.GetShape();
                for (const auto& pt : shipShape)
                {
                    Vector2f worldPt = Transform(pt, m_ship.GetPosition(), m_ship.GetAngle(), 15.0f);
                    if (asteroid.ContainsPoint(worldPt))
                    {
                        destroyed = true;
                        m_ship.Die();
                        m_lives--;
                        m_events.push_back(GameEvent::SHIP_DESTROYED);
                        SpawnExplosion(m_ship.GetPosition());
                        if (m_lives <= 0) m_state = GameState::GAME_OVER;
                        break;
                    }
                }
            }

            if (destroyed)
            {
                SpawnExplosion(asteroid.GetPosition());
                if (static_cast<int>(asteroid.GetSize()) > 1)
                {
                    newAsteroids.emplace_back(asteroid.GetPosition(), asteroid.GetSize() - 1);
                    newAsteroids.emplace_back(asteroid.GetPosition(), asteroid.GetSize() - 1);
                }
                asteroid.SetSize(0);
                m_events.push_back(GameEvent::ASTEROID_DESTROYED);
            }
        }

        m_asteroids.erase(std::remove_if(m_asteroids.begin(), m_asteroids.end(),
            [](const Asteroid& a) { return a.GetSize() == 0; }), m_asteroids.end());
        m_asteroids.insert(m_asteroids.end(), newAsteroids.begin(), newAsteroids.end());
    }

    void UpdateAsteroids(const float deltaTime)
    {
        for (auto& asteroid : m_asteroids)
        {
            asteroid.Update(deltaTime, m_screenWidth, m_screenHeight);
        }
    }

    void UpdateBullets(const float deltaTime)
    {
        for (auto& bullet : m_bullets)
        {
            bullet.Update(deltaTime, m_screenWidth, m_screenHeight);
        }
        m_bullets.erase(std::ranges::remove_if(
            m_bullets, [](const Bullet& b) {
                return b.GetLifeTime() <= 0;
            }).begin(), m_bullets.end()
        );
    }

    void UpdateParticles(const float deltaTime)
    {
        for (auto& particle : m_particles)
        {
            particle.Update(deltaTime, m_screenWidth, m_screenHeight);
        }
        m_particles.erase(std::ranges::remove_if(
            m_particles, [](const Particle& p) {
                return p.GetLifeTime() <= 0;
            }).begin(), m_particles.end()
        );
    }
};