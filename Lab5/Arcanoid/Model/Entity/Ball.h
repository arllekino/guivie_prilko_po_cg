#pragma once
#include "../../../../Utils/Position2D.h"
#include "../../../../Utils/Vector2D.h"

struct Ball
{
    Position2D position;
    double radius;
    Vector2D velocity;
    bool isStuck = false;
    double stuckOffsetX = 0.0;
};
