#pragma once

#include <cstdint>
#include <random>
#include <queue>

struct Gifts
{
    int8_t heals = 0;
    int16_t cartridges = 0;
    Gifts(int8_t heals, int16_t cartridges) : heals(heals), cartridges(cartridges) {}
};

inline int8_t generateRandomIntFromInterval(int start, int end) {
    if (start > end) return -1;
    
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution dist(start, end);

    return static_cast<int8_t>(dist(gen));
}