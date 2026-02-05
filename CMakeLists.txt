cmake_minimum_required(VERSION 3.15)
project(ThreePointIsometric)

find_package(raylib 3.0 REQUIRED) # Requires at least version 3.0

set(CMAKE_C_STANDARD 11) # Requires C11 standard

file(GLOB_RECURSE GAME_SRCS src/objects/*.cpp)

add_executable(${PROJECT_NAME} src/main.cpp ${GAME_SRCS})

target_include_directories(${PROJECT_NAME} PUBLIC include)

target_link_libraries(${PROJECT_NAME} raylib)
