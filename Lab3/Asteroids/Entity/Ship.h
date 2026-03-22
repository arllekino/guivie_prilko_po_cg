#pragma once
#include "BaseEntity.h"
#include <vector>

class Ship : public BaseEntity
{
public:
    Ship()
    {
        m_vertices = {
            Vector2f(1, 0),
            Vector2f(-0.5, -0.5),
            Vector2f(-0.2, 0),
            Vector2f(-0.5, 0.5)
        };
        m_angle = -static_cast<float>(M_PI) / 2.0f;
    }

    void SetPosition(const Vector2f pos) { m_position = pos; }
    [[nodiscard]] Vector2f GetPosition() const { return m_position; }
    [[nodiscard]] bool IsAlive() const { return m_isAlive; }
    [[nodiscard]] float GetAngle() const { return m_angle; }
    [[nodiscard]] const std::vector<Vector2f>& GetShape() const { return m_vertices; }
    [[nodiscard]] bool IsThrusting() const { return m_thrusting; }

    void SetThrusting(const bool thrust) { m_thrusting = thrust; }
    void SetRotatingLeft(const bool rotate) { m_rotatingLeft = rotate; }
    void SetRotatingRight(const bool rotate) { m_rotatingRight = rotate; }

    void Update(const float deltaTime, const int screenWidth, const int screenHeight) override
    {
        if (!m_isAlive)
        {
            m_respawnTimer -= deltaTime;
            if (m_respawnTimer <= 0)
            {
                m_isAlive = true;
                m_position = Vector2f(static_cast<float>(screenWidth) / 2, static_cast<float>(screenHeight) / 2);
                m_velocity = Vector2f(0, 0);
                m_angle = -static_cast<float>(M_PI) / 2.0f;
            }
            return;
        }

        if (m_rotatingLeft) m_rotationVelocity += 0.01f * deltaTime;
        if (m_rotatingRight) m_rotationVelocity -= 0.01f * deltaTime;

        if (m_thrusting) {
            m_velocity.x += std::cos(m_angle) * 0.1f * deltaTime;
            m_velocity.y += std::sin(m_angle) * 0.1f * deltaTime;
        }

        m_angle += m_rotationVelocity * deltaTime;
        m_position += m_velocity * deltaTime;

        m_velocity = m_velocity * (1.0f - 0.01f * deltaTime);
        m_rotationVelocity = m_rotationVelocity * (1.0f - 0.1f * deltaTime);

        WrapScreen(screenWidth, screenHeight);
    }

    void Die()
    {
        m_isAlive = false;
        m_respawnTimer = 60.0f;
    }

private:
    float m_angle = 0.0f;
    float m_rotationVelocity = 0.0f;
    bool m_thrusting = false;
    bool m_rotatingLeft = false;
    bool m_rotatingRight = false;
    bool m_isAlive = true;
    float m_respawnTimer = 0.0f;
    std::vector<Vector2f> m_vertices;

    void WrapScreen(const int width, const int height)
    {
        if (m_position.x < 0) m_position.x = static_cast<float>(width);
        if (m_position.x > static_cast<float>(width)) m_position.x = 0;
        if (m_position.y < 0) m_position.y = static_cast<float>(height);
        if (m_position.y > static_cast<float>(height)) m_position.y = 0;
    }
};