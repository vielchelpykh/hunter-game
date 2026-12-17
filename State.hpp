/**
 * @file State.hpp
 * @brief Contains the State class for displaying the hunter's game status.
 *
 * Provides functionality for loading and rendering the HUD elements,
 * including the hunter's health, remaining cartridges, and status panel.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */


#pragma once


#include <memory>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "Creatures.hpp"


/**
 * @class State
 * @brief Manages and displays the hunter's current game status.
 *
 * Stores a reference to the hunter, the SDL renderer, and textures
 * used to display the HUD. The status panel shows the hunter's
 * remaining health as heart icons and the number of available
 * cartridges.
 */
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
    /**
     * @brief Constructs the hunter's status panel.
     *
     * Stores the hunter and renderer pointers and loads the textures
     * required to display the status panel, health icons, cartridge
     * icon, and numerical values.
     *
     * @param hunter Shared pointer to the hunter whose status is displayed.
     * @param renderer Pointer to the SDL renderer used to draw the HUD.
     */
    State(std::shared_ptr<Hunter> hunter, SDL_Renderer* renderer);

    /**
     * @brief Draws the hunter's current status on the screen.
     *
     * Renders the status panel, displays red heart icons for the
     * hunter's remaining health and black heart icons for missing
     * health points. Also displays the cartridge icon and the
     * current number of available cartridges using the number texture.
     */
    void draw();
};