
#include "Tree.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <memory>
#include <queue>

void testDefaultConstructor() {
    Tree tree;

    assert(tree.getNumberOfRooms() == 0);
    assert(!tree.getWin());
    assert(!tree.getDie());
    assert(!tree.getJustCreate());

    std::cout << "Tree default constructor tests passed\n";
}

void testEmptyQueueConstructor(SDL_Renderer* renderer) {
    std::queue<std::unique_ptr<OrdinaryRoom>> rooms;

    Tree tree(std::move(rooms), renderer, nullptr);

    assert(tree.getNumberOfRooms() == 0);
    assert(!tree.getWin());
    assert(!tree.getDie());
    assert(!tree.getJustCreate());

    std::cout << "Tree empty queue tests passed\n";
}

void testTreeConstructor(
    SDL_Renderer* renderer,
    const std::shared_ptr<Hunter>& hunter
) {
    std::queue<std::unique_ptr<OrdinaryRoom>> rooms;

    for (int i = 0; i < 3; ++i) {
        rooms.push(std::make_unique<OrdinaryRoom>(
            hunter, renderer, nullptr, 1
        ));
    }

    Tree tree(std::move(rooms), renderer, nullptr);

    assert(tree.getNumberOfRooms() == 3);
    assert(tree.getJustCreate());
    assert(!tree.getWin());
    assert(!tree.getDie());

    std::cout << "Tree constructor tests passed\n";
}

void testTreePrint(
    SDL_Renderer* renderer,
    const std::shared_ptr<Hunter>& hunter
) {
    std::queue<std::unique_ptr<OrdinaryRoom>> rooms;

    rooms.push(std::make_unique<OrdinaryRoom>(
        hunter, renderer, nullptr, 1
    ));

    rooms.push(std::make_unique<OrdinaryRoom>(
        hunter, renderer, nullptr, 1
    ));

    Tree tree(std::move(rooms), renderer, nullptr);

    std::ostringstream output;

    tree.print(output);

    assert(!output.str().empty());

    std::cout << "Tree print tests passed\n";
}

void testTreeOperator(
    SDL_Renderer* renderer,
    const std::shared_ptr<Hunter>& hunter
) {
    std::queue<std::unique_ptr<OrdinaryRoom>> rooms;

    rooms.push(std::make_unique<OrdinaryRoom>(
        hunter, renderer, nullptr, 1
    ));

    Tree tree(std::move(rooms), renderer, nullptr);

    std::ostringstream output;

    output << tree;

    assert(!output.str().empty());

    std::cout << "Tree operator tests passed\n";
}

void testRoomNavigation(
    SDL_Renderer* renderer,
    const std::shared_ptr<Hunter>& hunter
) {
    std::queue<std::unique_ptr<OrdinaryRoom>> rooms;

    auto rootRoom = std::make_unique<OrdinaryRoom>(
        hunter, renderer, nullptr, 1
    );

    auto actions = rootRoom->getActions();
    assert(actions.size() == 1);

    std::string direction = *actions.begin();

    rooms.push(std::move(rootRoom));

    rooms.push(std::make_unique<OrdinaryRoom>(
        hunter, renderer, nullptr, 1
    ));

    Tree tree(std::move(rooms), renderer, nullptr);

    SDL_FRect destination;

    if (direction == "directly") {
        destination = {408, 0, 208, 300};
    } else if (direction == "left") {
        destination = {0, 377, 208, 300};
    } else {
        destination = {745, 377, 208, 300};
    }

    hunter->setDest(destination);

    tree.update();

    SDL_FRect center = hunter->getDest();

    assert(center.x == 408);
    assert(center.y == 377);

    std::cout << "Tree child navigation tests passed\n";

    hunter->setDest({408, 525, 208, 300});

    tree.update();

    center = hunter->getDest();

    assert(center.x == 408);
    assert(center.y == 377);

    std::cout << "Tree parent navigation tests passed\n";
}

void testMissingDoor(
    SDL_Renderer* renderer,
    const std::shared_ptr<Hunter>& hunter
) {
    std::queue<std::unique_ptr<OrdinaryRoom>> rooms;

    auto rootRoom = std::make_unique<OrdinaryRoom>(
        hunter, renderer, nullptr, 1
    );

    auto actions = rootRoom->getActions();

    std::string missingDirection;

    if (!actions.count("directly")) {
        missingDirection = "directly";
    } else if (!actions.count("left")) {
        missingDirection = "left";
    } else {
        missingDirection = "right";
    }

    rooms.push(std::move(rootRoom));

    rooms.push(std::make_unique<OrdinaryRoom>(
        hunter, renderer, nullptr, 1
    ));

    Tree tree(std::move(rooms), renderer, nullptr);

    SDL_FRect destination;

    if (missingDirection == "directly") {
        destination = {408, 0, 208, 300};
    } else if (missingDirection == "left") {
        destination = {0, 377, 208, 300};
    } else {
        destination = {745, 377, 208, 300};
    }

    hunter->setDest(destination);

    tree.update();

    SDL_FRect result = hunter->getDest();

    assert(result.x == destination.x);
    assert(result.y == destination.y);

    std::cout << "Tree missing door tests passed\n";
}

int main() {
    std::cout << "\n----->>> Tree tests passed!\n\n\n";

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL initialization error: "
                  << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Surface* surface = SDL_CreateSurface(
        1, 1, SDL_PIXELFORMAT_RGBA32
    );

    assert(surface != nullptr);

    SDL_Renderer* renderer = SDL_CreateSoftwareRenderer(surface);

    assert(renderer != nullptr);

    auto hunter = std::make_shared<Hunter>(renderer, nullptr);

    testDefaultConstructor();
    testEmptyQueueConstructor(renderer);
    testTreeConstructor(renderer, hunter);
    testTreePrint(renderer, hunter);
    testTreeOperator(renderer, hunter);
    testRoomNavigation(renderer, hunter);
    testMissingDoor(renderer, hunter);

    hunter.reset();

    SDL_DestroyRenderer(renderer);
    SDL_DestroySurface(surface);
    SDL_Quit();

    std::cout << "\nAll Tree tests passed!\n\n\n";

    return 0;
}
