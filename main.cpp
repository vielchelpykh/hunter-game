#define SDL_MAIN_USE_CALLBACKS 1

#include "Creatures.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

SDL_Renderer* renderer;
SDL_Window* window;

Hunter* hunter = nullptr;
Vampire* vampire = nullptr;
SDL_Texture* roomTexture = nullptr;

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_CreateWindowAndRenderer("SDL3 GAME", 1024, 1024, 0, &window, &renderer);

    hunter = new Hunter(renderer);
    vampire = new Vampire(renderer);
    roomTexture = IMG_LoadTexture(renderer, "../img/firstRoom.jpg");

    if (!roomTexture) {
        SDL_Log("Room texture error: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event* event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }

    hunter->handleEvents();
    vampire->handleEvent();

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_FRect src = {0, 0, 1024, 1024};
    SDL_FRect dest = {0, 0, 1024, 1024};
    SDL_RenderTexture(renderer, roomTexture, &src, &dest);

    vampire->update();
    vampire->draw();

    hunter->update();
    hunter->draw();

    SDL_RenderPresent(renderer);
    SDL_Delay(16);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
    SDL_DestroyTexture(roomTexture);
    delete hunter;
}