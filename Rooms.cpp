#include "Rooms.hpp"
#include <string>
#include <vector>
#include <stdexcept>

// *****************OrdinaryRoom*****************
// *****************OrdinaryRoom*****************

OrdinaryRoom::OrdinaryRoom(std::shared_ptr<Hunter> hunter, int8_t numberOfDoors) {
    if (!hunter) {
        throw std::invalid_argument("Hunter cannot be nullptr");
    }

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
}

OrdinaryRoom::OrdinaryRoom(const OrdinaryRoom& ordinaryRoom) {
    this->actions = ordinaryRoom.actions;
    this->numberOfDoors = ordinaryRoom.numberOfDoors;
    this->compound = ordinaryRoom.compound;
}

int8_t OrdinaryRoom::getNumberOfDoors() const {
    return numberOfDoors;
}

std::unordered_set<std::string> OrdinaryRoom::getActions() const {
    return actions;
}

CopyCompound OrdinaryRoom::getCompound() const {
    CopyCompound copyCompound(*(compound.hunter), compound.vampire, compound.gifts, compound.isPit);
    return copyCompound;
}

RoomType OrdinaryRoom::type() const {
    return RoomType::OrdinaryRoom;
}

std::ostream& operator<<(std::ostream& out, const OrdinaryRoom& room) {
    out << "Number of doors: " << room.numberOfDoors << std::endl;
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


MyscticalRoom::MyscticalRoom(std::shared_ptr<Hunter> hunter, Vampire vampire, int8_t numberOfDoors) : OrdinaryRoom(hunter, numberOfDoors) {
    actions.insert("attack");
    compound.vampire = vampire;
}

MyscticalRoom::MyscticalRoom(const MyscticalRoom& myscticalRoom) : OrdinaryRoom(myscticalRoom) {}

RoomType MyscticalRoom::type() const {
    return RoomType::MyscticalRoom;
}

// *****************SafeRoom*****************
// *****************SafeRoom*****************

SafeRoom::SafeRoom(std::shared_ptr<Hunter> hunter, int8_t heals, int16_t cartridges, int8_t numberOfDoors) : OrdinaryRoom(hunter, numberOfDoors) {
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

PitRoom::PitRoom(std::shared_ptr<Hunter> hunter, int8_t numberOfDoors) : OrdinaryRoom(hunter, numberOfDoors){
    compound.isPit = true;
}

PitRoom::PitRoom(const PitRoom& pitRoom) : OrdinaryRoom(pitRoom) {}

RoomType PitRoom::type() const {
    return RoomType::PitRoom;
}

// *****************WinRoom*****************
// *****************WinRoom*****************

WinRoom::WinRoom(std::shared_ptr<Hunter> hunter) : OrdinaryRoom(hunter, 1) {
    actions.clear();
    actions.insert("directly");
}

WinRoom::WinRoom(const WinRoom& winRoom) : OrdinaryRoom(winRoom) {}

RoomType WinRoom::type() const {
    return RoomType::WinRoom;
}