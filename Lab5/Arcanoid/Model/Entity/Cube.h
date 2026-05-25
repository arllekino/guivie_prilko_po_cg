#pragma once

constexpr unsigned CubeColorsCount = 7;
enum class CubeColor
{
    RED = 0,
    GREEN,
    BLUE,
    WHITE,
    BLACK,
    YELLOW,
    PINK
};

struct Cube
{
    CubeColor color;
    unsigned hp;
};