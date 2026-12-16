#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

#include <cstdint>
#include <memory>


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
    std::shared_ptr<SDL_Texture> texture = nullptr;
    SDL_FRect src{};
    int speed = 0;
    SDL_FRect dest{};
private:
    virtual void die() = 0;
};


class Vampire : public Creature {
public:
    Vampire(SDL_Renderer* renderer);
    Vampire(const Vampire& vampire);
    Vampire(SDL_Renderer* renderer, int8_t health);
    ~Vampire() override = default;

    CreatureType type() const override;
    bool attack(Hunter& hunter);

    void handleEvents() const;
    void update();
    void draw() const;
private:
    void die() override;
};


class Hunter : public Creature {
public:
    Hunter(SDL_Renderer* renderer);
    Hunter(const Hunter& hunter);
    Hunter(SDL_Renderer* renderer, int8_t health, int16_t cartridges);
    ~Hunter() override = default;

    CreatureType type() const override;
    bool attack(Vampire& vampire);
    bool increaseHealth(int8_t health);
    int16_t getCartridges() const;
    bool increaseCartridges(int16_t cartridges);

    // bool directly(); // room
    // bool left(); // room
    // bool right(); // room
    void handleEvents() const;
    void update();
    void draw() const;
private:
    void die() override;
    int16_t cartridges;  
};