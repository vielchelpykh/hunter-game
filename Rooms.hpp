#pragma once

#include <cstdint>
#include <unordered_set>
#include <string>
#include <optional>
#include <memory>
#include <iostream>

#include "Creatures.hpp"
#include "utils.hpp"

enum class RoomType {
    OrdinaryRoom,
    MyscticalRoom,
    SafeRoom,
    PitRoom,
    WinRoom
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
    OrdinaryRoom(std::shared_ptr<Hunter> hunter, SDL_Renderer* renderer, int8_t numberOfDoors=-1, RoomType type=RoomType::OrdinaryRoom);
    OrdinaryRoom(const OrdinaryRoom& ordinaryRoom);
    virtual ~OrdinaryRoom() = default;

    int8_t getNumberOfDoors() const;
    std::unordered_set<std::string> getActions() const;
    // CopyCompound getCompound() const;
    Compound getCompound() const;
    virtual RoomType type() const;

    void draw() const;

    friend std::ostream& operator<<(std::ostream& out, const OrdinaryRoom& room);
protected:
    int8_t numberOfDoors;
    std::unordered_set<std::string> actions;
    Compound compound;

    SDL_Renderer* renderer;
    std::shared_ptr<SDL_Texture> texture;
    SDL_FRect srcAndDest{};
private:
    std::string findDoorsForActions(const std::unordered_set<std::string> &actions) const;
};


class MyscticalRoom : public OrdinaryRoom {
public:
    MyscticalRoom(std::shared_ptr<Hunter> hunter, Vampire vampire, SDL_Renderer* renderer, int8_t numberOfDoors=-1);
    MyscticalRoom(const MyscticalRoom& myscticalRoom);
    ~MyscticalRoom() override = default;

    RoomType type() const override;
};


class SafeRoom : public OrdinaryRoom {
public:
    SafeRoom(std::shared_ptr<Hunter> hunter, int8_t heals, int16_t cartridges, SDL_Renderer* renderer, int8_t numberOfDoors=-1);
    SafeRoom(const SafeRoom& safeRoom);
    ~SafeRoom() override = default;

    RoomType type() const override;
};


class PitRoom : public OrdinaryRoom {
public:
    PitRoom(std::shared_ptr<Hunter> hunter, SDL_Renderer* renderer, int8_t numberOfDoors=-1);
    PitRoom(const PitRoom& pitRoom);
    ~PitRoom() override = default;

    RoomType type() const override;
};

class WinRoom : public OrdinaryRoom {
public:
    WinRoom(std::shared_ptr<Hunter> hunter, SDL_Renderer* renderer);
    WinRoom(const WinRoom& winRoom);
    ~WinRoom() override = default;

    RoomType type() const override;
};
