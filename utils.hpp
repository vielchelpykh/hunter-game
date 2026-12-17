/**
 * @file utils.hpp
 * @brief Contains utility structures and functions used throughout the game.
 *
 * Provides the Gifts structure for storing health and cartridge bonuses
 * and a function for generating random integers within a specified interval.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */


#pragma once


#include <cstdint>
#include <random>
#include <queue>


/**
 * @struct Gifts
 * @brief Stores the amount of health and cartridges provided as gifts.
 *
 * Contains the number of health points and cartridges that can be
 * given to the hunter.
 */
struct Gifts
{
    int8_t heals = 0;
    int16_t cartridges = 0;
    Gifts(int8_t heals, int16_t cartridges) : heals(heals), cartridges(cartridges) {}
};


/**
 * @brief Generates a random integer within the specified interval.
 *
 * Uses a Mersenne Twister random number generator and a uniform
 * integer distribution. The interval includes both the start
 * and end values.
 *
 * If the start value is greater than the end value, returns -1.
 *
 * @param start Lower boundary of the interval.
 * @param end Upper boundary of the interval.
 * @return Random integer within the specified interval,
 *         or -1 if the interval is invalid.
 */
inline int8_t generateRandomIntFromInterval(int start, int end) {
    if (start > end) return -1;
    
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution dist(start, end);

    return static_cast<int8_t>(dist(gen));
}