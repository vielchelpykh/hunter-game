/**
 * @file Rooms.cpp
 * @brief Implements the functionality of game rooms, including room
 *        initialization, texture loading, drawing, door configuration,
 *        and room-specific behavior.
 *
 * Implements the base OrdinaryRoom class and specialized room classes:
 * MyscticalRoom, SafeRoom, PitRoom, and WinRoom. Handles room creation,
 * random door selection, vampire interactions, and room type identification.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */


#include "Rooms.hpp"
#include <string>
#include <vector>
#include <stdexcept>


// *****************OrdinaryRoom*****************
// *****************OrdinaryRoom*****************

OrdinaryRoom::OrdinaryRoom(
    std::shared_ptr<Hunter> hunter, 
    SDL_Renderer* renderer,
    std::shared_ptr<AudioManager> audioManager,
    int8_t numberOfDoors, 
    RoomType type
) {
    if (!hunter) {
        throw std::invalid_argument("Hunter cannot be nullptr");
    }

    if (!renderer) {
        throw std::invalid_argument("Room must have a renderer");
    }
    this->renderer = renderer;
    this->audioManager = audioManager;

    if (numberOfDoors != 1 && numberOfDoors != 2 && numberOfDoors != 3) {
        this->numberOfDoors = generateRandomIntFromInterval(1, 3);
    } else {
        this->numberOfDoors = numberOfDoors;
    }

    std::vector<std::string> direction = {"directly", "left", "right"};

    size_t index = 0;

    while(index < this->numberOfDoors) {
        int8_t randomIndex = generateRandomIntFromInterval(0, 2);
        if (actions.count(direction[randomIndex]) == 0) {
            actions.insert(direction[randomIndex]);
            index++;
        }
    }

    compound.hunter = hunter;

    std::string url = "../img/rooms/";

    switch(type) {
        case RoomType::OrdinaryRoom:
            url += "ordinary/";
            url += this->findDoorsForActions(actions);
            break;
        case RoomType::MyscticalRoom:
            url += "mystical/";
            url += this->findDoorsForActions(actions);
            break;
        case RoomType::PitRoom:
            url += "pit/pit.jpg";
            break;
        case RoomType::WinRoom:
            url += "win/win.jpg";
            break;
        default:
            url += "";
            break;
    }

    SDL_Texture* roomTexture = IMG_LoadTexture(renderer, url.c_str());
    if (!roomTexture) {
        SDL_Log("Texture loading error: %s", SDL_GetError());
    } else {
        std::cout << "Loading room texture: " << url << '\n';
        texture = std::shared_ptr<SDL_Texture>(roomTexture, SDL_DestroyTexture);
    }

    srcAndDest = {0, 0, 1024, 1024};
}

std::string OrdinaryRoom::findDoorsForActions(const std::unordered_set<std::string> &actions) const {
    switch(actions.size()) {
        case 1:
            if (actions.count("directly") == 1) {
                return "d.jpg";
            } else if (actions.count("left") == 1) {
                return "l.jpg";
            } else {
                return "r.jpg";
            }
        case 2:
            if (actions.count("directly") == 1 && actions.count("left") == 1) {
                return "dl.jpg";
            } else if (actions.count("directly") == 1 && actions.count("right") == 1) {
                return "dr.jpg";
            } else {
                return "lr.jpg";
            }
        case 3:
            return "dlr.jpg";
        default:
            return "";
    }
}

void OrdinaryRoom::draw() const {
    if (!texture) {
        SDL_Log("Texture is nullptr!");
        return;
    }

    if (!SDL_RenderTexture(renderer, texture.get(), &srcAndDest, &srcAndDest)) {
        SDL_Log("RenderTexture error: %s", SDL_GetError());
    }
}

OrdinaryRoom::OrdinaryRoom(const OrdinaryRoom& ordinaryRoom) {
    this->actions = ordinaryRoom.actions;
    this->numberOfDoors = ordinaryRoom.numberOfDoors;
    this->compound = ordinaryRoom.compound;
    this->renderer = ordinaryRoom.renderer;
    this->texture = ordinaryRoom.texture;
    this->srcAndDest = ordinaryRoom.srcAndDest;
}

int8_t OrdinaryRoom::getNumberOfDoors() const {
    return numberOfDoors;
}

std::unordered_set<std::string> OrdinaryRoom::getActions() const {
    return actions;
}

Compound OrdinaryRoom::getCompound() const {
    return compound;
}

