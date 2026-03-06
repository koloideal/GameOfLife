add_library(app_module STATIC
    Application.hpp
    Application.cpp
)

target_include_directories(app_module PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(app_module PUBLIC 
    core_module
    simulation_module
    renderer_module
    ui_module
    io_module
    config_module
    sfml-graphics
    sfml-window
    sfml-system
)
