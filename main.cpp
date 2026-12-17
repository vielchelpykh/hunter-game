#define SDL_MAIN_USE_CALLBACKS 1

#include "Creatures.hpp"
#include "Rooms.hpp"
#include "Tree.hpp"
#include "roomsGenerator.hpp"
#include "AudioManager.hpp"
#include "State.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_mixer/SDL_mixer.h>


SDL_Renderer* renderer;
SDL_Window* window;

std::shared_ptr<Hunter> hunter = nullptr;
std::unique_ptr<Tree> tree = nullptr;
std::unique_ptr<State> state = nullptr;

MIX_Mixer* mixer = nullptr;
std::shared_ptr<AudioManager> audioManager = nullptr;

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_CreateWindowAndRenderer("SDL3 GAME", 1024, 1024, 0, &window, &renderer);

    if (!MIX_Init()) {
        SDL_Log("Mixer initialization error: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    mixer = MIX_CreateMixerDevice(
        SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
        nullptr
    );

    if (!mixer) {
        SDL_Log("Mixer device error: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    audioManager = std::make_shared<AudioManager>(mixer);

    hunter = std::make_shared<Hunter>(renderer, audioManager);
    state = std::make_unique<State>(hunter, renderer);

    int8_t numberOfRooms = generateNumberOfRooms();
    std::queue<std::unique_ptr<OrdinaryRoom>> rooms = generateQueueOfRooms(
        numberOfRooms, 
        renderer, 
        hunter, 
        audioManager
    );
    tree = std::make_unique<Tree>(std::move(rooms), renderer, audioManager);
    std::cout << *tree;

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event* event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    tree->update();
    tree->draw();

    if (!tree->getWin() && !tree->getDie() && !tree->getJustCreate()) {
        hunter->update();
        hunter->draw();
    }

    state->draw();

    SDL_RenderPresent(renderer);
    SDL_Delay(16);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
    hunter.reset();
    tree.reset();
    audioManager.reset();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    MIX_Quit();
}