cmake_minimum_required(VERSION 3.14)

project(
    SDL3_Game_Project
    DESCRIPTION "My OOP uni course project"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 REQUIRED CONFIG)
find_package(SDL3_image REQUIRED CONFIG)
find_package(SDL3_mixer REQUIRED CONFIG)

add_executable(
    Game
    main.cpp
    Creatures.cpp
    Rooms.cpp
    Tree.cpp
    roomsGenerator.cpp
    AudioManager.cpp
    State.cpp
)

target_link_libraries(Game PRIVATE
    SDL3::SDL3
    SDL3_image::SDL3_image
    SDL3_mixer::SDL3_mixer
)

target_include_directories(Game PRIVATE
    ${CMAKE_SOURCE_DIR}
)


option(BUILD_TESTS "Build project tests" OFF)

if(BUILD_TESTS)
    add_executable(
        CreaturesTests
        tests/CreaturesTests.cpp
        Creatures.cpp
        AudioManager.cpp
    )

    target_link_libraries(CreaturesTests PRIVATE
        SDL3::SDL3
        SDL3_image::SDL3_image
        SDL3_mixer::SDL3_mixer
    )

    target_include_directories(CreaturesTests PRIVATE
        ${CMAKE_SOURCE_DIR}
    )


    add_executable(
        RoomsTests
        tests/RoomsTests.cpp
        Rooms.cpp
        Creatures.cpp
        AudioManager.cpp
    )

    target_link_libraries(RoomsTests PRIVATE
        SDL3::SDL3
        SDL3_image::SDL3_image
        SDL3_mixer::SDL3_mixer
    )

    target_include_directories(RoomsTests PRIVATE
        ${CMAKE_SOURCE_DIR}
    )


    add_executable(
        TreeTests
        tests/TreeTests.cpp
        Tree.cpp
        Rooms.cpp
        Creatures.cpp
        AudioManager.cpp
    )

    target_link_libraries(TreeTests PRIVATE
        SDL3::SDL3
        SDL3_image::SDL3_image
        SDL3_mixer::SDL3_mixer
    )

    target_include_directories(TreeTests PRIVATE
        ${CMAKE_SOURCE_DIR}
    )


    add_executable(
        RoomsGeneratorTests
        tests/RoomsGeneratorTests.cpp
        roomsGenerator.cpp
        Rooms.cpp
        Creatures.cpp
        AudioManager.cpp
    )

    target_link_libraries(RoomsGeneratorTests PRIVATE
        SDL3::SDL3
        SDL3_image::SDL3_image
        SDL3_mixer::SDL3_mixer
    )

    target_include_directories(RoomsGeneratorTests PRIVATE
        ${CMAKE_SOURCE_DIR}
    )


    add_executable(
        UtilsTests
        tests/UtilsTests.cpp
    )

    target_include_directories(UtilsTests PRIVATE
        ${CMAKE_SOURCE_DIR}
    )
endif()
