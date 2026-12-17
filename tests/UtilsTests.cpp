
#include "utils.hpp"

#include <cassert>
#include <iostream>

void testGiftsConstructor() {
    Gifts gifts(2, 15);

    assert(gifts.heals == 2);
    assert(gifts.cartridges == 15);

    std::cout << "Gifts constructor tests passed\n";
}

void testGiftsZeroValues() {
    Gifts gifts(0, 0);

    assert(gifts.heals == 0);
    assert(gifts.cartridges == 0);

    std::cout << "Gifts zero values tests passed\n";
}

void testGenerateRandomIntFromInterval() {
    for (int i = 0; i < 1000; ++i) {
        int8_t number = generateRandomIntFromInterval(2, 10);

        assert(number >= 2);
        assert(number <= 10);
    }

    std::cout << "Random interval tests passed\n";
}

void testGenerateRandomIntFromIntervalBoundaries() {
    assert(generateRandomIntFromInterval(5, 5) == 5);
    assert(generateRandomIntFromInterval(0, 0) == 0);
    assert(generateRandomIntFromInterval(-5, -5) == -5);

    std::cout << "Random interval boundary tests passed\n";
}

void testGenerateRandomIntFromInvalidInterval() {
    assert(generateRandomIntFromInterval(10, 2) == -1);
    assert(generateRandomIntFromInterval(5, 4) == -1);

    std::cout << "Invalid random interval tests passed\n";
}

int main() {
    std::cout << "\n----->>> Utils tests passed!\n\n\n";

    testGiftsConstructor();
    testGiftsZeroValues();
    testGenerateRandomIntFromInterval();
    testGenerateRandomIntFromIntervalBoundaries();
    testGenerateRandomIntFromInvalidInterval();

    std::cout << "\n----->>> All Utils tests passed!\n\n\n";

    return 0;
}
