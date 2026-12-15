#include "Rooms.hpp"
#include <string>
#include <vector>
#include <stdexcept>


// *****************OrdinaryRoom*****************
// *****************OrdinaryRoom*****************

OrdinaryRoom::OrdinaryRoom(
    std::shared_ptr<Hunter> hunter, 
    SDL_Renderer* renderer, 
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
            switch(actions.size()) {
                case 1:
                    if (actions.count("directly") == 1) {
                        //d
                        url += "d.jpg";
                    } else if (actions.count("left") == 1) {
                        //l
                        url += "l.jpg";
                    } else {
                        //r
                        url += "r.jpg";
                    }
                    break;
                case 2:
                    if (actions.count("directly") == 1 && actions.count("left") == 1) {
                        //dl
                        url += "dl.jpg";
                    } else if (actions.count("directly") == 1 && actions.count("right") == 1) {
                        //dr
                        url += "dr.jpg";
                    } else {
                        //lr
                        url += "lr.jpg";
                    }
                    break;
                case 3:
                    //dlr
                    url += "dlr.jpg";
                    break;
            }
            break;
        case RoomType::MyscticalRoom:
            url += "mystical/";
            switch(actions.size()) {
                case 1:
                    if (actions.count("directly") == 1) {
                        //d
                        url += "d.jpg";
                    } else if (actions.count("left") == 1) {
                        //l
                        url += "l.jpg";
                    } else {
                        //r
                        url += "r.jpg";
                    }
                    break;
                case 2:
                    if (actions.count("directly") == 1 && actions.count("left") == 1) {
                        //dl
                        url += "dl.jpg";
                    } else if (actions.count("directly") == 1 && actions.count("right") == 1) {
                        //dr
                        url += "dr.jpg";
                    } else {
                        //lr
                        url += "lr.jpg";
                    }
                    break;
                case 3:
                    //dlr
                    url += "dlr.jpg";
                    break;
            }
            break;
        case RoomType::PitRoom:
            url += "pit/pit.jpg";
            break;
        case RoomType::WinRoom:
            url += "win/win.jpg";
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

// CopyCompound OrdinaryRoom::getCompound() const {
//     CopyCompound copyCompound(*(compound.hunter), compound.vampire, compound.gifts, compound.isPit);
//     return copyCompound;
// }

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
    int8_t numberOfDoors
) : OrdinaryRoom(hunter, renderer, numberOfDoors, RoomType::MyscticalRoom) {
    actions.insert("attack");
    compound.vampire = vampire;
}

MyscticalRoom::MyscticalRoom(const MyscticalRoom& myscticalRoom) : OrdinaryRoom(myscticalRoom) {}

RoomType MyscticalRoom::type() const {
    return RoomType::MyscticalRoom;
}


// *****************SafeRoom*****************
// *****************SafeRoom*****************

SafeRoom::SafeRoom(
    std::shared_ptr<Hunter> hunter, 
    int8_t heals, 
    int16_t cartridges, 
    SDL_Renderer* renderer, 
    int8_t numberOfDoors
) : OrdinaryRoom(hunter, renderer, numberOfDoors, RoomType::SafeRoom) {
    if (heals <= MIN_HEALTH || heals > MAX_HEALTH) {
        heals = MAX_HEALTH;
    }

    if (cartridges <= MIN_CARTRIDGES || cartridges > MAX_CARTRIDGES) {
        cartridges = MAX_CARTRIDGES;
    }

    compound.gifts = Gifts(heals, cartridges);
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
    int8_t numberOfDoors
) : OrdinaryRoom(hunter, renderer, numberOfDoors, RoomType::PitRoom){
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
    SDL_Renderer* renderer
) : OrdinaryRoom(hunter, renderer, 1, RoomType::WinRoom) {
    actions.clear();
    actions.insert("directly");
}

WinRoom::WinRoom(const WinRoom& winRoom) : OrdinaryRoom(winRoom) {}

RoomType WinRoom::type() const {
    return RoomType::WinRoom;
}