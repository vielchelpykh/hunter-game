#include <cstdint>
#include <memory>
#include <queue>

#include "Creatures.hpp"
#include "Rooms.hpp"
#include "AudioManager.hpp"

void addNewRooms(int8_t& totalNumberOfRooms, int8_t& typeOfRooms);

int8_t generateNumberOfRooms();

std::queue<std::unique_ptr<OrdinaryRoom>> generateQueueOfRooms(
    int8_t numberOfRooms, 
    SDL_Renderer* renderer, 
    std::shared_ptr<Hunter> hunter,
    std::shared_ptr<AudioManager> audioManager
);