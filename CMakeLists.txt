cmake_minimum_required(VERSION 3.14)

project(
    SDL3_Game_Project
    DESCRIPTION "My OOP uni course project"
    LANGUAGES CXX
)

add_executable(
    main 
    main.cpp 
    Creatures.cpp 
    Rooms.cpp 
    Tree.cpp 
    roomsGenerator.cpp
    AudioManager.cpp
    State.cpp
)

set_target_properties(
    main PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
)

find_package(SDL3 REQUIRED CONFIG)
find_package(SDL3_image REQUIRED CONFIG)
find_package(SDL3_mixer REQUIRED CONFIG)

target_link_libraries(main PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    SDL3_mixer::SDL3_mixer
)