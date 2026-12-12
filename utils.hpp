#pragma once

#include <cstdint>
#include <random>

struct Gifts
{
    int8_t heals;
    int16_t cartridges;
    Gifts(int8_t heals, int16_t cartridges) : heals(heals), cartridges(cartridges) {}
};

inline int8_t generateRandomIntFromOneToThree() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution dist(1, 3);

    return static_cast<int8_t>(dist(gen));
}