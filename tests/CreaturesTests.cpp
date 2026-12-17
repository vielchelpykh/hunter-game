
#include "Creatures.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>

void testVampireConstructor(SDL_Renderer* renderer) {
    std::shared_ptr<AudioManager> audioManager = nullptr;

    Vampire vampire(renderer, audioManager);

    assert(vampire.getHealth() == 1);
    assert(vampire.type() == CreatureType::Vampire);
    assert(!vampire.getIsAttack());
    assert(vampire.getStepsOfAttackAnimation() == 0);

    Vampire vampireWithHealth(renderer, audioManager, 2);
    assert(vampireWithHealth.getHealth() == 2);

    Vampire vampireWithMaximumHealth(renderer, audioManager, 100);
    assert(vampireWithMaximumHealth.getHealth() == MAX_HEALTH);

    bool exceptionThrown = false;

    try {
        Vampire invalidVampire(renderer, audioManager, 0);
    } catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    std::cout << "Vampire constructor tests passed\n";
}

void testHunterConstructor(SDL_Renderer* renderer) {
    std::shared_ptr<AudioManager> audioManager = nullptr;

    Hunter hunter(renderer, audioManager);

    assert(hunter.getHealth() == MAX_HEALTH);
    assert(hunter.getCartridges() == MAX_CARTRIDGES);
    assert(hunter.type() == CreatureType::Hunter);
    assert(hunter.getStepsOfShootAnimation() == 0);

    Hunter customHunter(renderer, audioManager, 2, 5);

    assert(customHunter.getHealth() == 2);
    assert(customHunter.getCartridges() == 5);

    Hunter hunterWithMaximumValues(renderer, audioManager, 100, 100);

    assert(hunterWithMaximumValues.getHealth() == MAX_HEALTH);
    assert(hunterWithMaximumValues.getCartridges() == MAX_CARTRIDGES);

    bool invalidHealthException = false;

    try {
        Hunter invalidHunter(renderer, audioManager, 0, 5);
    } catch (const std::invalid_argument&) {
        invalidHealthException = true;
    }

    assert(invalidHealthException);

    bool invalidCartridgesException = false;

    try {
        Hunter invalidHunter(renderer, audioManager, 2, -1);
    } catch (const std::invalid_argument&) {
        invalidCartridgesException = true;
    }

    assert(invalidCartridgesException);

    std::cout << "Hunter constructor tests passed\n";
}

void testHealthManagement(SDL_Renderer* renderer) {
    std::shared_ptr<AudioManager> audioManager = nullptr;

    Hunter hunter(renderer, audioManager);

    assert(hunter.getHealth() == 3);

    assert(hunter.decreaseHealth());
    assert(hunter.getHealth() == 2);

    assert(hunter.decreaseHealth());
    assert(hunter.getHealth() == 1);

    assert(hunter.decreaseHealth());
    assert(hunter.getHealth() == 0);

    assert(!hunter.decreaseHealth());
    assert(hunter.getHealth() == 0);

    hunter.increaseHealth(2);
    assert(hunter.getHealth() == 0);

    Hunter livingHunter(renderer, audioManager, 1, 5);

    assert(livingHunter.increaseHealth(1));
    assert(livingHunter.getHealth() == 2);

    assert(livingHunter.increaseHealth(2));
    assert(livingHunter.getHealth() == MAX_HEALTH);

    assert(livingHunter.increaseHealth(1));
    assert(livingHunter.getHealth() == MAX_HEALTH);

    assert(!livingHunter.increaseHealth(0));
    assert(!livingHunter.increaseHealth(-1));

    Hunter hunterWithOneHealth(renderer, audioManager, 1, 5);

    assert(hunterWithOneHealth.increaseHealth(3));
    assert(hunterWithOneHealth.getHealth() == 3);

    std::cout << "Health management tests passed\n";
}

void testHunterCartridges(SDL_Renderer* renderer) {
    std::shared_ptr<AudioManager> audioManager = nullptr;

    Hunter hunter(renderer, audioManager, 3, 5);

    assert(hunter.getCartridges() == 5);

    assert(hunter.increaseCartridges(2));
    assert(hunter.getCartridges() == 7);

    assert(hunter.increaseCartridges(10));
    assert(hunter.getCartridges() == MAX_CARTRIDGES);

    assert(!hunter.increaseCartridges(0));
    assert(!hunter.increaseCartridges(-1));

    assert(hunter.getCartridges() == MAX_CARTRIDGES);

    Hunter hunterWithoutCartridges(renderer, audioManager, 3, 0);

    assert(hunterWithoutCartridges.getCartridges() == 0);

    assert(hunterWithoutCartridges.increaseCartridges(1));
    assert(hunterWithoutCartridges.getCartridges() == 1);

    std::cout << "Hunter cartridges tests passed\n";
}

