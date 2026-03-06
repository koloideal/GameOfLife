add_library(core_module STATIC
    CellState.hpp
    Grid.hpp
    Grid.cpp
)

target_include_directories(core_module PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(core_module PUBLIC config_module)
