#pragma once

#include <cstdint>


enum class CreatureType {
    Hunter,
    Vampire,
};


class Vampire;
class Hunter;


class Creature {
public:
    Creature() = default;
    virtual ~Creature() = default;

    virtual CreatureType type() const = 0 ;
    virtual bool attack(Creature creature) = 0;
    virtual int8_t getHealth() const = 0 ;
    virtual bool dicreaseHealth() = 0;
private:
    virtual void die() = 0;
    int8_t health;
};


class Vampire : public Creature {
public:
    Vampire();
    Vampire(const Vampire& vampire);
    Vampire(int8_t health);
    ~Vampire() override = default;

    CreatureType type() const;
    bool attack(Hunter& hunter);
    int8_t getHealth() const;
    bool dicreaseHealth();
private:
    void die();
    int8_t health;
};


class Hunter : public Creature {
public:
    Hunter();
    Hunter(const Hunter& hunter);
    Hunter(int8_t health, int16_t cartridges);
    ~Hunter() override = default;

    CreatureType type() const;
    bool attack(Vampire& vampire);
    int8_t getHealth() const;
    bool dicreaseHealth();
    // bool directly(); // room
    // bool left(); // room
    // bool right(); // room
    bool increaseHealth(int8_t health);
    bool getCartridges();
    bool increaseCartridges(int16_t cartridges);
private:
    void die();
    int8_t health;
    int16_t cartridges;
};