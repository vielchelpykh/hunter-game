
#include "roomsGenerator.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <queue>

void testAddNewRooms() {
    for (int initialTotal = 1; initialTotal <= 100; ++initialTotal) {
        int8_t total = static_cast<int8_t>(initialTotal);
        int8_t type = 0;

        addNewRooms(total, type);

        assert(total >= 0);
        assert(type >= 0);
        assert(total + type == initialTotal);
    }

    int8_t total = 0;
    int8_t type = 4;

    addNewRooms(total, type);

    assert(total == 0);
    assert(type == 4);

    std::cout << "Add new rooms tests passed\n";
}

void testGenerateNumberOfRooms() {
    for (int i = 0; i < 1000; ++i) {
        int8_t number = generateNumberOfRooms();

        assert(number >= 2);
        assert(number <= 10);
    }

    std::cout << "Generate number of rooms tests passed\n";
}

void testGenerateQueueOfRooms(
    SDL_Renderer* renderer,
    const std::shared_ptr<Hunter>& hunter
) {
    for (int numberOfRooms = 2; numberOfRooms <= 10; ++numberOfRooms) {
        auto rooms = generateQueueOfRooms(
            static_cast<int8_t>(numberOfRooms),
            renderer,
            hunter,
            nullptr
        );

        assert(rooms.size() == static_cast<size_t>(numberOfRooms));

        int ordinaryRooms = 0;
        int mysticalRooms = 0;
        int pitRooms = 0;
        int winRooms = 0;

        while (!rooms.empty()) {
            switch (rooms.front()->type()) {
                case RoomType::OrdinaryRoom:
                    ordinaryRooms++;
                    break;

                case RoomType::MyscticalRoom:
                    mysticalRooms++;
                    break;

                case RoomType::PitRoom:
                    pitRooms++;
                    break;

                case RoomType::WinRoom:
                    winRooms++;
                    break;

                default:
                    assert(false && "Unexpected room type");
            }

            rooms.pop();
        }

        assert(ordinaryRooms >= 1);
        assert(winRooms == 1);

        assert(ordinaryRooms + mysticalRooms +
               pitRooms + winRooms == numberOfRooms);
    }

    std::cout << "Generate queue of rooms tests passed\n";
}

int main() {
    std::cout << "\n----->>> RoomsGenerator tests start!\n\n\n";
    
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL initialization error: "
                  << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Surface* surface = SDL_CreateSurface(
        1, 1, SDL_PIXELFORMAT_RGBA32
    );

    assert(surface != nullptr);

    SDL_Renderer* renderer = SDL_CreateSoftwareRenderer(surface);

    assert(renderer != nullptr);

    auto hunter = std::make_shared<Hunter>(renderer, nullptr);

    testAddNewRooms();
    testGenerateNumberOfRooms();
    testGenerateQueueOfRooms(renderer, hunter);

    hunter.reset();

    SDL_DestroyRenderer(renderer);
    SDL_DestroySurface(surface);
    SDL_Quit();

    std::cout << "\n----->>> All RoomsGenerator tests passed!\n\n\n";

    return 0;
}
