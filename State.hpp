#pragma once

#include <memory>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "Creatures.hpp"

class State {
private:
    std::shared_ptr<Hunter> hunter;
    SDL_Renderer* renderer;
    std::shared_ptr<SDL_Texture> heartRedTexture = nullptr;
    std::shared_ptr<SDL_Texture> heartBlackTexture = nullptr;
    std::shared_ptr<SDL_Texture> cartridgeTexture = nullptr;
    std::shared_ptr<SDL_Texture> numbersTexture = nullptr;
    std::shared_ptr<SDL_Texture> hunterStateTexture = nullptr;
public:
    State(std::shared_ptr<Hunter> hunter, SDL_Renderer* renderer);

    void draw();
};