#define SDL_MAIN_USE_CALLBACKS 1

#include "Creatures.hpp"
#include "Rooms.hpp"
#include "Tree.hpp"
#include "RoomsGenerator.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>


SDL_Renderer* renderer;
SDL_Window* window;

std::shared_ptr<Hunter> hunter = nullptr;
std::unique_ptr<Tree> tree = nullptr;

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_CreateWindowAndRenderer("SDL3 GAME", 1024, 1024, 0, &window, &renderer);

    hunter = std::make_shared<Hunter>(renderer);

    int8_t numberOfRooms = generateNumberOfRooms();
    std::queue<std::unique_ptr<OrdinaryRoom>> rooms = generateQueueOfRooms(numberOfRooms, renderer, hunter);
    tree = std::make_unique<Tree>(std::move(rooms));
    std::cout << *tree;

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event* event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }

    // hunter->handleEvents(); - должен стрелять при нажатии на пробле PS добавить визуализацию здоровья и патроново в првом верхем углу
    // tree->handleEvents();

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // SDL_FRect src = {0, 0, 1024, 1024};
    // SDL_FRect dest = {0, 0, 1024, 1024};
    // SDL_RenderTexture(renderer, roomTexture, &src, &dest);


    tree->update();
    tree->draw();

    hunter->update();
    hunter->draw();

    

    SDL_RenderPresent(renderer);
    SDL_Delay(16);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
    hunter.reset();
    // SDL_DestroyTexture(roomTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}