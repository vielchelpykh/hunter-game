/**
 * @file Tree.hpp
 * @brief Contains the Node structure and Tree class for managing
 *        the game room structure and gameplay.
 *
 * Defines a tree of interconnected rooms and provides functionality
 * for room navigation, hunter movement, vampire updates, rendering,
 * and displaying game screens for the start, victory, and defeat states.
 *
 * @author Victoria Chelpykh
 * @date 2026-12-17
 */


#pragma once


#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

#include <map>
#include <memory>
#include <cstdint>
#include <iostream>
#include <queue>

#include "Rooms.hpp"
#include "AudioManager.hpp"


/**
 * @struct Node
 * @brief Represents a node in the game room tree.
 *
 * Stores a room and links to its parent and child nodes.
 * Each child is associated with a door direction, allowing
 * the tree to represent connections between game rooms.
 */
struct Node {
    /**
     * @brief Pointer to the parent node.
     *
     * Used to navigate back to the previous room.
     * nullptr indicates that the node is the root.
     */
    Node* parent = nullptr;

    /**
     * @brief Unique pointer to the room stored in this node.
     */
    std::unique_ptr<OrdinaryRoom> currentRoom;

    /**
     * @brief Number of doors available in the room.
     */
    int8_t numberOfDoors;

    /**
     * @brief Map of child nodes associated with door directions.
     *
     * Each key represents a door direction, and its value
     * is a unique pointer to the connected child node.
     */
    std::map<std::string, std::unique_ptr<Node>> children;    
};


/**
 * @class Tree
 * @brief Manages the tree structure of game rooms and gameplay.
 *
 * Stores interconnected rooms as a tree of nodes and manages
 * navigation between them. Controls the hunter's position when
 * entering another room, updates vampires, and renders the
 * current room and game interface.
 *
 * Also manages the introductory screen, victory and defeat screens,
 * their transparency effects, and corresponding audio playback.
 */
class Tree {
private:
    /**
     * @brief Updates the hunter's destination after entering a room.
     *
     * Sets the hunter's destination rectangle to the center
     * of the specified room.
     *
     * @param currentNode Pointer to the node representing
     *        the room the hunter has entered.
     */
    void updateHunterDest(const Node* currentNode);

    /**
     * @brief Creates a new tree node containing the specified room.
     *
     * Transfers ownership of the room into a newly created node
     * and initializes the node's number of doors.
     *
     * @param room Rvalue reference to the unique pointer
     *        owning the room to be stored in the new node.
     * @return Unique pointer to the newly created node.
     */
    static std::unique_ptr<Node> createNewNode(std::unique_ptr<OrdinaryRoom>&& room);

    std::unique_ptr<Node> root;
    Node* currentNode;
    int numberOfRooms;
    SDL_Renderer* renderer;
    SDL_Texture* winScreenTexture = nullptr;
    SDL_Texture* startScreenTexture = nullptr;
    SDL_Texture* lossScreenTexture = nullptr;
    bool justCreate;
    bool win;
    bool die;
    int alphaTexture;
    int alphaBackground;
    bool deleteStartScreen;
    std::shared_ptr<AudioManager> audioManager;
    SDL_Texture* dangerousMessageTexture = nullptr;
    SDL_Texture* safeMessageTexture = nullptr;
public:
    /**
     * @brief Default constructor.
     *
     * Creates an empty tree by initializing the root pointer to nullptr.
     */
    Tree();

    /**
     * @brief Constructs a tree from a queue of game rooms.
     *
     * Builds a tree of interconnected rooms using the supplied queue.
     * The first room becomes the root, and the remaining rooms are
     * connected according to their available door directions.
     *
     * Uses breadth-first traversal to distribute rooms among
     * the nodes. Initializes the renderer, game screen textures,
     * transparency settings, game state flags, and audio manager.
     *
     * If the queue is empty, the root is set to nullptr.
     * Throws an exception if the renderer is nullptr.
     *
     * @param rooms Rvalue reference to a queue of uniquely owned
     *        pointers to game rooms.
     * @param renderer Pointer to the SDL renderer used for drawing.
     * @param audioManager Shared pointer to the audio manager.
     */
    Tree(
        std::queue<std::unique_ptr<OrdinaryRoom>>&&  rooms, 
        SDL_Renderer* renderer, 
        std::shared_ptr<AudioManager> audioManager
    );

    /**
     * @brief Destroys the Tree object and releases all SDL textures owned by it.
     *
     * Frees the textures used for the win, start, and loss screens,
     * as well as the dangerous and safe room notification messages.
     */
    ~Tree();

    /**
     * @brief Prints information about all rooms in the tree.
     *
     * Traverses the tree in breadth-first order and writes
     * the information about each room to the specified output stream.
     *
     * @param out Output stream used to display room information.
     */
    void print(std::ostream& out) const;

    /**
     * @brief Outputs information about the tree to a stream.
     *
     * Uses the print() method to output information about
     * all rooms in the tree.
     *
     * @param out Output stream to write the tree information to.
     * @param tree Tree whose room information is being displayed.
     * @return Reference to the output stream.
     */
    friend std::ostream& operator<<(std::ostream& out, const Tree& tree);

    /**
     * @brief Returns the total number of rooms in the tree.
     *
     * @return Number of rooms stored in the tree.
     */
    int getNumberOfRooms() const;

    /**
     * @brief Updates the current game state.
     *
     * Checks the hunter's position and determines whether the hunter
     * has entered another room through one of its doors.
     * Updates the current node and moves the hunter to the center
     * of the newly entered room.
     *
     * If the current room contains a vampire, updates its behavior.
     * Also updates the transparency of the demonstration screens.
     */
    void update();

    /**
     * @brief Draws the current room and its contents.
     *
     * Renders the current room and, if it is a mystical room,
     * draws the vampire. Checks the child rooms for vampires
     * or pits and displays the corresponding danger or safe message.
     * Also draws the current demonstration screen.
     */
    void draw();

    /**
     * @brief Handles game events.
     *
     * Currently, this method does not perform any event processing.
     */
    void handleEvents() const;

    /**
     * @brief Updates the transparency of demonstration screens.
     *
     * Controls the fade-in and fade-out effects of the start,
     * victory, and defeat screens by changing the transparency
     * values of the textures and background.
     */
    void updateDemonstrationScreen();

    /**
     * @brief Draws the start, victory, or defeat screen.
     *
     * Displays the appropriate screen depending on the current
     * game state.
     *
     * When the hunter reaches the winning room, displays the
     * victory screen and starts the victory sound.
     *
     * When the hunter's health reaches zero or the hunter enters
     * a pit room, displays the defeat screen, sets the hunter's
     * health to zero, and starts the death sound.
     *
     * Also displays the introductory screen when the game starts
     * and destroys its texture after the screen disappears.
     */
    void drawDemonstrationScreen();

    /**
     * @brief Returns the victory state of the game.
     *
     * @return true if the hunter has reached the winning room,
     *         false otherwise.
     */
    bool getWin() const;

    /**
     * @brief Returns the defeat state of the game.
     *
     * @return true if the hunter has died or entered a pit room,
     *         false otherwise.
     */
    bool getDie() const;

    /**
     * @brief Returns the introductory screen state.
     *
     * @return true while the introductory screen is being displayed,
     *         false after it disappears.
     */
    bool getJustCreate() const;
};
