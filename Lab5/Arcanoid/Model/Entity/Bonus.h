#pragma once
#include "../../../../Utils/Position2D.h"

enum class BonusType
{
    LIFE, SLOW, FAST, EXPAND, SHRINK, STICKY, SHOOT, TRIPLE
};

struct Bonus
{
    Position2D position;
    BonusType type;
    double size = 0.6;
    double speed = 5.0;
};