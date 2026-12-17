/**
 * @file State.cpp
 * @brief Implements the rendering of the hunter's game status panel.
 *
 * Implements the State class functionality, including loading HUD
 * textures and displaying the hunter's health, remaining cartridges,
 * and status panel using SDL3 rendering functions.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */


#include "State.hpp"
#include <string>


State::State(
    std::shared_ptr<Hunter> hunter, 
    SDL_Renderer* renderer
) : hunter(hunter), renderer(renderer) {
    SDL_Texture* loadedTexture = IMG_LoadTexture(renderer, "../img/icons/heartRed.png");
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

    loadedTexture = IMG_LoadTexture(renderer, "../img/icons/hunterState.png");
    if (!loadedTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        hunterStateTexture = std::shared_ptr<SDL_Texture>(loadedTexture, SDL_DestroyTexture);
    }
}
    
void State::draw() {
    SDL_FRect stateSrc = {0, 0, 521, 221};
    SDL_FRect stateDest = {503, 0, 521, 221};
    SDL_RenderTexture(renderer, hunterStateTexture.get(), &stateSrc, &stateDest);

    SDL_FRect heartsSrc = {0, 0, 68, 59};
    SDL_FRect heartDest = {565, 90, 68, 59};

    for (size_t i = 0; i < hunter->getHealth(); i++) {
        SDL_RenderTexture(renderer, heartRedTexture.get(), &heartsSrc, &heartDest);
        heartDest.x += 73;
    }
    for (size_t i = 0; i < 3 - hunter->getHealth(); i++) {
        SDL_RenderTexture(renderer, heartBlackTexture.get(), &heartsSrc, &heartDest);
        heartDest.x += 73;
    }
    heartDest.x = 565;

    SDL_FRect cartridgeSrc = {0, 0, 38, 52};
    SDL_FRect cartridgeDest = {833, 94, 38, 52};
    SDL_RenderTexture(renderer, cartridgeTexture.get(), &cartridgeSrc, &cartridgeDest);

    SDL_FRect numbersSrc = {0, 0, 31, 49};
    SDL_FRect numbersDest = {881, 95, 31, 49};
    int16_t cartringesNumber = hunter->getCartridges();
    std::string cartringesString = std::to_string(cartringesNumber);
    for (size_t i = 0; i < cartringesString.size(); i++) {
        int digit = cartringesString[i] - '0';
        numbersSrc.x = 31*digit;
        SDL_RenderTexture(renderer, numbersTexture.get(), &numbersSrc, &numbersDest);
        numbersDest.x += 31;
    }
    numbersDest.x = 881;
}