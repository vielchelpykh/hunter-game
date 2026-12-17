/**
 * @file Creatures.hpp
 * @brief Contains classes, structures, and enumerations for game creatures
 *        and their animations.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */


#pragma once

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <cstdint>
#include <memory>
#include <vector>

#include "AudioManager.hpp"


/**
 * @brief Minimum allowed health value.
 */
constexpr int MIN_HEALTH = 0;

/**
 * @brief Maximum allowed health value.
 */
constexpr int MAX_HEALTH = 3;

/**
 * @brief Minimum allowed number of cartridges.
 */
constexpr int MIN_CARTRIDGES = 0;

/**
 * @brief Maximum allowed number of cartridges.
 */
constexpr int MAX_CARTRIDGES = 10;


/**
 * @struct Animation
 * @brief Stores parameters used to configure an animation.
 *
 * Contains the number of animation frames, the delay between
 * frame updates, and the vertical position of the animation
 * in the sprite sheet.
 */
struct Animation
{
    int frames = 0;
    int animationDelay = 0;
    int y = 0;
};


/**
 * @enum CreatureType
 * @brief Defines the available creature types in the game.
 */
enum class CreatureType {
    Hunter,
    Vampire,
};

/**
 * @enum AnimationType
 * @brief Defines the types of animations used by game creatures.
 */
enum class AnimationType {
    Idle,
    Shoot,
    Die,
    Attack,
};


/**
 * @brief Forward declaration of the Vampire class.
 */
class Vampire;

/**
 * @brief Forward declaration of the Hunter class.
 */
class Hunter;


/**
 * @class Creature
 * @brief Abstract base class representing a creature in the game.
 *
 * Provides common attributes and functionality for game creatures,
 * including health management, position, movement speed, animation
 * settings, and access to the audio manager.
 *
 * Serves as a base class for Hunter and Vampire.
 * Defines a common interface for determining creature type
 * and initializing animation resources.
 */
class Creature {
public:
    /**
     * @brief Copy constructor.
     * @param creature The creature to copy.
     */
    Creature(const Creature& creature);

    /**
     * @brief Virtual destructor.
     */
    virtual ~Creature() = default;

    /**
     * @brief Returns the type of the creature.
     * @return The creature type.
     */
    virtual CreatureType type() const = 0 ;

    /**
     * @brief Returns the current health of the creature.
     * @return The current health value.
     */
    int8_t getHealth() const;

    /**
     * @brief Decreases the creature's health by one.
     * @return True if the health was decreased, false if it was already at minimum.
     */
    bool decreaseHealth();

    /**
     * @brief Returns the destination rectangle of the creature.
     * @return The destination rectangle.
     */
    SDL_FRect getDest() const;

    /**
     * @brief Sets the destination rectangle of the creature.
     * @param dest The new destination rectangle.
     */
    void setDest(SDL_FRect dest);
protected:
    /**
     * @brief Default protected constructor.
     *
     * Initializes a creature using the default member initializers.
     * Accessible only to the base class and its derived classes.
     */
    Creature() = default;

    int8_t health = 0;
    SDL_Renderer* renderer = nullptr;
    Animation idle{};
    int currentIndexOfSprite = 0;
    Uint64 lastUpdate = 0;
    std::shared_ptr<SDL_Texture> idleTexture = nullptr;
    SDL_FRect src{};
    int speed = 0;
    SDL_FRect dest{};
    AnimationType currentAnimationType;
    std::shared_ptr<AudioManager> audioManager;

    /**
     * @brief Initializes animation settings for the creature.
     *
     * Pure virtual function implemented by derived classes.
     * Used to load animation textures and configure animation parameters.
     */
    virtual void animationsSettings() = 0;
};


/**
 * @class Vampire
 * @brief Represents a vampire enemy in the game.
 *
 * Implements vampire behavior, including attacking the hunter,
 * managing health, and playing idle, attack, and death animations.
 *
 * The vampire uses a timer to control the intervals between attacks
 * and can perform a limited number of attacks during the game.
 * Sound effects are played during attacks and death.
 */
class Vampire : public Creature {
public:
    /**
     * @brief Constructs a vampire with default health.
     * @param renderer SDL renderer used to display the vampire.
     * @param audioManager Shared pointer to the audio manager.
     */
    Vampire(SDL_Renderer* renderer, std::shared_ptr<AudioManager> audioManager);

    /**
     * @brief Copy constructor.
     * @param vampire The vampire to copy.
     */
    Vampire(const Vampire& vampire);

    /**
     * @brief Constructs a vampire with the specified health.
     * @param renderer SDL renderer used to display the vampire.
     * @param audioManager Shared pointer to the audio manager.
     * @param health Initial health value.
     */
    Vampire(
        SDL_Renderer* renderer, 
        std::shared_ptr<AudioManager> audioManager, 
        int8_t health
    );

    /**
     * @brief Virtual destructor.
     */
    ~Vampire() override = default;

    /**
     * @brief Returns the type of the creature.
     * @return CreatureType::Vampire.
     */
    CreatureType type() const override;

