cmake_minimum_required(VERSION 3.28)
project(cs106l_project2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)

add_executable(hello_sfml hello_sfml.cpp)
target_link_libraries(hello_sfml PRIVATE SFML::Graphics SFML::Window SFML::System)

add_executable(minigame starters/minigame/main.cpp)
target_link_libraries(minigame PRIVATE SFML::Graphics SFML::Window SFML::System)

add_executable(art starters/art/main.cpp)
target_link_libraries(art PRIVATE SFML::Graphics SFML::Window SFML::System)

add_executable(drawing starters/drawing/main.cpp)
target_link_libraries(drawing PRIVATE SFML::Graphics SFML::Window SFML::System)

add_executable(animation starters/animation/main.cpp)
target_link_libraries(animation PRIVATE SFML::Graphics SFML::Window SFML::System)

add_executable(soundboard starters/soundboard/main.cpp)
target_link_libraries(soundboard PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)