/**
 * @file Rooms.hpp
 * @brief Contains room types, room data structures, and classes
 *        representing different rooms in the game.
 *
 * Defines the base room class and specialized room types,
 * including rooms with vampires, safe rooms, pit rooms,
 * and the final winning room.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */


#pragma once

#include <cstdint>
#include <unordered_set>
#include <string>
#include <optional>
#include <memory>
#include <iostream>

#include "Creatures.hpp"
#include "utils.hpp"


/**
 * @enum RoomType
 * @brief Defines the available types of rooms in the game.
 *
 * Includes ordinary rooms, mystical rooms, safe rooms,
 * pit rooms, and the final winning room.
 */
enum class RoomType {
    OrdinaryRoom,
    MyscticalRoom,
    SafeRoom,
    PitRoom,
    WinRoom
};


/**
 * @struct Compound
 * @brief Stores the main entities and properties of a room.
 *
 * Contains shared pointers to the hunter and vampire,
 * as well as a flag indicating whether the room contains a pit.
 */
struct Compound {
    std::shared_ptr<Hunter> hunter;
    std::shared_ptr<Vampire> vampire;
    // std::optional<Gifts> gifts;
    bool isPit = false;
};


/**
 * @class OrdinaryRoom
 * @brief Base class representing an ordinary game room.
 *
 * Stores the room's number of doors, available exit directions,
 * contained entities, rendering resources, and audio manager.
 *
 * Provides common functionality for drawing a room,
 * retrieving its properties, and determining its type.
 * Serves as the base class for all specialized room types.
 */
class OrdinaryRoom {
public:
    /**
     * @brief Constructs an ordinary room and initializes its properties.
     *
     * Checks the validity of the hunter and renderer, assigns the room's
     * renderer and audio manager, and determines the number and directions
     * of doors. Stores the hunter and loads the room texture according
     * to the specified room type.
     *
     * @param hunter Shared pointer to the hunter located in the room.
     * @param renderer Pointer to the SDL renderer used to draw the room.
     * @param audioManager Shared pointer to the audio manager.
     * @param numberOfDoors Number of doors in the room. If the value is
     *        not between 1 and 3, a random number is generated.
     * @param type Type of room used to determine the appropriate texture.
     */
    OrdinaryRoom(
        std::shared_ptr<Hunter> hunter, 
        SDL_Renderer* renderer,
        std::shared_ptr<AudioManager> audioManager,
        int8_t numberOfDoors=-1, 
        RoomType type=RoomType::OrdinaryRoom
    );

    /**
     * @brief Copy constructor.
     *
     * Creates a copy of another room, copying its doors, actions,
     * contained entities, renderer, texture, and rendering rectangle.
     *
     * @param ordinaryRoom The room to copy.
     */
    OrdinaryRoom(const OrdinaryRoom& ordinaryRoom);

    /**
     * @brief Virtual default destructor.
     *
     * Allows derived room classes to be safely destroyed through
     * a pointer to the base class.
     */
    virtual ~OrdinaryRoom() = default;

    /**
     * @brief Returns the number of doors in the room.
     *
     * @return Number of doors.
     */
    int8_t getNumberOfDoors() const;

    /**
     * @brief Returns the available door directions.
     *
     * @return An unordered set containing the directions of the room's doors.
     */
    std::unordered_set<std::string> getActions() const;

    /**
     * @brief Returns the entities and pit information stored in the room.
     *
     * @return A Compound structure containing the hunter, vampire,
     *         and information about whether the room contains a pit.
     */
    Compound getCompound() const;

    /**
     * @brief Returns the type of the room.
     *
     * The base implementation returns RoomType::OrdinaryRoom.
     * Derived room classes override this method to return their own type.
     *
     * @return The type of the room.
     */
    virtual RoomType type() const;

    /**
     * @brief Draws the room using its loaded texture.
     *
     * Renders the room texture to the configured rendering rectangle.
     * If the texture is not available or rendering fails, an error
     * message is logged.
     */
    void draw() const;