    /**
     * @brief Makes the vampire attack the hunter.
     * @param hunter Reference to the hunter being attacked.
     * @return True if the hunter's health was decreased, false otherwise.
     */
    bool attack(Hunter& hunter);

    /**
     * @brief Handles vampire events.
     */
    void handleEvents() const;

    /**
     * @brief Updates the vampire's state and animation.
     *
     * Controls the vampire's animation, attack timer, and transition
     * to the death animation when its health reaches zero.
     */
    void update();

    /**
     * @brief Renders the vampire using the current animation.
     */
    void draw() const;

    /**
     * @brief Returns the number of completed attack animation steps.
     * @return The current number of attack animation steps.
     */
    int getStepsOfAttackAnimation() const;

    /**
     * @brief Checks whether the vampire is currently attacking.
     * @return True if the attack animation is active, false otherwise.
     */
    bool getIsAttack() const;
private:
    Animation dieAnimation{};
    Animation attackAnimation{};
    int stepsOfDieAnimation;
    int stepsOfAttackAnimation;
    std::vector<float> idleSrc;
    std::vector<float> dieSrc;
    std::vector<float> attackSrc;
    std::shared_ptr<SDL_Texture> dieTexture = nullptr;
    std::shared_ptr<SDL_Texture> attackTexture = nullptr;
    bool isDie;
    bool isAttack;
    bool isTimerStart;
    Uint64 timeStarting;
    Uint64 delayOfAttack;
    int numberOfAttack;

    /**
     * @brief Loads vampire animation textures and initializes animation settings.
     *
     * Configures idle, attack, and death animations, including their
     * frame dimensions, frame counts, and animation delays.
     * Also initializes the vampire's animation state and attack timer.
     */
    void animationsSettings() override;
};


/**
 * @class Hunter
 * @brief Represents the player-controlled hunter.
 *
 * Implements hunter behavior, including movement, shooting vampires,
 * managing health, and handling a limited supply of cartridges.
 *
 * Provides idle and shooting animations and uses the audio manager
 * to play the corresponding sound effects.
 */
class Hunter : public Creature {
public:
    /**
     * @brief Constructs a hunter with default health and ammunition.
     * @param renderer SDL renderer used to display the hunter.
     * @param audioManager Shared pointer to the audio manager.
     */
    Hunter(SDL_Renderer* renderer, std::shared_ptr<AudioManager> audioManager);

    /**
     * @brief Copy constructor.
     * @param hunter The hunter to copy.
     */
    Hunter(const Hunter& hunter);

    /**
     * @brief Constructs a hunter with the specified health and ammunition.
     * @param renderer SDL renderer used to display the hunter.
     * @param audioManager Shared pointer to the audio manager.
     * @param health Initial health value.
     * @param cartridges Initial number of cartridges.
     */
    Hunter(
        SDL_Renderer* renderer, 
        std::shared_ptr<AudioManager> audioManager, 
        int8_t health, 
        int16_t cartridges
    );

    /**
     * @brief Virtual destructor.
     */
    ~Hunter() override = default;

    /**
     * @brief Returns the type of the creature.
     * @return CreatureType::Hunter.
     */
    CreatureType type() const override;

    /**
     * @brief Makes the hunter attack a vampire.
     * @param vampire Reference to the vampire being attacked.
     * @return True if the vampire's health was decreased, false otherwise.
     */
    bool attack(Vampire& vampire);

    /**
     * @brief Increases the hunter's health.
     * @param health The amount of health to add.
     * @return True if the health was increased, false if the hunter is dead
     *         or the specified amount is not positive.
     */
    bool increaseHealth(int8_t health);

    /**
     * @brief Returns the current number of cartridges.
     * @return The number of available cartridges.
     */
    int16_t getCartridges() const;

    /**
     * @brief Increases the number of cartridges.
     * @param cartridges The number of cartridges to add.
     * @return True if the operation was accepted, false if the specified
     *         amount is not positive.
     */
    bool increaseCartridges(int16_t cartridges);

    /**
     * @brief Handles hunter input events.
     */
    void handleEvents() const;

    /**
     * @brief Updates the hunter's movement, shooting state, and animation.
     */
    void update();

    /**
     * @brief Renders the hunter using the current animation.
     */
    void draw() const;

    /**
     * @brief Returns the number of completed shooting animation steps.
     * @return The current number of shooting animation steps.
     */
    int getStepsOfShootAnimation() const;

    /**
     * @brief Sets the hunter's health to zero.
     */
    void kill();
private:
    int16_t cartridges;
    Animation shoot{};
    int stepsOfShootAnimation;
    std::vector<float> idleSrc;
    std::vector<float> shootSrc;
    std::shared_ptr<SDL_Texture> shootTexture = nullptr;
    bool isCartridges;

    /**
     * @brief Loads hunter animation textures and initializes animation settings.
     *
     * Configures idle and shooting animations, including their
     * frame dimensions, frame counts, and animation delays.
     * Also initializes the hunter's movement speed and shooting state.
     */
    void animationsSettings() override;
};