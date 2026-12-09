#include "Creatures.hpp"
#include <iostream>

// *****************VAMPIRE*****************
// *****************VAMPIRE*****************

Vampire::Vampire() : health(1) {};

Vampire::Vampire(const Vampire& vampire) {
    health = vampire.health;
}

Vampire::Vampire(int8_t health) {
    if (health <= 0) throw std::invalid_argument("health must be positive");

    this->health = health;
};

CreatureType Vampire::type() const {
    return CreatureType::Vampire;
}

bool Vampire::attack(Hunter& hunter) {
    if (this->health == 0 || hunter.getHealth() == 0) return false;
    return hunter.dicreaseHealth();
}

int8_t Vampire::getHealth() const {
    return health;
}

bool Vampire::dicreaseHealth() {
    if (health == 0) return false;

    --health;
    if (health == 0) this->die();

    return true;
}

void Vampire::die() {
    std::cout << "The vampire died!\n";
}

// *****************Hunter*****************
// *****************Hunter*****************

Hunter::Hunter() : health(3), cartridges(10) {};

Hunter::Hunter(const Hunter& hunter) {
    health = hunter.health;
    cartridges = hunter.cartridges;
}

Hunter::Hunter(int8_t health, int16_t cartridges) {
    if (health <= 0 || cartridges < 0) throw std::invalid_argument("health must be positive and cartridges must be non-negative");
    this->health = health;
    this->cartridges = cartridges;
};

CreatureType Hunter::type() const {
    return CreatureType::Hunter;
}

int8_t Hunter::getHealth() const {
    return health;
}

bool Hunter::dicreaseHealth() {
    if (health == 0) return false;

    --health;
    if (health == 0) {
        this->die();
    }

    return true;
}

bool Hunter::attack(Vampire& vampire) {
    if (this->health == 0 || vampire.getHealth() == 0) return false;
    return vampire.dicreaseHealth();
}

bool Hunter::increaseHealth(int8_t health) {
    if (this->health == 0 || health <= 0) return false;
    this->health += health;
    return true;
}

bool Hunter::getCartridges() {
    return cartridges;
}

bool Hunter::increaseCartridges(int16_t cartridges) {
    if (cartridges <= 0) return false;
    this->cartridges += cartridges;
    return true;
}

void Hunter::die() {
    std::cout << "The hunter died!\n";
}