RoomType OrdinaryRoom::type() const {
    return RoomType::OrdinaryRoom;
}

std::ostream& operator<<(std::ostream& out, const OrdinaryRoom& room) {
    out << "Number of doors: " << static_cast<int>(room.getNumberOfDoors()) << std::endl;
    switch(room.type()) {
        case RoomType::OrdinaryRoom: 
            out << "Type: OrdinaryRoom" << std::endl;
            break;
        case RoomType::MyscticalRoom: 
            out << "Type: MyscticalRoom" << std::endl;
            break;
        case RoomType::PitRoom: 
            out << "Type: PitRoom" << std::endl;
            break;
        case RoomType::SafeRoom: 
            out << "Type: SafeRoom" << std::endl;
            break;
        case RoomType::WinRoom: 
            out << "Type: WinRoom" << std::endl;
            break;
        default:
            out << "Type: Unknown" << std::endl;
            break;
    }

    return out;
}


// *****************MyscticalRoom*****************
// *****************MyscticalRoom*****************

MyscticalRoom::MyscticalRoom(
    std::shared_ptr<Hunter> hunter, 
    Vampire vampire, 
    SDL_Renderer* renderer, 
    std::shared_ptr<AudioManager> audioManager,
    int8_t numberOfDoors
) : OrdinaryRoom(hunter, renderer, audioManager, numberOfDoors, RoomType::MyscticalRoom) {
    compound.vampire = std::make_shared<Vampire>(vampire);
}

MyscticalRoom::MyscticalRoom(const MyscticalRoom& myscticalRoom) : OrdinaryRoom(myscticalRoom) {}

RoomType MyscticalRoom::type() const {
    return RoomType::MyscticalRoom;
}

void MyscticalRoom::updateVampire() const {
    auto vampire = compound.vampire;
    auto hunter = compound.hunter;
    if (hunter->getStepsOfShootAnimation() > 4 && vampire->getHealth() > 0) {
        hunter->attack(*vampire);
    }
    if (vampire->getStepsOfAttackAnimation() > 5 && !vampire->getIsAttack()) {
        vampire->attack(*hunter);
    }
    vampire->update();
}

void MyscticalRoom::drawVampire() const {
    compound.vampire->draw();
}


// *****************SafeRoom*****************
// *****************SafeRoom*****************

SafeRoom::SafeRoom(
    std::shared_ptr<Hunter> hunter, 
    int8_t heals, 
    int16_t cartridges, 
    SDL_Renderer* renderer, 
    std::shared_ptr<AudioManager> audioManager,
    int8_t numberOfDoors
) : OrdinaryRoom(hunter, renderer, audioManager, numberOfDoors, RoomType::SafeRoom) {
    if (heals <= MIN_HEALTH || heals > MAX_HEALTH) {
        heals = MAX_HEALTH;
    }

    if (cartridges <= MIN_CARTRIDGES || cartridges > MAX_CARTRIDGES) {
        cartridges = MAX_CARTRIDGES;
    }

    // compound.gifts = Gifts(heals, cartridges);
}
SafeRoom::SafeRoom(const SafeRoom& safeRoom) : OrdinaryRoom(safeRoom) {}

RoomType SafeRoom::type() const {
    return RoomType::SafeRoom;
}


// *****************PitRoom*****************
// *****************PitRoom*****************

PitRoom::PitRoom(
    std::shared_ptr<Hunter> hunter, 
    SDL_Renderer* renderer,
    std::shared_ptr<AudioManager> audioManager,
    int8_t numberOfDoors
) : OrdinaryRoom(hunter, renderer, audioManager, numberOfDoors, RoomType::PitRoom){
    compound.isPit = true;
}

PitRoom::PitRoom(const PitRoom& pitRoom) : OrdinaryRoom(pitRoom) {}

RoomType PitRoom::type() const {
    return RoomType::PitRoom;
}


// *****************WinRoom*****************
// *****************WinRoom*****************

WinRoom::WinRoom(
    std::shared_ptr<Hunter> hunter, 
    SDL_Renderer* renderer,
    std::shared_ptr<AudioManager> audioManager
) : OrdinaryRoom(hunter, renderer, audioManager, 1, RoomType::WinRoom) {
    actions.clear();
    actions.insert("directly");
}

WinRoom::WinRoom(const WinRoom& winRoom) : OrdinaryRoom(winRoom) {}

RoomType WinRoom::type() const {
    return RoomType::WinRoom;
}