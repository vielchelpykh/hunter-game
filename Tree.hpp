#pragma once


#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

// #include <vector>
#include <map>
#include <memory>
#include <cstdint>
#include <iostream>
#include <queue>


#include "Rooms.hpp"

struct Node {
    Node* parent = nullptr;
    std::unique_ptr<OrdinaryRoom> currentRoom;
    int8_t numberOfDoors = 0;
    std::map<std::string, std::unique_ptr<Node>> children;    
    // std::vector<std::unique_ptr<Node>> children;
};

class Tree {
private:
    std::unique_ptr<Node> root;
    static std::unique_ptr<Node> createNewNode(std::unique_ptr<OrdinaryRoom>&& room);
    Node* currentNode;
    int numberOfRooms;
    void updateHunterDest(const Node* currentNode);
public:
    Tree();
    Tree(std::queue<std::unique_ptr<OrdinaryRoom>>&&  rooms);

    void print(std::ostream& out) const;
    friend std::ostream& operator<<(std::ostream& out, const Tree& tree);
    int getNumberOfRooms() const;

    void update();
    void draw() const;
    void handleEvents() const; // если выстрелили, то если есть вампир он погибает
};
