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

    numberOfRooms = rooms.size();

    root = createNewNode(std::move(rooms.front()));
    rooms.pop();

    std::queue<Node*> roomsQueue;
    roomsQueue.push(root.get());

    while (!roomsQueue.empty() && !rooms.empty()) {
        Node* room = roomsQueue.front();
        roomsQueue.pop();

        auto actions = room->currentRoom->getActions();
        for (size_t i = 0; i < room->numberOfDoors && !rooms.empty(); ++i) {
            std::unique_ptr<Node> newNode = createNewNode(std::move(rooms.front()));
            newNode->parent = room;
            for (auto const &action : actions) {
                if (!(room->children.find(action) != room->children.end())) {
                    room->children[action] = std::move(newNode);
                    rooms.pop();
                    roomsQueue.push(room->children[action].get());
                    break;
                }
            }
        }
    }

    currentNode = root.get();
}

int Tree::getNumberOfRooms() const {
    return numberOfRooms;
}

std::unique_ptr<Node> Tree::createNewNode(std::unique_ptr<OrdinaryRoom>&& room) {
    std::unique_ptr<Node> newNode = std::make_unique<Node>();

    newNode->currentRoom = std::move(room);
    newNode->numberOfDoors = newNode->currentRoom->getNumberOfDoors();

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
            for (auto const& [key, value] : currentRoom->children) {
                roomsQueue.push(currentRoom->children[key].get());
            }
        }
    }
}

std::ostream& operator<<(std::ostream& out, const Tree& tree) {
    tree.print(out);
    return out;
}

void Tree::updateHunterDest(const Node* currentNode) {
    auto hunter = (currentNode->currentRoom)->getCompound().hunter;
    SDL_FRect centerDest = {408, 377, 208, 300};
    hunter->setDest(centerDest);
}

void Tree::update() {
    auto hunter = (currentNode->currentRoom)->getCompound().hunter;
    SDL_FRect dest = hunter->getDest();

    if (dest.y >= 370 && dest.y <= 654) {
        if (dest.x <= 150) {
            // left door
            if (currentNode->children.find("left") != currentNode->children.end()) {
                currentNode = currentNode->children["left"].get();
                updateHunterDest(currentNode);
            }
        } else if (dest.x >= 745) {
            // right door
            if (currentNode->children.find("right") != currentNode->children.end()) {
                currentNode = currentNode->children["right"].get();
                updateHunterDest(currentNode);
            }
        }
    }
    
    if (dest.x >= 370 && dest.x <= 654) {
        if (dest.y <= 5) {
            // top door
            if (currentNode->children.find("directly") != currentNode->children.end()) {
                currentNode = currentNode->children["directly"].get();
                updateHunterDest(currentNode);
            }
        } else if (dest.y >= 525) {
            // bottom door
            if (currentNode->parent) {
                currentNode = currentNode->parent;
                updateHunterDest(currentNode);
            }
        }
    }
}

void Tree::draw() const {
    currentNode->currentRoom->draw();
}

void Tree::handleEvents() const {}