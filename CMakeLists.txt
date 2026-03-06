cmake_minimum_required(VERSION 3.28)
project(GameOfLife LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

find_package(SFML 3.0 COMPONENTS Graphics Window System QUIET)

if(NOT SFML_FOUND)
    message(STATUS "SFML not found locally, fetching from GitHub...")
    include(FetchContent)
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG        3.0.0
        GIT_SHALLOW    TRUE
    )
    set(SFML_BUILD_AUDIO   OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(SFML)
else()
    message(STATUS "SFML found: ${SFML_DIR}")
endif()

set(SOURCES
    src/main.cpp
    src/app/Application.cpp
    src/core/Grid.cpp
    src/simulation/SimulationEngine.cpp
    src/renderer/GridRenderer.cpp
    src/renderer/HUDRenderer.cpp
    src/ui/Button.cpp
    src/ui/ToggleButton.cpp
    src/ui/Slider.cpp
    src/ui/Label.cpp
    src/ui/ControlPanel.cpp
    src/ui/InfoOverlay.cpp
    src/io/PatternSerializer.cpp
)

add_executable(GameOfLife ${SOURCES})

if(MSVC)
    target_compile_options(GameOfLife PRIVATE /utf-8)
endif()

message(STATUS "Ensure assets/fonts/Roboto-Regular.ttf contains Cyrillic glyphs")

target_include_directories(GameOfLife PRIVATE src)

target_link_libraries(GameOfLife PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Main
)

if(WIN32)
    target_link_libraries(GameOfLife PRIVATE comdlg32)
    set_target_properties(GameOfLife PROPERTIES
        WIN32_EXECUTABLE $<CONFIG:Release>
    )
endif()