    /**
     * @brief Outputs information about the room to an output stream.
     *
     * Writes the number of doors and the room type to the specified stream.
     *
     * @param out Output stream to write the room information to.
     * @param room Room whose information is being displayed.
     * @return Reference to the output stream.
     */
    friend std::ostream& operator<<(std::ostream& out, const OrdinaryRoom& room);
protected:
    int8_t numberOfDoors;
    std::unordered_set<std::string> actions;
    Compound compound;

    SDL_Renderer* renderer;
    std::shared_ptr<AudioManager> audioManager;
    std::shared_ptr<SDL_Texture> texture;
    SDL_FRect srcAndDest{};
private:
    /**
     * @brief Finds the texture filename corresponding to the room's doors.
     *
     * Determines the appropriate image filename based on the number
     * and directions of the available doors.
     *
     * @param actions Set of door directions in the room.
     * @return Filename of the texture representing the specified doors.
     *         Returns an empty string if the number of directions
     *         is not supported.
     */
    std::string findDoorsForActions(const std::unordered_set<std::string> &actions) const;
};


/**
 * @class MyscticalRoom
 * @brief Represents a room containing a vampire.
 *
 * Extends OrdinaryRoom with functionality for updating
 * and rendering the vampire located in the room.
 */
class MyscticalRoom : public OrdinaryRoom {
public:
    /**
     * @brief Constructs a mystical room containing a vampire.
     *
     * Initializes the base OrdinaryRoom with the mystical room type
     * and creates a shared copy of the specified vampire.
     *
     * @param hunter Shared pointer to the hunter located in the room.
     * @param vampire Vampire placed in the room.
     * @param renderer Pointer to the SDL renderer used to draw the room.
     * @param audioManager Shared pointer to the audio manager.
     * @param numberOfDoors Number of doors in the room. If the value
     *        is not between 1 and 3, a random number is generated.
     */
    MyscticalRoom(
        std::shared_ptr<Hunter> hunter, 
        Vampire vampire, 
        SDL_Renderer* renderer, 
        std::shared_ptr<AudioManager> audioManager, 
        int8_t numberOfDoors=-1
    );

    /**
     * @brief Copy constructor.
     *
     * Creates a copy of the mystical room using the base class copy
     * constructor. The contained vampire is shared through the copied
     * Compound structure.
     *
     * @param myscticalRoom The mystical room to copy.
     */
    MyscticalRoom(const MyscticalRoom& myscticalRoom);

    /**
     * @brief Virtual default destructor.
     *
     * Ensures proper destruction of mystical room objects
     * through a pointer to the base class.
     */
    ~MyscticalRoom() override = default;

    /**
     * @brief Updates the vampire's behavior in the room.
     *
     * Checks the hunter's shooting animation and applies damage
     * to the vampire when the required animation step is reached.
     * Also checks the vampire's attack animation and allows it
     * to attack the hunter. Finally, updates the vampire's animation
     * and internal state.
     */
    void updateVampire() const;

    /**
     * @brief Draws the vampire in the room.
     *
     * Calls the vampire's draw method to render its current animation.
     */
    void drawVampire() const;

    /**
     * @brief Returns the type of the room.
     *
     * @return RoomType::MyscticalRoom.
     */
    RoomType type() const override;
};


/**
 * @class SafeRoom
 * @brief Represents a safe room where the hunter can restore resources.
 *
 * Extends OrdinaryRoom with functionality for providing
 * additional health and cartridges to the hunter.
 */
