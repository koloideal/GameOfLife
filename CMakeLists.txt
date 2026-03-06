cmake_minimum_required(VERSION 3.28)
project(GameOfLife LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        2.6.x
    GIT_SHALLOW    ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

set(SFML_BUILD_AUDIO   OFF)
set(SFML_BUILD_NETWORK OFF)

FetchContent_MakeAvailable(SFML)

add_subdirectory(src/core)
add_subdirectory(src/simulation)
add_subdirectory(src/renderer)
add_subdirectory(src/ui)
add_subdirectory(src/io)
add_subdirectory(src/config)
add_subdirectory(src/app)

add_executable(GameOfLife src/main.cpp)
target_link_libraries(GameOfLife PRIVATE app_module)
