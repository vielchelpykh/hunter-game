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

Vampire::Vampire(SDL_Renderer* renderer) {
    health = 1;
    this->renderer = renderer;

    texture = IMG_LoadTexture(renderer, "../img/vampire.png");
    src = {0, 0, 156, 270};
    dest = {0, 0, 156, 270};
    speed = 5;
    idle.animationDelay = 150;
    idle.frames = 8;
    idle.y = 0;
}

void Vampire::handleEvent() {}

void Vampire::update() {
    Uint64 now = SDL_GetTicks();
    int delay = now - lastUpdate;
    if (delay > idle.animationDelay) {
        lastUpdate = now;
        currentIndexOfSprite = (currentIndexOfSprite + 1) % idle.frames;
        src.x = currentIndexOfSprite * 156;
    }
}
void Vampire::draw() {
    SDL_RenderTexture(renderer, texture, &src, &dest);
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

Hunter::Hunter(SDL_Renderer* renderer) : cartridges(MAX_CARTRIDGES) {
    health = MAX_HEALTH;
    this->renderer = renderer;

    texture = IMG_LoadTexture(this->renderer, "../img/hunter.png");
    
    if (!texture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    }

    src = {0, 0, 208, 300};
    speed = 5;
    dest = {408, 377, 208, 300};

    idle.animationDelay = 150;
    idle.frames = 6;
    idle.y = 0;
}

Hunter::~Hunter() {
    SDL_DestroyTexture(texture);
}


void Hunter::handleEvents() {}

void Hunter::update() {
    const bool* keys = SDL_GetKeyboardState(NULL);

    if (keys[SDL_SCANCODE_W] && dest.y > 4) {
        dest.y -= speed;
    } else if (keys[SDL_SCANCODE_S] && dest.y < 629) {
        dest.y += speed;
    } else if (keys[SDL_SCANCODE_A] && dest.x > 4) {
        dest.x -= speed;
    } else if (keys[SDL_SCANCODE_D] && dest.x < 749) {
        dest.x += speed;
    }

    Uint64 now = SDL_GetTicks();
    int delay = now - lastUpdate;
    if (delay > idle.animationDelay) {
        lastUpdate = now;
        currentIndexOfSprite = (currentIndexOfSprite + 1) % idle.frames;
        src.x = currentIndexOfSprite * 208;
    }
}

void Hunter::draw() {
    SDL_RenderTexture(renderer, texture, &src, &dest);
}


Hunter::Hunter(const Hunter& hunter) {
    health = hunter.health;
    cartridges = hunter.cartridges;
}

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