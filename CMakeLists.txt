cmake_minimum_required(VERSION 3.25)

project(bliss)

include_directories(headers)

add_executable(bliss
    src/main.cpp
    src/sdl_context.cpp
    src/game.cpp
    src/resource_manager.cpp
    src/entity_manager.cpp
    src/level_manager.cpp)

target_link_libraries(bliss PRIVATE SDL3 SDL3_image)
