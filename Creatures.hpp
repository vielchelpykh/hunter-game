#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <cstdint>


constexpr int MIN_HEALTH = 0;
constexpr int MAX_HEALTH = 3;
constexpr int MIN_CARTRIDGES = 0;
constexpr int MAX_CARTRIDGES = 10;


struct Animation
{
    int frames;
    int animationDelay;
    int y;
};


enum class CreatureType {
    Hunter,
    Vampire,
};


class Vampire;
class Hunter;


class Creature {
public:
    virtual ~Creature() = default;

    virtual CreatureType type() const = 0 ;
    int8_t getHealth() const;
    bool decreaseHealth();
protected:
    Creature() = default;
    Creature(const Creature& creature) = default;
    int8_t health;
    SDL_Renderer* renderer;
    Animation idle;
    int currentIndexOfSprite;
    int lastUpdate;
    SDL_Texture* texture;
    SDL_FRect src;
    int speed;
    SDL_FRect dest;
private:
    virtual void die() = 0;
};

class Vampire : public Creature {
public:
    Vampire(SDL_Renderer* renderer);
    Vampire(const Vampire& vampire);
    Vampire(int8_t health);
    ~Vampire() override = default;

    CreatureType type() const override;
    bool attack(Hunter& hunter);

    void handleEvent();
    void update();
    void draw();
private:
    void die() override;
};

class Hunter : public Creature {
public:
    Hunter(SDL_Renderer* renderer);
    Hunter(const Hunter& hunter);
    Hunter(int8_t health, int16_t cartridges);
    ~Hunter() override;

    CreatureType type() const override;
    bool attack(Vampire& vampire);
    bool increaseHealth(int8_t health);
    int16_t getCartridges() const;
    bool increaseCartridges(int16_t cartridges);

    // bool directly(); // room
    // bool left(); // room
    // bool right(); // room
    void handleEvents();
    void update();
    void draw();
private:
    void die() override;
    int16_t cartridges;

    
};