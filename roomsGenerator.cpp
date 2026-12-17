/**
 * @file roomsGenerator.cpp
 * @brief Implements the generation of game rooms and their random distribution.
 *
 * Implements functions for distributing the total number of rooms among
 * different room types, generating a random total number of rooms, and
 * creating a queue of rooms in randomized order.
 *
 * The generated queue contains ordinary rooms, mystical rooms with vampires,
 * pit rooms, and a final winning room. Each room is stored as a unique pointer
 * to the base OrdinaryRoom class.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */


#include "roomsGenerator.hpp"


void addNewRooms(int8_t& totalNumberOfRooms, int8_t& typeOfRooms) {
    if (totalNumberOfRooms != 0) {
        int8_t addNumberOfRooms = generateRandomIntFromInterval(0, totalNumberOfRooms);
        typeOfRooms += addNumberOfRooms;
        totalNumberOfRooms -= addNumberOfRooms;
    }
}

int8_t generateNumberOfRooms() {
    return generateRandomIntFromInterval(2, 10);
}

std::queue<std::unique_ptr<OrdinaryRoom>> generateQueueOfRooms(
    int8_t numberOfRooms, 
    SDL_Renderer* renderer, 
    std::shared_ptr<Hunter> hunter, 
    std::shared_ptr<AudioManager> audioManager
) {
    int8_t numberOfOrdinaryRooms = 1;
    int8_t numberOfMysticalRooms = 0;
    int8_t numberOfPitRooms = 0;
    int8_t numberOfWinRooms = 1;
    numberOfRooms -= 2;
    addNewRooms(numberOfRooms, numberOfOrdinaryRooms);
    addNewRooms(numberOfRooms, numberOfMysticalRooms);
    numberOfPitRooms += numberOfRooms;

    Vampire vampire(renderer, audioManager);

    std::queue<std::unique_ptr<OrdinaryRoom>> rooms;
    rooms.push(std::make_unique<OrdinaryRoom>(OrdinaryRoom(hunter, renderer, audioManager)));
    numberOfOrdinaryRooms--;
    
    while(numberOfOrdinaryRooms + numberOfMysticalRooms + numberOfPitRooms + numberOfWinRooms > 0) {
        int8_t indexOfRoom = generateRandomIntFromInterval(0, 3);
        if (indexOfRoom == 0 && numberOfOrdinaryRooms) {
            rooms.push(std::make_unique<OrdinaryRoom>(OrdinaryRoom(hunter, renderer, audioManager)));
            numberOfOrdinaryRooms--;
        } else if (indexOfRoom == 1 && numberOfMysticalRooms) {
            rooms.push(std::make_unique<MyscticalRoom>(MyscticalRoom(hunter, vampire, renderer, audioManager)));
            numberOfMysticalRooms--;
        } else if (indexOfRoom == 2 && numberOfPitRooms) {
            rooms.push(std::make_unique<PitRoom>(PitRoom(hunter, renderer, audioManager)));
            numberOfPitRooms--;
        } else if (indexOfRoom == 3 && numberOfWinRooms) {
            rooms.push(std::make_unique<WinRoom>(WinRoom(hunter, renderer, audioManager)));
            numberOfWinRooms--;
        }
    }

    return rooms;
}
