#pragma once
#include "GameModel.h"
#include "RGBColor.h"
#include <vector>
#include <string>
#include "Vector2f.h"

struct RenderItem
{
    enum class Type { POLYGON, LINE } type;
    std::vector<Vector2f> vertices;
    Vector2f position;
    Vector2f endPosition;
    float angle = 0.0f;
    float scale = 1.0f;
    RGBColor color;
};

class GameViewModel
{
public:
    GameViewModel(int width, int height) : m_model(width, height)
    {
        m_model.Init();
    }

    void OnInputThrust(bool active) { m_model.CommandThrust(active); }
    void OnInputLeft(bool active) { m_model.CommandRotateLeft(active); }
    void OnInputRight(bool active) { m_model.CommandRotateRight(active); }
    void OnInputFire() { m_model.CommandFire(); }
    void OnInputRestart() { m_model.CommandRestart(); }

    void Update(float deltaTime)
    {
        m_model.Update(deltaTime);
    }

    [[nodiscard]] std::string GetWindowTitle() const
    {
        std::string title = "Asteroids | Score: " + std::to_string(m_model.GetScore()) +
                            " | Lives: " + std::to_string(m_model.GetLives());
        if (m_model.GetState() == GameModel::GameState::GAME_OVER)
        {
            title += " GAME OVER - PRESS ENTER";
        }
        return title;
    }

    [[nodiscard]] std::vector<RenderItem> GetRenderItems() const
    {
        std::vector<RenderItem> items;

        for (const auto& a : m_model.GetAsteroids())
        {
            items.push_back({
                RenderItem::Type::POLYGON,
                a.GetVertices(),
                a.GetPosition(),
                {},
                a.GetAngle(),
                static_cast<float>(a.GetSize()) * 15.0f,
                RGBColor(0.5f, 0.5f, 0.5f)
            });
        }

        for (const auto& b : m_model.GetBullets())
        {
            items.push_back({
                RenderItem::Type::LINE,
                {},
                b.GetPosition(),
                b.GetPosition() + b.GetVelocity() * 0.5f,
                0.0f, 1.0f,
                RGBColor(0.7f, 0.7f, 0.0f)
            });
        }

        for (const auto& p : m_model.GetParticles())
        {
            items.push_back({
                RenderItem::Type::LINE,
                {},
                p.GetPosition(),
                p.GetPosition() - p.GetVelocity(),
                0.0f,
                1.0f,
                RGBColor(0.7f, 0.7f, 0.7f)
            });
        }

        const Ship& ship = m_model.GetShip();
        if (ship.IsAlive())
        {
            items.push_back({
                RenderItem::Type::POLYGON,
                ship.GetShape(),
                ship.GetPosition(),
                {},
                ship.GetAngle(),
                15.0f,
                RGBColor(0.5f, 0.5f, 1.0f)
            });
        }

        return items;
    }

    std::vector<GameModel::GameEvent> ConsumeEvents()
    {
        return m_model.ConsumeEvents();
    }

private:
    GameModel m_model;
};