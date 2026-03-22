#pragma once
#include "BaseEntity.h"
#include <vector>
#include <random>

#include "../../../Utils/Random.h"

class Asteroid : public BaseEntity
{
public:
    explicit Asteroid(const Vector2f& pos, const unsigned size)
    {
        m_position = pos;
        m_size = size;

        const float speed = 4.0f - static_cast<float>(size) * 0.5f;
        const float angle = Random::GetRandomFloat(0, 359) * static_cast<float>(M_PI) / 180.0f;
        m_velocity = Vector2f(std::cos(angle) * speed, std::sin(angle) * speed);
        m_rotationSpeed = Random::GetRandomFloat(0, 99) / 1000.0f - 0.05f;

        int points = 8 + Random::GetRandomInt(0, 4);
        for (int i = 0; i < points; i++)
        {
            const float part = i / static_cast<float>(points) * static_cast<float>(M_PI) * 2.0f;
            const float rad = 0.8f + Random::GetRandomFloat(0, 39) / 100.0f;
            m_vertices.push_back(Vector2f(std::cos(part) * rad, std::sin(part) * rad));
        }
    }

    [[nodiscard]] Vector2f GetPosition() const { return m_position; }
    [[nodiscard]] unsigned GetSize() const { return m_size; }
    [[nodiscard]] float GetAngle() const { return m_angle; }
    [[nodiscard]] const std::vector<Vector2f>& GetVertices() const { return m_vertices; }
    void SetSize(const int size) { m_size = size; }

    void Update(const float deltaTime, const int screenWidth, const int screenHeight) override
    {
        m_position += m_velocity * deltaTime;
        m_angle += m_rotationSpeed * deltaTime;

        if (m_position.x < -50) m_position.x = static_cast<float>(screenWidth) + 50;
        if (m_position.x > static_cast<float>(screenWidth) + 50) m_position.x = -50;
        if (m_position.y < -50) m_position.y = static_cast<float>(screenHeight) + 50;
        if (m_position.y > static_cast<float>(screenHeight) + 50) m_position.y = -50;
    }

    [[nodiscard]] bool ContainsPoint(const Vector2f& point) const
    {
        const float scale = static_cast<float>(m_size) * 15.0f;
        for (size_t i = 0; i < m_vertices.size(); i++)
        {
            const Vector2f point1 = Transform(m_vertices[i], m_position, m_angle, scale);
            const Vector2f point2 = Transform(m_vertices[(i + 1) % m_vertices.size()], m_position, m_angle, scale);
            if (PointInTriangle(point, point1, point2, m_position))
            {
                return true;
            }
        }
        return false;
    }

private:
    float m_angle = 0.0f;
    float m_rotationSpeed = 0.0f;
    unsigned m_size;
    std::vector<Vector2f> m_vertices;
};
