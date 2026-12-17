/**
 * @file main.cpp
 * @brief Contains the main entry point of the game, SDL initialization,
 *        event handling, game loop, and resource cleanup.
 *
 * Initializes SDL3, SDL3_mixer, the audio manager, hunter, game state,
 * and the room tree. Controls the game execution through SDL callbacks.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */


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


/**
 * @brief Pointer to the SDL renderer used for drawing game objects.
 */
SDL_Renderer* renderer;

/**
 * @brief Pointer to the SDL window in which the game is displayed.
 */
SDL_Window* window;

/**
 * @brief Shared pointer to the player-controlled hunter.
 */
std::shared_ptr<Hunter> hunter = nullptr;

/**
 * @brief Unique pointer to the tree containing the generated game rooms.
 */
std::unique_ptr<Tree> tree = nullptr;

/**
 * @brief Unique pointer to the current game state manager.
 */
std::unique_ptr<State> state = nullptr;

/**
 * @brief Pointer to the SDL_mixer device used for audio playback.
 */
MIX_Mixer* mixer = nullptr;

/**
 * @brief Shared pointer to the audio manager responsible for game sounds and music.
 */
std::shared_ptr<AudioManager> audioManager = nullptr;


/**
 * @brief Initializes SDL and creates the main game resources.
 *
 * Initializes video and audio systems, creates the window and renderer,
 * sets up the audio manager, hunter, game state, and generates the room tree.
 *
 * @param appstate Pointer to the application state.
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line argument strings.
 * @return SDL_APP_CONTINUE if initialization succeeds,
 *         SDL_APP_FAILURE if mixer initialization or device creation fails.
 */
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


/**
 * @brief Processes SDL events.
 *
 * Checks for the quit event and requests application termination
 * when the user closes the game.
 *
 * @param appstate Pointer to the application state.
 * @param event Pointer to the SDL event being processed.
 * @return SDL_APP_SUCCESS if the quit event is received,
 *         SDL_APP_CONTINUE otherwise.
 */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event* event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    
    return SDL_APP_CONTINUE;
}

/**
 * @brief Executes one iteration of the game loop.
 *
 * Clears the screen, updates and draws the room tree,
 * updates and draws the hunter when the game is active,
 * renders the current game state, and presents the frame.
 *
 * @param appstate Pointer to the application state.
 * @return SDL_APP_CONTINUE to continue game execution.
 */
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

/**
 * @brief Releases game resources and shuts down the audio system.
 *
 * Resets shared and unique pointers, destroys the renderer and window,
 * and shuts down SDL_mixer.
 *
 * @param appstate Pointer to the application state.
 * @param result Result returned by the application.
 */
void SDL_AppQuit(void* appstate, SDL_AppResult result) {
    hunter.reset();
    tree.reset();
    audioManager.reset();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    MIX_Quit();
}