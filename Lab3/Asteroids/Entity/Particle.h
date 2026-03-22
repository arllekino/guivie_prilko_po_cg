#pragma once
#include "BaseEntity.h"
#include "../Vector2f.h"

class Particle : public BaseEntity
{
public:
    Particle(const Vector2f& position, const Vector2f& velocity, const float lifeTime)
    {
        m_position = position;
        m_velocity = velocity;
        m_lifeTime = lifeTime;
    }

    void Update(float deltaTime, int screenWidth, int screenHeight) override
    {
        m_position += m_velocity * deltaTime;
        m_lifeTime -= deltaTime;
    }

    [[nodiscard]] float GetLifeTime() const
    {
        return m_lifeTime;
    }

    [[nodiscard]] Vector2f GetPosition() const
    {
        return m_position;
    }

    [[nodiscard]] Vector2f GetVelocity() const
    {
        return m_velocity;
    }

private:
    float m_lifeTime;
};