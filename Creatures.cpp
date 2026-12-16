#include "Creatures.hpp"
#include <iostream>
#include <algorithm>
#include <stdexcept>


// *****************CREATURE*****************
// *****************CREATURE*****************

Creature::Creature(const Creature& creature) {
    health = creature.health;
    renderer = creature.renderer;
    idle = creature.idle;
    currentIndexOfSprite = creature.currentIndexOfSprite;
    lastUpdate = creature.lastUpdate;
    texture = creature.texture;
    src = creature.src;
    speed = creature.speed;
    dest = creature.dest;
}

int8_t Creature::getHealth() const {
    return health;
}

bool Creature::decreaseHealth() {
    if (health == MIN_HEALTH) return false;

    --health;
    if (health == MIN_HEALTH) this->die();

    return true;
}

SDL_FRect Creature::getDest() const {
    return dest;
}

void Creature::setDest(SDL_FRect dest) {
    this->dest = dest;
}

// *****************VAMPIRE*****************
// *****************VAMPIRE*****************

Vampire::Vampire(SDL_Renderer* renderer) {
    health = 1;
    this->renderer = renderer;

    SDL_Texture* loadedTexture = IMG_LoadTexture(renderer, "../img/creatures/vampire/vampireIdle.png");
    if (!loadedTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        texture = std::shared_ptr<SDL_Texture>(loadedTexture, SDL_DestroyTexture);
    }

    src = {0, 0, 156, 270};
    dest = {408, 200, 156, 270};
    speed = 5;
    
    idle.animationDelay = 150;
    idle.frames = 8;
    idle.y = 0;
}

void Vampire::handleEvents() const{}

void Vampire::update() {
    if (idle.frames <= 0) return;
    
    Uint64 now = SDL_GetTicks();
    int delay = now - lastUpdate;
    if (delay > idle.animationDelay) {
        lastUpdate = now;
        currentIndexOfSprite = (currentIndexOfSprite + 1) % idle.frames;
        src.x = currentIndexOfSprite * 156;
    }
}

void Vampire::draw() const{
    SDL_RenderTexture(renderer, texture.get(), &src, &dest);
}

Vampire::Vampire(const Vampire& vampire) : Creature(vampire) {}

Vampire::Vampire(SDL_Renderer* renderer, int8_t health) {
    if (health <= MIN_HEALTH) throw std::invalid_argument("health must be positive");

    this->health = health > MAX_HEALTH ? MAX_HEALTH : health;
    this->renderer = renderer;

    src = {0, 0, 156, 270};
    dest = {408, 200, 156, 270};
    speed = 5;

    idle.animationDelay = 150;
    idle.frames = 8;
    idle.y = 0;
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

    SDL_Texture* loadedTexture = IMG_LoadTexture(renderer, "../img/creatures/hunter/hunterIdle.png");
    if (!loadedTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        texture = std::shared_ptr<SDL_Texture>(loadedTexture, SDL_DestroyTexture);
    }
    
    src = {0, 0, 208, 300};
    speed = 5;
    dest = {408, 377, 208, 300};

    idle.animationDelay = 150;
    idle.frames = 6;
    idle.y = 0;
}

void Hunter::handleEvents() const {}

void Hunter::update() {
    if (idle.frames <= 0) return;

    const bool* keys = SDL_GetKeyboardState(NULL);

    if (keys[SDL_SCANCODE_W] && dest.y > 4) {
        dest.y -= speed;
    }
    if (keys[SDL_SCANCODE_S] && dest.y < 550) {
        dest.y += speed;
    }
    if (keys[SDL_SCANCODE_A] && dest.x > 100) {
        dest.x -= speed;
    }
    if (keys[SDL_SCANCODE_D] && dest.x < 749) {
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

void Hunter::draw() const {
    SDL_RenderTexture(renderer, texture.get(), &src, &dest);
}

Hunter::Hunter(const Hunter& hunter) : Creature(hunter) {
    cartridges = hunter.cartridges;
}

Hunter::Hunter(SDL_Renderer* renderer, int8_t health, int16_t cartridges) {
    if (health <= MIN_HEALTH || cartridges < MIN_CARTRIDGES) throw std::invalid_argument("health must be positive and cartridges must be non-negative");
    
    this->health = health >= MAX_HEALTH ? MAX_HEALTH : health;
    this->cartridges = cartridges >= MAX_CARTRIDGES ? MAX_CARTRIDGES : cartridges;

    this->renderer = renderer;

    src = {0, 0, 208, 300};
    speed = 5;
    dest = {408, 377, 208, 300};

    idle.animationDelay = 150;
    idle.frames = 6;
    idle.y = 0;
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