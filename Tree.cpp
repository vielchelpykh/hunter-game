#include "Tree.hpp"


#include <memory>


Tree::Tree() {
    root = nullptr;
}

Tree::Tree(std::queue<std::unique_ptr<OrdinaryRoom>>&& rooms) {
    if (rooms.empty()) {
        root = nullptr;
        return;
    }

    root = createNewNode(std::move(rooms.front()));
    rooms.pop();

    std::queue<Node*> roomsQueue;
    roomsQueue.push(root.get());

    while (!roomsQueue.empty() && !rooms.empty()) {
        Node* room = roomsQueue.front();
        roomsQueue.pop();

        for (size_t i = 0; i < room->numberOfDoors && !rooms.empty(); ++i) {
            std::unique_ptr<Node> newNode = createNewNode(std::move(rooms.front()));
            newNode->parent = room;
            room->children[i] = std::move(newNode);
            rooms.pop();
            roomsQueue.push(room->children[i].get());
        }
    }
}

std::unique_ptr<Node> Tree::createNewNode(std::unique_ptr<OrdinaryRoom>&& room) {
    std::unique_ptr<Node> newNode = std::make_unique<Node>();

    newNode->currentRoom = std::move(room);
    newNode->numberOfDoors = newNode->currentRoom->getNumberOfDoors();
    newNode->children.resize(newNode->numberOfDoors);

    return newNode;
}

void Tree::print(std::ostream& out) const {
    if (!root) return;

    std::queue<Node*> roomsQueue;
    roomsQueue.push(root.get());
    while(!roomsQueue.empty()) {
        Node* currentRoom = roomsQueue.front();
        roomsQueue.pop();
        if (currentRoom != nullptr) {
            out << *(currentRoom->currentRoom.get());
            for (size_t i = 0; i < currentRoom->numberOfDoors; ++i) {
                if (currentRoom->children[i]) {
                    roomsQueue.push(currentRoom->children[i].get());
                }
            }
        }
    }
}

std::ostream& operator<<(std::ostream& out, const Tree& tree) {
    tree.print(out);
    return out;
}