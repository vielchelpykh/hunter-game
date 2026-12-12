#pragma once

#include <cstdint>
#include <unordered_set>
#include <string>
#include <optional>
#include <memory>

#include "Creatures.hpp"
#include "utils.hpp"

enum class RoomType {
    OrdinaryRoom,
    MyscticalRoom,
    SafeRoom,
    PitRoom
};

struct Compound {
    std::shared_ptr<Hunter> hunter;
    std::optional<Vampire> vampire;
    std::optional<Gifts> gifts;
    bool isPit = false;
};

struct CopyCompound {
    Hunter hunter;
    std::optional<Vampire> vampire;
    std::optional<Gifts> gifts;
    bool isPit = false;
    CopyCompound(
        const Hunter& hunter,
        const std::optional<Vampire>& vampire,
        const std::optional<Gifts>& gifts,
        bool isPit
    ) : hunter(hunter), vampire(vampire), gifts(gifts), isPit(isPit) {}
};


class OrdinaryRoom {
public:
    OrdinaryRoom(std::shared_ptr<Hunter> hunter, int8_t numberOfDoors=-1);
    OrdinaryRoom(const OrdinaryRoom& ordinaryRoom);
    virtual ~OrdinaryRoom() = default;

    int8_t getNumberOfDoors() const;
    std::unordered_set<std::string> getActions() const;
    CopyCompound getCompound() const;
    virtual RoomType type() const;
protected:
    int8_t numberOfDoors;
    std::unordered_set<std::string> actions;
    Compound compound;
};


class MyscticalRoom : public OrdinaryRoom {
protected:
public:
    MyscticalRoom(std::shared_ptr<Hunter> hunter, Vampire vampire, int8_t numberOfDoors);
    MyscticalRoom(const MyscticalRoom& myscticalRoom);
    ~MyscticalRoom() override = default;

    RoomType type() const override;
};


class SafeRoom : public OrdinaryRoom {
protected:
public:
    SafeRoom(std::shared_ptr<Hunter> hunter, int8_t numberOfDoors, int8_t heals, int16_t cartridges);
    SafeRoom(const SafeRoom& safeRoom);
    ~SafeRoom() override = default;

    RoomType type() const override;
};


class PitRoom : public OrdinaryRoom {
protected:
public:
    PitRoom(std::shared_ptr<Hunter> hunter, int8_t numberOfDoors);
    PitRoom(const PitRoom& pitRoom);
    ~PitRoom() override = default;

    RoomType type() const override;
};

