/**
 * @file Tree.cpp
 * @brief Implements the game room tree and its gameplay logic.
 *
 * Implements the construction and management of the room tree, including
 * room node creation, room navigation, and hunter movement between rooms.
 * Handles updating and rendering the current room, vampire interactions,
 * and notifications about dangers in neighboring rooms.
 *
 * Also implements the display of introductory, victory, and defeat screens,
 * including fade transitions and corresponding sound effects.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */


#include "Tree.hpp"

#include <memory>


Tree::Tree()
    : root(nullptr),
      currentNode(nullptr),
      numberOfRooms(0),
      renderer(nullptr),
      winScreenTexture(nullptr),
      startScreenTexture(nullptr),
      lossScreenTexture(nullptr),
      justCreate(false),
      win(false),
      die(false),
      alphaTexture(255),
      alphaBackground(120),
      deleteStartScreen(false),
      dangerousMessageTexture(nullptr),
      safeMessageTexture(nullptr)
{}

Tree::~Tree() {
    SDL_DestroyTexture(winScreenTexture);
    SDL_DestroyTexture(startScreenTexture);
    SDL_DestroyTexture(lossScreenTexture);
    SDL_DestroyTexture(dangerousMessageTexture);
    SDL_DestroyTexture(safeMessageTexture);
}

Tree::Tree(
    std::queue<std::unique_ptr<OrdinaryRoom>>&& rooms, 
    SDL_Renderer* renderer, 
    std::shared_ptr<AudioManager> audioManager
) : root(nullptr),
    currentNode(nullptr),
    numberOfRooms(0),
    renderer(nullptr),
    justCreate(false),
    win(false),
    die(false),
    alphaTexture(255),
    alphaBackground(120),
    deleteStartScreen(false),
    audioManager(nullptr) 
{
    if (rooms.empty()) return;

    if (!renderer) {
        throw std::invalid_argument("The tree must have a renderer which isn't nullptr");
    }
    this->renderer = renderer;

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

    winScreenTexture = IMG_LoadTexture(this->renderer, "../img/events/win.png");
    startScreenTexture = IMG_LoadTexture(this->renderer, "../img/events/start.png");
    lossScreenTexture = IMG_LoadTexture(this->renderer, "../img/events/loss.png");
    justCreate = true;
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetTextureBlendMode(startScreenTexture, SDL_BLENDMODE_BLEND);
    SDL_SetTextureBlendMode(winScreenTexture, SDL_BLENDMODE_BLEND);
    SDL_SetTextureBlendMode(lossScreenTexture, SDL_BLENDMODE_BLEND);
    this->audioManager = audioManager;
    dangerousMessageTexture = IMG_LoadTexture(this->renderer, "../img/icons/dangerousMessage.png");
    safeMessageTexture = IMG_LoadTexture(this->renderer, "../img/icons/safeMessage.png");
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

    if (currentNode->currentRoom->type() == RoomType::MyscticalRoom) {
        MyscticalRoom* mysticalRoom = dynamic_cast<MyscticalRoom*>(currentNode->currentRoom.get());
        mysticalRoom->updateVampire();
    }

    updateDemonstrationScreen();
}

void Tree::draw() {
    currentNode->currentRoom->draw();
    if (currentNode->currentRoom->type() == RoomType::MyscticalRoom) {
        MyscticalRoom* mysticalRoom = dynamic_cast<MyscticalRoom*>(currentNode->currentRoom.get()) ;
        mysticalRoom->drawVampire();
    }

    SDL_FRect msgSrc = {0, 0, 370, 140};
    SDL_FRect msgDest = {654, 884, 370, 140};

    bool isDangerous = false;
    for (const auto &[direction, child] : currentNode->children) {
        if (
            child->currentRoom->type() == RoomType::MyscticalRoom ||
            child->currentRoom->type() == RoomType::PitRoom
        ) {
            isDangerous = true;
            break;
        }
    }
    if (isDangerous) {
        SDL_RenderTexture(this->renderer, dangerousMessageTexture, &msgSrc, &msgDest);
    } else {
        SDL_RenderTexture(this->renderer, safeMessageTexture, &msgSrc, &msgDest);
    }

    drawDemonstrationScreen();
}

void Tree::handleEvents() const {}

void Tree::updateDemonstrationScreen() {
    if (win || die) {
        if (alphaTexture != 255) alphaTexture++;

        if (alphaBackground != 120) alphaBackground++;
    }

    if (justCreate) {
        if (alphaTexture != 0) {
            alphaTexture--;
            if (alphaBackground != 0) alphaBackground--;
        } else {
            justCreate = false;
        }
    }
}

void Tree::drawDemonstrationScreen() {
    SDL_FRect dest = {0, 0, 1024, 1024};
    
    // win
    if (currentNode->currentRoom->type() == RoomType::WinRoom) {
        win = true;
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, alphaBackground);
        SDL_RenderFillRect(renderer, &dest);

        SDL_SetTextureAlphaMod(winScreenTexture, alphaTexture);
        SDL_RenderTexture(renderer, winScreenTexture, &dest, &dest);

        if (!audioManager->getIsPlayWin()) {
            audioManager->playWin();
        }
    }

    // die
    if (
        currentNode->currentRoom->getCompound().hunter->getHealth() == 0 ||
        currentNode->currentRoom->type() == RoomType::PitRoom
    ) {
        die = true;
        currentNode->currentRoom->getCompound().hunter->kill();
        
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, alphaBackground);
        SDL_RenderFillRect(renderer, &dest);

        SDL_SetTextureAlphaMod(lossScreenTexture, alphaTexture);
        SDL_RenderTexture(renderer, lossScreenTexture, &dest, &dest);

        if (!audioManager->getIsPlayHunterDie()) {
            audioManager->playHunterDie();
        }
    }

    // start
    if (justCreate) {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, alphaBackground);
        SDL_RenderFillRect(renderer, &dest);

        SDL_SetTextureAlphaMod(startScreenTexture, alphaTexture);
        SDL_RenderTexture(renderer, startScreenTexture, &dest, &dest);
    } else if (!deleteStartScreen) {
        SDL_DestroyTexture(startScreenTexture);
        startScreenTexture = nullptr;
        deleteStartScreen = true;
    }
}

bool Tree::getWin() const {
    return win;
}

bool Tree::getDie() const {
    return die;
}

bool Tree::getJustCreate() const {
    return justCreate;
}