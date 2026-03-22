#pragma once
#include "../Vector2f.h"

class BaseEntity
{
public:
    virtual void Update(float deltaTime, int screenWidth, int screenHeight) = 0;
    virtual ~BaseEntity() = default;
protected:
    Vector2f m_position{};
    Vector2f m_velocity{};
};