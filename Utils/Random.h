#pragma once
#include <random>
#include <__random/random_device.h>

namespace Random
{
    static int GetRandomInt(const int min, const int max)
    {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution distrib(min, max);
        return distrib(gen);
    }

    static float GetRandomFloat(const float min, const float max)
    {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_real_distribution distrib(min, max);
        return distrib(gen);
    }
}
