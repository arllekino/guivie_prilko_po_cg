#pragma once
#include <valarray>

struct Vector2f
{
    float x, y;

    Vector2f operator+(const Vector2f& rhs) const
    {
        return Vector2f(x + rhs.x, y + rhs.y);
    }

    Vector2f operator-(const Vector2f& rhs) const
    {
        return Vector2f(x - rhs.x, y - rhs.y);
    }

    Vector2f operator*(const float rhs) const
    {
        return Vector2f(x * rhs, y * rhs);
    }

    Vector2f& operator+=(const Vector2f& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        return *this;
    }
};

inline Vector2f Transform(const Vector2f pos1, const Vector2f pos2, const float angle, const float scale)
{
    const auto cos = std::cos(angle);
    const auto sin = std::sin(angle);
    return Vector2f(
        (pos1.x * cos - pos1.y * sin) * scale + pos2.x,
        (pos1.x * sin + pos1.y * cos) * scale + pos2.y
    );
}

inline float Sign(const Vector2f& p1, const Vector2f& p2, const Vector2f& p3)
{
    return (p1.x - p3.x) * (p2.y - p3.y) - (p2.x - p3.x) * (p1.y - p3.y);
}

inline bool PointInTriangle(const Vector2f& pt, const Vector2f& v1, const Vector2f& v2, const Vector2f& v3)
{
    const auto distance1 = Sign(pt, v1, v2);
    const auto distance2 = Sign(pt, v2, v3);
    const auto distance3 = Sign(pt, v3, v1);
    bool hasNeg = (distance1 < 0) || (distance2 < 0) || (distance3 < 0);
    bool hasPos = (distance1 > 0) || (distance2 > 0) || (distance3 > 0);
    return !(hasNeg && hasPos);
}