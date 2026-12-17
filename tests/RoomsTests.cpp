
#include "Rooms.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <memory>
#include <string>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>


void testOrdinaryRoomConstructor(
    SDL_Renderer* renderer,
    std::shared_ptr<Hunter> hunter
) {
    OrdinaryRoom room(hunter, renderer, nullptr, 2);

    assert(room.getNumberOfDoors() == 2);
    assert(room.type() == RoomType::OrdinaryRoom);
    assert(room.getCompound().hunter == hunter);

    auto actions = room.getActions();

    assert(actions.size() == 2);

    for (const auto& action : actions) {
        assert(action == "directly" ||
               action == "left" ||
               action == "right");
    }

    std::cout << "OrdinaryRoom constructor tests passed\n";
}


void testOrdinaryRoomDoors(
    SDL_Renderer* renderer,
    std::shared_ptr<Hunter> hunter
) {
    for (int8_t doors = 1; doors <= 3; ++doors) {
        OrdinaryRoom room(hunter, renderer, nullptr, doors);

        assert(room.getNumberOfDoors() == doors);
        assert(room.getActions().size() == doors);
    }

    // Invalid number of doors should generate a value from 1 to 3.
    OrdinaryRoom room(hunter, renderer, nullptr, 5);

    assert(room.getNumberOfDoors() >= 1);
    assert(room.getNumberOfDoors() <= 3);

    std::cout << "OrdinaryRoom doors tests passed\n";
}


void testOrdinaryRoomInvalidArguments(
    SDL_Renderer* renderer,
    std::shared_ptr<Hunter> hunter
) {
    bool hunterException = false;
    bool rendererException = false;

    try {
        OrdinaryRoom room(nullptr, renderer, nullptr, 1);
    } catch (const std::invalid_argument&) {
        hunterException = true;
    }

    try {
        OrdinaryRoom room(hunter, nullptr, nullptr, 1);
    } catch (const std::invalid_argument&) {
        rendererException = true;
    }

    assert(hunterException);
    assert(rendererException);

    std::cout << "OrdinaryRoom invalid arguments tests passed\n";
}


void testMyscticalRoom(
    SDL_Renderer* renderer,
    std::shared_ptr<Hunter> hunter
) {
    Vampire vampire(renderer, nullptr);

    MyscticalRoom room(hunter, vampire, renderer, nullptr, 2);

    assert(room.type() == RoomType::MyscticalRoom);
    assert(room.getNumberOfDoors() == 2);

    Compound compound = room.getCompound();

    assert(compound.hunter == hunter);
    assert(compound.vampire != nullptr);
    assert(compound.vampire->getHealth() == vampire.getHealth());

    std::cout << "MyscticalRoom tests passed\n";
}


void testPitRoom(
    SDL_Renderer* renderer,
    std::shared_ptr<Hunter> hunter
) {
    PitRoom room(hunter, renderer, nullptr, 3);

    assert(room.type() == RoomType::PitRoom);
    assert(room.getNumberOfDoors() == 3);
    assert(room.getCompound().isPit);
    assert(room.getCompound().hunter == hunter);

    std::cout << "PitRoom tests passed\n";
}


void testWinRoom(
    SDL_Renderer* renderer,
    std::shared_ptr<Hunter> hunter
) {
    WinRoom room(hunter, renderer, nullptr);

    assert(room.type() == RoomType::WinRoom);
    assert(room.getNumberOfDoors() == 1);

    auto actions = room.getActions();

    assert(actions.size() == 1);
    assert(actions.count("directly") == 1);

    std::cout << "WinRoom tests passed\n";
}


void testRoomCopy(
    SDL_Renderer* renderer,
    std::shared_ptr<Hunter> hunter
) {
    OrdinaryRoom original(hunter, renderer, nullptr, 2);
    OrdinaryRoom copy(original);

    assert(copy.getNumberOfDoors() == original.getNumberOfDoors());
    assert(copy.getActions() == original.getActions());
    assert(copy.getCompound().hunter == original.getCompound().hunter);

    PitRoom originalPit(hunter, renderer, nullptr, 1);
    PitRoom copiedPit(originalPit);

    assert(copiedPit.type() == RoomType::PitRoom);
    assert(copiedPit.getNumberOfDoors() == originalPit.getNumberOfDoors());
    assert(copiedPit.getCompound().isPit);

    std::cout << "Room copy tests passed\n";
}

int main() {
    std::cout << "\n----->>> Rooms tests start!\n\n\n";

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL initialization failed: "
                  << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Surface* surface =
        SDL_CreateSurface(1, 1, SDL_PIXELFORMAT_RGBA32);

    if (!surface) {
        std::cerr << "Surface creation failed: "
                  << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateSoftwareRenderer(surface);

    if (!renderer) {
        std::cerr << "Renderer creation failed: "
                  << SDL_GetError() << '\n';
        SDL_DestroySurface(surface);
        SDL_Quit();
        return 1;
    }

    auto hunter = std::make_shared<Hunter>(renderer, nullptr);

    testOrdinaryRoomConstructor(renderer, hunter);
    testOrdinaryRoomDoors(renderer, hunter);
    testOrdinaryRoomInvalidArguments(renderer, hunter);
    testMyscticalRoom(renderer, hunter);
    testPitRoom(renderer, hunter);
    testWinRoom(renderer, hunter);
    testRoomCopy(renderer, hunter);

    hunter.reset();

    SDL_DestroyRenderer(renderer);
    SDL_DestroySurface(surface);

    SDL_Quit();

    std::cout << "\n----->>> All Rooms tests passed!\n\n\n";

    return 0;
}