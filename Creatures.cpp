#include "Creatures.hpp"
#include <iostream>
#include <algorithm>
#include <stdexcept>

// *****************CREATURE*****************
// *****************CREATURE*****************


int8_t Creature::getHealth() const {
    return health;
}

bool Creature::decreaseHealth() {
    if (health == MIN_HEALTH) return false;

    --health;
    if (health == MIN_HEALTH) this->die();

    return true;
}

// *****************VAMPIRE*****************
// *****************VAMPIRE*****************

Vampire::Vampire() {
    health = 1;
}

Vampire::Vampire(const Vampire& vampire) {
    health = vampire.health;
}

Vampire::Vampire(int8_t health) {
    if (health <= MIN_HEALTH) throw std::invalid_argument("health must be positive");

    this->health = health > MAX_HEALTH ? MAX_HEALTH : health;
}

CreatureType Vampire::type() const {
    return CreatureType::Vampire;
}

bool Vampire::attack(Hunter& hunter) {
    if (this->health == MIN_HEALTH || hunter.getHealth() == MIN_HEALTH) return false;
    return hunter.decreaseHealth();
}


void Vampire::die() {
    std::cout << "The vampire died!\n";
}

// *****************Hunter*****************
// *****************Hunter*****************

Hunter::Hunter() : cartridges(MAX_CARTRIDGES) {
    health = MAX_HEALTH;
    // texture = IMG_LoadTexture(renderer, "./hunter.jpg");
    // speed = 0.4;
    // source = {0, 0, 256, 1024};
    // destination = {0, 0, 1024, 1024};
}

Hunter::Hunter(const Hunter& hunter) {
    health = hunter.health;
    cartridges = hunter.cartridges;

    // SDL_DestroyTexture(texture);
}

// void Hunter::handleEvents() {}

// void Hunter::update() {}

// void Hunter::draw() {
//     SDL_RenderTexture(renderer, texture, &source, &destination);
// }

Hunter::Hunter(int8_t health, int16_t cartridges) {
    if (health <= MIN_HEALTH || cartridges < MIN_CARTRIDGES) throw std::invalid_argument("health must be positive and cartridges must be non-negative");
    
    this->health = health >= MAX_HEALTH ? MAX_HEALTH : health;
    this->cartridges = cartridges >= MAX_CARTRIDGES ? MAX_CARTRIDGES : cartridges;
}

CreatureType Hunter::type() const {
    return CreatureType::Hunter;
}

bool Hunter::attack(Vampire& vampire) {
    if (this->health == MIN_HEALTH || vampire.getHealth() == MIN_HEALTH) return false;
    return vampire.decreaseHealth();
}

bool Hunter::increaseHealth(int8_t health) {
    if (this->health == MIN_HEALTH || health <= MIN_HEALTH) return false;

    health = health >= MAX_HEALTH ? 2 : health;

    this->health  = std::min(MAX_HEALTH, (this->health + health));
    return true;
}

int16_t Hunter::getCartridges() const{
    return cartridges;
}

bool Hunter::increaseCartridges(int16_t cartridges) {
    if (cartridges <= MIN_CARTRIDGES) return false;
    int16_t newNumberOfCartridges = this->cartridges + cartridges;
    this->cartridges = newNumberOfCartridges > MAX_CARTRIDGES ? MAX_CARTRIDGES : newNumberOfCartridges;
    return true;
}

void Hunter::die() {
    std::cout << "The hunter died!\n";
}