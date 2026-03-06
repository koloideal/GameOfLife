add_library(ui_module STATIC
    Widget.hpp
    Widget.cpp
    Button.hpp
    Button.cpp
    ToggleButton.hpp
    ToggleButton.cpp
    Slider.hpp
    Slider.cpp
    Label.hpp
    Label.cpp
    ControlPanel.hpp
    ControlPanel.cpp
)

target_include_directories(ui_module PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(ui_module PUBLIC 
    config_module
    sfml-graphics
)
