#pragma once


#include <vector>
#include <memory>
#include <cstdint>
#include <iostream>
#include <queue>


#include "Rooms.hpp"

struct Node {
    Node* parent = nullptr;
    std::unique_ptr<OrdinaryRoom> currentRoom;
    int8_t numberOfDoors = 0;
    std::vector<std::unique_ptr<Node>> children;
};

class Tree {
private:
    std::unique_ptr<Node> root;
    static std::unique_ptr<Node> createNewNode(std::unique_ptr<OrdinaryRoom>&& room);
public:
    Tree();
    Tree(std::queue<std::unique_ptr<OrdinaryRoom>>&&  rooms);
    void print(std::ostream& out) const;
    friend std::ostream& operator<<(std::ostream& out, const Tree& tree);
};
