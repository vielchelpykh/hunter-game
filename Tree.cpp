#include "Tree.hpp"
#include <queue>
#include <memory>


Tree::Tree() {
    root = nullptr;
}

Tree::Tree(std::queue<OrdinaryRoom> rooms) {
    if (rooms.empty()) {
        root = nullptr;
        return;
    }

    root = createNewNode(rooms.front());
    rooms.pop();

    std::queue<Node*> roomsQueue;
    roomsQueue.push(root.get());

    while (!roomsQueue.empty() && !rooms.empty()) {
        Node* room = roomsQueue.front();
        roomsQueue.pop();

        for (size_t i = 0; i < room->numberOfDoors && !rooms.empty(); ++i) {
            std::unique_ptr<Node> newNode = createNewNode(rooms.front());
            newNode->parent = room;
            room->children[i] = std::move(newNode);
            rooms.pop();
            roomsQueue.push(room->children[i].get());
        }
    }
}

std::unique_ptr<Node> Tree::createNewNode(OrdinaryRoom& room) {
    std::unique_ptr<Node> newNode = std::make_unique<Node>();

    newNode->currentRoom = std::make_unique<OrdinaryRoom>(room);
    newNode->numberOfDoors = room.getNumberOfDoors();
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
                roomsQueue.push(currentRoom->children[i].get());
            }
        }
    }
}

std::ostream& operator<<(std::ostream& out, const Tree& tree) {
    tree.print(out);
    return out;
}