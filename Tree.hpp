#pragma once


#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

#include <map>
#include <memory>
#include <cstdint>
#include <iostream>
#include <queue>

#include "Rooms.hpp"
#include "AudioManager.hpp"

struct Node {
    Node* parent = nullptr;
    std::unique_ptr<OrdinaryRoom> currentRoom;
    int8_t numberOfDoors = 0;
    std::map<std::string, std::unique_ptr<Node>> children;    
};

class Tree {
private:
    std::unique_ptr<Node> root;
    static std::unique_ptr<Node> createNewNode(std::unique_ptr<OrdinaryRoom>&& room);
    Node* currentNode;
    int numberOfRooms;
    void updateHunterDest(const Node* currentNode);
    SDL_Renderer* renderer;
    SDL_Texture* winScreenTexture;
    SDL_Texture* startScreenTexture;
    SDL_Texture* lossScreenTexture;
    bool justCreate;
    bool win;
    bool die;
    int alphaTexture;
    int alphaBackground;
    bool deleteStartScreen;
    std::shared_ptr<AudioManager> audioManager;
    SDL_Texture* dangerousMessageTexture;
    SDL_Texture* safeMessageTexture;
public:
    Tree();
    Tree(
        std::queue<std::unique_ptr<OrdinaryRoom>>&&  rooms, 
        SDL_Renderer* renderer, 
        std::shared_ptr<AudioManager> audioManager
    );

    void print(std::ostream& out) const;
    friend std::ostream& operator<<(std::ostream& out, const Tree& tree);
    int getNumberOfRooms() const;

    void update();
    void draw();
    void handleEvents() const;
    void updateDemonstrationScreen();
    void drawDemonstrationScreen();
    bool getWin() const;
    bool getDie() const;
    bool getJustCreate() const;
};
