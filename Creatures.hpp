#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

#include <cstdint>
#include <memory>
#include <vector>

#include "AudioManager.hpp"


constexpr int MIN_HEALTH = 0;
constexpr int MAX_HEALTH = 3;
constexpr int MIN_CARTRIDGES = 0;
constexpr int MAX_CARTRIDGES = 10;


struct Animation
{
    int frames = 0;
    int animationDelay = 0;
    int y = 0;
};


enum class CreatureType {
    Hunter,
    Vampire,
};

enum class AnimationType {
    Idle,
    Shoot,
    Die,
    Attack,
};


class Vampire;
class Hunter;


class Creature {
public:
    Creature(const Creature& creature);
    virtual ~Creature() = default;

    virtual CreatureType type() const = 0 ;
    int8_t getHealth() const;
    bool decreaseHealth();
    SDL_FRect getDest() const;
    void setDest(SDL_FRect dest);
protected:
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
    virtual void animationsSettings() = 0;
    std::shared_ptr<AudioManager> audioManager;
};


class Vampire : public Creature {
public:
    Vampire(SDL_Renderer* renderer, std::shared_ptr<AudioManager> audioManager);
    Vampire(const Vampire& vampire);
    Vampire(
        SDL_Renderer* renderer, 
        std::shared_ptr<AudioManager> audioManager, 
        int8_t health
    );
    ~Vampire() override = default;

    CreatureType type() const override;
    bool attack(Hunter& hunter);

    void handleEvents() const;
    void update();
    void draw() const;
    int getStepsOfAttackAnimation() const;
    bool getIsAttack() const;
private:
    Animation dieAnimation{};
    int stepsOfDieAnimation;
    std::vector<float> idleSrc;
    std::vector<float> dieSrc;
    std::shared_ptr<SDL_Texture> dieTexture = nullptr;
    bool isDie;
    void animationsSettings() override;

    bool isTimerStart;
    Uint64 timeStarting;
    Uint64 delayOfAttack;
    std::vector<float> attackSrc;
    Animation attackAnimation{};
    int stepsOfAttackAnimation;
    std::shared_ptr<SDL_Texture> attackTexture = nullptr;
    bool isAttack;
    int numberOfAttack;
};


class Hunter : public Creature {
public:
    Hunter(SDL_Renderer* renderer, std::shared_ptr<AudioManager> audioManager);
    Hunter(const Hunter& hunter);
    Hunter(
        SDL_Renderer* renderer, 
        std::shared_ptr<AudioManager> audioManager, 
        int8_t health, 
        int16_t cartridges
    );
    ~Hunter() override = default;

    CreatureType type() const override;
    bool attack(Vampire& vampire);
    bool increaseHealth(int8_t health);
    int16_t getCartridges() const;
    bool increaseCartridges(int16_t cartridges);

    void handleEvents() const;
    void update();
    void draw() const;

    int getStepsOfShootAnimation() const;
private:
    int16_t cartridges;
    Animation shoot{};
    bool cycleOfShootAnimation;
    int stepsOfShootAnimation;
    std::vector<float> idleSrc;
    std::vector<float> shootSrc;
    std::shared_ptr<SDL_Texture> shootTexture = nullptr;
    bool isCartridges;
    void animationsSettings() override;
    std::shared_ptr<SDL_Texture> heartRedTexture = nullptr;
    std::shared_ptr<SDL_Texture> heartBlackTexture = nullptr;
    std::shared_ptr<SDL_Texture> cartridgeTexture = nullptr;
    std::shared_ptr<SDL_Texture> numbersTexture = nullptr;
};