#pragma once
#include "BaseEntity.h"
#include "../Vector2f.h"

class Bullet : public BaseEntity
{
public:
    Bullet(const Vector2f& position, const Vector2f& velocity)
    {
        m_position = position;
        m_velocity = velocity;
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

    void SetLifeTime(float lifeTime)
    {
        m_lifeTime = lifeTime;
    }

private:
    float m_lifeTime = 60.0f;
};