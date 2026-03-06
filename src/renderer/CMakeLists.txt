add_library(renderer_module STATIC
    GridRenderer.hpp
    GridRenderer.cpp
    HUDRenderer.hpp
    HUDRenderer.cpp
)

target_include_directories(renderer_module PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(renderer_module PUBLIC 
    core_module
    config_module
    sfml-graphics
)
