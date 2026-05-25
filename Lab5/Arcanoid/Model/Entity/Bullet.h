#pragma once
#include "../../../../Utils/Position2D.h"

struct Bullet
{
    Position2D position;
    double width = 0.2;
    double height = 0.6;
    double speed = 15.0;
};