void testHunterAttack(SDL_Renderer* renderer) {
    std::shared_ptr<AudioManager> audioManager = nullptr;

    Hunter hunter(renderer, audioManager);
    Vampire vampire(renderer, audioManager);

    assert(vampire.getHealth() == 1);

    assert(hunter.attack(vampire));
    assert(vampire.getHealth() == 0);

    assert(!hunter.attack(vampire));
    assert(vampire.getHealth() == 0);

    // The attack method itself does not spend cartridges.
    assert(hunter.getCartridges() == MAX_CARTRIDGES);

    Hunter deadHunter(renderer, audioManager);
    deadHunter.kill();

    Vampire anotherVampire(renderer, audioManager);

    assert(!deadHunter.attack(anotherVampire));
    assert(anotherVampire.getHealth() == 1);

    std::cout << "Hunter attack tests passed\n";
}

void testVampireAttack(SDL_Renderer* renderer) {
    std::shared_ptr<AudioManager> audioManager = nullptr;

    Hunter hunter(renderer, audioManager);
    Vampire vampire(renderer, audioManager);

    assert(vampire.attack(hunter));
    assert(hunter.getHealth() == 2);
    assert(vampire.getIsAttack());

    assert(vampire.attack(hunter));
    assert(hunter.getHealth() == 1);

    assert(vampire.attack(hunter));
    assert(hunter.getHealth() == 0);

    assert(!vampire.attack(hunter));
    assert(hunter.getHealth() == 0);

    Vampire deadVampire(renderer, audioManager);
    deadVampire.decreaseHealth();

    Hunter anotherHunter(renderer, audioManager);

    assert(!deadVampire.attack(anotherHunter));
    assert(anotherHunter.getHealth() == 3);

    std::cout << "Vampire attack tests passed\n";
}

void testHunterKill(SDL_Renderer* renderer) {
    std::shared_ptr<AudioManager> audioManager = nullptr;

    Hunter hunter(renderer, audioManager);

    hunter.kill();

    assert(hunter.getHealth() == 0);

    hunter.kill();

    assert(hunter.getHealth() == 0);

    std::cout << "Hunter kill tests passed\n";
}

void testCreaturePosition(SDL_Renderer* renderer) {
    std::shared_ptr<AudioManager> audioManager = nullptr;

    Hunter hunter(renderer, audioManager);

    SDL_FRect newPosition = {100.0f, 200.0f, 50.0f, 60.0f};

    hunter.setDest(newPosition);

    SDL_FRect actualPosition = hunter.getDest();

    assert(actualPosition.x == 100.0f);
    assert(actualPosition.y == 200.0f);
    assert(actualPosition.w == 50.0f);
    assert(actualPosition.h == 60.0f);

    std::cout << "Creature position tests passed\n";
}

void testHunterCopy(SDL_Renderer* renderer) {
    std::shared_ptr<AudioManager> audioManager = nullptr;

    Hunter original(renderer, audioManager, 2, 5);

    SDL_FRect position = {10.0f, 20.0f, 30.0f, 40.0f};
    original.setDest(position);

    Hunter copy(original);

    assert(copy.getHealth() == original.getHealth());
    assert(copy.getCartridges() == original.getCartridges());
    assert(copy.type() == CreatureType::Hunter);

    SDL_FRect copiedPosition = copy.getDest();

    assert(copiedPosition.x == position.x);
    assert(copiedPosition.y == position.y);
    assert(copiedPosition.w == position.w);
    assert(copiedPosition.h == position.h);

    copy.decreaseHealth();

    assert(copy.getHealth() == 1);
    assert(original.getHealth() == 2);

    std::cout << "Hunter copy tests passed\n";
}

void testVampireCopy(SDL_Renderer* renderer) {
    std::shared_ptr<AudioManager> audioManager = nullptr;

    Vampire original(renderer, audioManager, 2);

    SDL_FRect position = {50.0f, 60.0f, 70.0f, 80.0f};
    original.setDest(position);

    Vampire copy(original);

    assert(copy.getHealth() == original.getHealth());
    assert(copy.type() == CreatureType::Vampire);

    SDL_FRect copiedPosition = copy.getDest();

    assert(copiedPosition.x == position.x);
    assert(copiedPosition.y == position.y);
    assert(copiedPosition.w == position.w);
    assert(copiedPosition.h == position.h);

    copy.decreaseHealth();

    assert(copy.getHealth() == 1);
    assert(original.getHealth() == 2);

    std::cout << "Vampire copy tests passed\n";
}

int main() {
    std::cout << "\n----->>> Creatures tests start!\n\n\n";
    
    if (!SDL_Init(0)) {
        std::cerr << "SDL initialization error: " << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Surface* surface = SDL_CreateSurface(
        1,
        1,
        SDL_PIXELFORMAT_RGBA32
    );

    assert(surface != nullptr);

    SDL_Renderer* renderer = SDL_CreateSoftwareRenderer(surface);

    assert(renderer != nullptr);

    testVampireConstructor(renderer);
    testHunterConstructor(renderer);
    testHealthManagement(renderer);
    testHunterCartridges(renderer);
    testHunterAttack(renderer);
    testVampireAttack(renderer);
    testHunterKill(renderer);
    testCreaturePosition(renderer);
    testHunterCopy(renderer);
    testVampireCopy(renderer);

    SDL_DestroyRenderer(renderer);
    SDL_DestroySurface(surface);

    SDL_Quit();

    std::cout << "\n----->>> All Creatures tests passed!\n\n\n";

    return 0;
}
