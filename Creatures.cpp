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
    idleTexture = creature.idleTexture;
    src = creature.src;
    speed = creature.speed;
    dest = creature.dest;
    currentAnimationType = creature.currentAnimationType;
    audioManager = creature.audioManager;
}

int8_t Creature::getHealth() const {
    return health;
}

bool Creature::decreaseHealth() {
    if (health == MIN_HEALTH) return false;

    --health;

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

Vampire::Vampire(SDL_Renderer* renderer, std::shared_ptr<AudioManager> audioManager) {
    health = 1;
    this->renderer = renderer;
    this->audioManager = audioManager;
    animationsSettings();
}

void Vampire::animationsSettings() {
    SDL_Texture* loadedTexture = IMG_LoadTexture(renderer, "../img/creatures/vampire/vampireIdle.png");
    if (!loadedTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        idleTexture = std::shared_ptr<SDL_Texture>(loadedTexture, SDL_DestroyTexture);
    }

    loadedTexture = IMG_LoadTexture(renderer, "../img/creatures/vampire/vampireDie.png");
    if (!loadedTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        dieTexture = std::shared_ptr<SDL_Texture>(loadedTexture, SDL_DestroyTexture);
    }

    loadedTexture = IMG_LoadTexture(renderer, "../img/creatures/vampire/vampireAttack.png");
    if (!loadedTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        attackTexture = std::shared_ptr<SDL_Texture>(loadedTexture, SDL_DestroyTexture);
    }

    idleSrc = {156, 270};
    dieSrc = {159, 300};
    attackSrc = {150, 300};

    src = {0, 0, idleSrc[0], idleSrc[1]};
    dest = {408, 200, idleSrc[0], idleSrc[1]};
    speed = 5;
    
    idle.animationDelay = 150;
    idle.frames = 8;
    idle.y = 0;

    dieAnimation.animationDelay = 150;
    dieAnimation.frames = 12;
    dieAnimation.y = 0;

    attackAnimation.animationDelay = 150;
    attackAnimation.frames = 12;
    attackAnimation.y = 0;

    currentAnimationType = AnimationType::Idle;
    stepsOfDieAnimation = 0;
    isDie = false;
    isTimerStart = false;
    delayOfAttack = 3000;
    stepsOfAttackAnimation = 0;
    isAttack = false;
    numberOfAttack = 0;
}

void Vampire::handleEvents() const{}

void Vampire::update() {
    if (idle.frames <= 0) return;
    
    if (stepsOfDieAnimation == 12) {
        isDie = true;
        return;
    }

    if (health == 0 && currentAnimationType != AnimationType::Die) {
        currentAnimationType = AnimationType::Die;
        currentIndexOfSprite = 0;
        src.w = dieSrc[0];
        stepsOfAttackAnimation = 0;
        isTimerStart = false;
        isAttack = false;
    } else {
        if (!isTimerStart) {
                isTimerStart = true;
                timeStarting = SDL_GetTicks();
                numberOfAttack++;
        } else {
            if (
                SDL_GetTicks() - timeStarting > delayOfAttack && 
                currentAnimationType != AnimationType::Attack && numberOfAttack <= 3
            ) {
                currentAnimationType = AnimationType::Attack;
                currentIndexOfSprite = 0;
                src.w = attackSrc[0];
                stepsOfAttackAnimation = 0;
            }
        }
    
        if (stepsOfAttackAnimation == 12) {
            stepsOfAttackAnimation = 0;
            currentAnimationType = AnimationType::Idle;
            isTimerStart = false;
            isAttack = false;
        }
    }

    Uint64 now = SDL_GetTicks();
    int delay = now - lastUpdate;
    if (delay > idle.animationDelay) {
        lastUpdate = now;
        if (currentAnimationType == AnimationType::Idle) {
            currentIndexOfSprite = (currentIndexOfSprite + 1) % idle.frames;
            src.x = currentIndexOfSprite * idleSrc[0];
        } else if (currentAnimationType == AnimationType::Die) {
            currentIndexOfSprite = (currentIndexOfSprite + 1) % dieAnimation.frames;
            src.x = currentIndexOfSprite * dieSrc[0];
            stepsOfDieAnimation++;
        } else if (currentAnimationType == AnimationType::Attack) {
            currentIndexOfSprite = (currentIndexOfSprite + 1) % attackAnimation.frames;
            src.x = currentIndexOfSprite * attackSrc[0];
            stepsOfAttackAnimation++;
        }
    }
}

bool Vampire::getIsAttack() const {
    return isAttack;
}

int Vampire::getStepsOfAttackAnimation() const {
    return stepsOfAttackAnimation;
}

void Vampire::draw() const{
    if (stepsOfDieAnimation == 12) return;

    if (currentAnimationType == AnimationType::Idle) {
        SDL_RenderTexture(renderer, idleTexture.get(), &src, &dest);
        audioManager->setIsPlayVampireAttackFalse();

    } else if (currentAnimationType == AnimationType::Die) {
        SDL_RenderTexture(renderer, dieTexture.get(), &src, &dest);

        if (!audioManager->getIsPlayVampireDie()) {
            audioManager->playVampireDie();
        }
    } else if (currentAnimationType == AnimationType::Attack) {
        SDL_RenderTexture(renderer, attackTexture.get(), &src, &dest);

        if (!audioManager->getIsPlayVampireAttack()) {
            audioManager->playVampireAttack();
        }
    }
}

Vampire::Vampire(const Vampire& vampire) : Creature(vampire) {
    dieSrc = vampire.dieSrc;
    dieAnimation = vampire.dieAnimation;
    currentAnimationType = vampire.currentAnimationType;
    stepsOfDieAnimation = vampire.stepsOfDieAnimation;
    isDie = vampire.isDie;
    dieTexture = vampire.dieTexture;
    idleSrc = vampire.idleSrc;
    attackAnimation = vampire.attackAnimation;
    isTimerStart = vampire.isTimerStart;
    timeStarting = vampire.timeStarting;
    delayOfAttack = vampire.delayOfAttack;
    attackSrc = vampire.attackSrc;
    stepsOfAttackAnimation = vampire.stepsOfAttackAnimation;
    attackTexture = vampire.attackTexture;
    isAttack = vampire.isAttack;
    numberOfAttack = vampire.numberOfAttack;
}

Vampire::Vampire(
    SDL_Renderer* renderer, 
    std::shared_ptr<AudioManager> audioManager, 
    int8_t health
) {
    if (health <= MIN_HEALTH) throw std::invalid_argument("health must be positive");

    this->health = health > MAX_HEALTH ? MAX_HEALTH : health;
    this->renderer = renderer;
    this->audioManager = audioManager;

    animationsSettings();
}

CreatureType Vampire::type() const {
    return CreatureType::Vampire;
}

bool Vampire::attack(Hunter& hunter) {
    if (this->health == MIN_HEALTH || hunter.getHealth() == MIN_HEALTH) return false;
    isAttack = true;
    return hunter.decreaseHealth();
}

// *****************Hunter*****************
// *****************Hunter*****************

Hunter::Hunter(SDL_Renderer* renderer, std::shared_ptr<AudioManager> audioManager) : cartridges(MAX_CARTRIDGES) {
    health = MAX_HEALTH;
    this->renderer = renderer;
    this->audioManager = audioManager;
    animationsSettings();
}

void Hunter::animationsSettings() {
    SDL_Texture* loadedTexture = IMG_LoadTexture(renderer, "../img/creatures/hunter/hunterIdle.png");
    if (!loadedTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        idleTexture = std::shared_ptr<SDL_Texture>(loadedTexture, SDL_DestroyTexture);
    }

    loadedTexture = IMG_LoadTexture(renderer, "../img/creatures/hunter/hunterShoot.png");
    if (!loadedTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        shootTexture = std::shared_ptr<SDL_Texture>(loadedTexture, SDL_DestroyTexture);
    }

    loadedTexture = IMG_LoadTexture(renderer, "../img/icons/heartRed.png");
    if (!loadedTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        heartRedTexture = std::shared_ptr<SDL_Texture>(loadedTexture, SDL_DestroyTexture);
    }

    loadedTexture = IMG_LoadTexture(renderer, "../img/icons/heartBlack.png");
    if (!loadedTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        heartBlackTexture = std::shared_ptr<SDL_Texture>(loadedTexture, SDL_DestroyTexture);
    }

    loadedTexture = IMG_LoadTexture(renderer, "../img/icons/cartridge.png");
    if (!loadedTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        cartridgeTexture = std::shared_ptr<SDL_Texture>(loadedTexture, SDL_DestroyTexture);
    }

    loadedTexture = IMG_LoadTexture(renderer, "../img/icons/numbers.png");
    if (!loadedTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        numbersTexture = std::shared_ptr<SDL_Texture>(loadedTexture, SDL_DestroyTexture);
    }

    idleSrc = {208, 300};
    shootSrc = {196, 300};

    src = {0, 0, idleSrc[0], idleSrc[1]};
    dest = {408, 377, idleSrc[0], idleSrc[1]};
    speed = 5;

    idle.animationDelay = 150;
    idle.frames = 6;
    idle.y = 0;

    shoot.animationDelay = 150;
    shoot.frames = 10;
    shoot.y = 0;

    currentAnimationType = AnimationType::Idle;
    cycleOfShootAnimation = true;
    isCartridges = true;
    stepsOfShootAnimation = 0;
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
    if ((keys[SDL_SCANCODE_SPACE] || !cycleOfShootAnimation) && isCartridges) {
        if (stepsOfShootAnimation == 0) {
            currentIndexOfSprite = 0;
            src.w = shootSrc[0];
            cartridges--;
        }
        cycleOfShootAnimation = false;
        currentAnimationType = AnimationType::Shoot;
    }

    if (stepsOfShootAnimation == 10) {
        stepsOfShootAnimation = 0;
        currentIndexOfSprite = 0;
        cycleOfShootAnimation = true;
        currentAnimationType = AnimationType::Idle;
        src.w = idleSrc[0];
        isCartridges = cartridges > 0 ? true : false;
    }

    Uint64 now = SDL_GetTicks();
    int delay = now - lastUpdate;
    if (delay > idle.animationDelay) {
        lastUpdate = now;
        if (currentAnimationType == AnimationType::Idle) {
            currentIndexOfSprite = (currentIndexOfSprite + 1) % idle.frames;
            src.x = currentIndexOfSprite * idleSrc[0];
        } else if (currentAnimationType == AnimationType::Shoot) {
            currentIndexOfSprite = (currentIndexOfSprite + 1) % shoot.frames;
            src.x = currentIndexOfSprite * shootSrc[0];
            stepsOfShootAnimation++;
        }
    }
}

void Hunter::draw() const {
    if (currentAnimationType == AnimationType::Idle) {
        SDL_RenderTexture(renderer, idleTexture.get(), &src, &dest);
        audioManager->setIsPlayHunterShootFalse();
    } else if (currentAnimationType == AnimationType::Shoot) {
        SDL_RenderTexture(renderer, shootTexture.get(), &src, &dest);

        if (!audioManager->getIsPlayHunterShoot()) {
            audioManager->playHunterShoot();
        }
    }

    if (health == 3) {
        SDL_RenderTexture(renderer, idleTexture.get(), &src, &dest);
    }
}

Hunter::Hunter(const Hunter& hunter) : Creature(hunter) {
    cartridges = hunter.cartridges;
    shootTexture = hunter.shootTexture;
    isCartridges = hunter.isCartridges;
    stepsOfShootAnimation = hunter.stepsOfShootAnimation;
    cycleOfShootAnimation = hunter.cycleOfShootAnimation;
}

Hunter::Hunter(SDL_Renderer* renderer, std::shared_ptr<AudioManager> audioManager, int8_t health, int16_t cartridges) {
    if (health <= MIN_HEALTH || cartridges < MIN_CARTRIDGES) throw std::invalid_argument("health must be positive and cartridges must be non-negative");
    
    this->health = health >= MAX_HEALTH ? MAX_HEALTH : health;
    this->cartridges = cartridges >= MAX_CARTRIDGES ? MAX_CARTRIDGES : cartridges;

    this->renderer = renderer;
    this->audioManager = audioManager;

    animationsSettings();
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

int Hunter::getStepsOfShootAnimation() const {
    return stepsOfShootAnimation;
}