class SafeRoom : public OrdinaryRoom {
public:
    /**
     * @brief Constructs a safe room and initializes its resource values.
     *
     * Initializes the base OrdinaryRoom with the safe room type.
     * Checks the specified health and cartridge values and replaces
     * invalid values with their respective maximum values.
     *
     * @param hunter Shared pointer to the hunter located in the room.
     * @param heals Amount of health intended to be provided to the hunter.
     * @param cartridges Amount of cartridges intended to be provided to the hunter.
     * @param renderer Pointer to the SDL renderer used to draw the room.
     * @param audioManager Shared pointer to the audio manager.
     * @param numberOfDoors Number of doors in the room. If the value
     *        is not between 1 and 3, a random number is generated.
     */
    SafeRoom(
        std::shared_ptr<Hunter> hunter, 
        int8_t heals, 
        int16_t cartridges, 
        SDL_Renderer* renderer, 
        std::shared_ptr<AudioManager> audioManager, 
        int8_t numberOfDoors=-1
    );

    /**
     * @brief Copy constructor.
     *
     * Creates a copy of the safe room using the base class copy constructor.
     *
     * @param safeRoom The safe room to copy.
     */
    SafeRoom(const SafeRoom& safeRoom);

    /**
     * @brief Virtual default destructor.
     *
     * Ensures proper destruction of safe room objects
     * through a pointer to the base class.
     */
    ~SafeRoom() override = default;

    /**
     * @brief Returns the type of the room.
     *
     * @return RoomType::SafeRoom.
     */
    RoomType type() const override;
};


/**
 * @class PitRoom
 * @brief Represents a dangerous room containing a pit.
 *
 * Extends OrdinaryRoom and marks the room as containing
 * a pit, which is dangerous for the hunter.
 */
class PitRoom : public OrdinaryRoom {
public:
    /**
     * @brief Constructs a pit room.
     *
     * Initializes the base OrdinaryRoom with the pit room type
     * and marks the room as containing a pit.
     *
     * @param hunter Shared pointer to the hunter located in the room.
     * @param renderer Pointer to the SDL renderer used to draw the room.
     * @param audioManager Shared pointer to the audio manager.
     * @param numberOfDoors Number of doors in the room. If the value
     *        is not between 1 and 3, a random number is generated.
     */
    PitRoom(
        std::shared_ptr<Hunter> hunter, 
        SDL_Renderer* renderer, 
        std::shared_ptr<AudioManager> audioManager, 
        int8_t numberOfDoors=-1
    );

    /**
     * @brief Copy constructor.
     *
     * Creates a copy of the pit room using the base class copy constructor.
     *
     * @param pitRoom The pit room to copy.
     */
    PitRoom(const PitRoom& pitRoom);

    /**
     * @brief Virtual default destructor.
     *
     * Ensures proper destruction of pit room objects
     * through a pointer to the base class.
     */
    ~PitRoom() override = default;

    /**
     * @brief Returns the type of the room.
     *
     * @return RoomType::PitRoom.
     */
    RoomType type() const override;
};


/**
 * @class WinRoom
 * @brief Represents the final winning room of the game.
 *
 * Extends OrdinaryRoom and represents the room whose
 * successful completion leads to victory.
 */
class WinRoom : public OrdinaryRoom {
public:
    /**
     * @brief Constructs the final winning room.
     *
     * Initializes the base OrdinaryRoom with the winning room type
     * and sets the room to have exactly one door leading in the
     * "directly" direction.
     *
     * @param hunter Shared pointer to the hunter located in the room.
     * @param renderer Pointer to the SDL renderer used to draw the room.
     * @param audioManager Shared pointer to the audio manager.
     */
    WinRoom(
        std::shared_ptr<Hunter> hunter, 
        SDL_Renderer* renderer, 
        std::shared_ptr<AudioManager> audioManager
    );

    /**
     * @brief Copy constructor.
     *
     * Creates a copy of the winning room using the base class copy constructor.
     *
     * @param winRoom The winning room to copy.
     */
    WinRoom(const WinRoom& winRoom);

    /**
     * @brief Virtual default destructor.
     *
     * Ensures proper destruction of winning room objects
     * through a pointer to the base class.
     */
    ~WinRoom() override = default;

    /**
     * @brief Returns the type of the room.
     *
     * @return RoomType::WinRoom.
     */
    RoomType type() const override;
};
