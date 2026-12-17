/**
 * @file roomsGenerator.hpp
 * @brief Contains functions for generating a queue of game rooms.
 *
 * Provides functionality for determining the total number of rooms,
 * distributing room types, and generating rooms in a randomized order.
 * The generated queue contains ordinary, mystical, pit, and winning rooms.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */


#include <cstdint>
#include <memory>
#include <queue>

#include "Creatures.hpp"
#include "Rooms.hpp"
#include "AudioManager.hpp"


/**
 * @brief Distributes the remaining rooms among room types.
 *
 * Randomly selects a number of rooms from the remaining total,
 * adds this number to the specified room type count, and decreases
 * the total number of rooms accordingly.
 *
 * If no rooms remain, the function does nothing.
 *
 * @param totalNumberOfRooms Reference to the number of rooms
 *        that have not yet been assigned to a type.
 * @param typeOfRooms Reference to the number of rooms
 *        assigned to the specified type.
 */
void addNewRooms(int8_t& totalNumberOfRooms, int8_t& typeOfRooms);


/**
 * @brief Generates a random total number of rooms.
 *
 * Generates and returns a random integer within the interval
 * from 2 to 10, inclusive.
 *
 * @return Random number of rooms.
 */
int8_t generateNumberOfRooms();


/**
 * @brief Generates a queue containing randomly ordered game rooms.
 *
 * Creates a queue of rooms based on the specified total number.
 * The queue always includes one ordinary room and one winning room.
 * The remaining rooms are distributed among ordinary, mystical,
 * and pit rooms.
 *
 * A vampire object is created and used when constructing mystical
 * rooms. The generated rooms are stored as unique pointers to
 * OrdinaryRoom, allowing the queue to contain different derived
 * room types.
 *
 * @param numberOfRooms Total number of rooms to generate.
 * @param renderer Pointer to the SDL renderer used by the rooms.
 * @param hunter Shared pointer to the hunter associated with the rooms.
 * @param audioManager Shared pointer to the audio manager.
 *
 * @return A queue of uniquely owned pointers to the generated rooms.
 */
std::queue<std::unique_ptr<OrdinaryRoom>> generateQueueOfRooms(
    int8_t numberOfRooms, 
    SDL_Renderer* renderer, 
    std::shared_ptr<Hunter> hunter,
    std::shared_ptr<AudioManager> audioManager
);