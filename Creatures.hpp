#pragma once

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <cstdint>

inline SDL_Renderer* renderer;
inline SDL_Window* window;


constexpr int MIN_HEALTH = 0;
constexpr int MAX_HEALTH = 3;
constexpr int MIN_CARTRIDGES = 0;
constexpr int MAX_CARTRIDGES = 10;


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
private:
    virtual void die() = 0;
};

class Vampire : public Creature {
public:
    Vampire();
    Vampire(const Vampire& vampire);
    Vampire(int8_t health);
    ~Vampire() override = default;

    CreatureType type() const override;
    bool attack(Hunter& hunter);
private:
    void die() override;
};

class Hunter : public Creature {
public:
    Hunter();
    Hunter(const Hunter& hunter);
    Hunter(int8_t health, int16_t cartridges);
    ~Hunter() override = default;

    CreatureType type() const override;
    bool attack(Vampire& vampire);
    bool increaseHealth(int8_t health);
    int16_t getCartridges() const;
    bool increaseCartridges(int16_t cartridges);

    // bool directly(); // room
    // bool left(); // room
    // bool right(); // room
    // void handleEvents();
    // void update();
    // void draw();
private:
    void die();
    int16_t cartridges;

    // SDL_Texture* texture;
    // SDL_FRect source;
    // SDL_FRect destination;
    // int speed;
};