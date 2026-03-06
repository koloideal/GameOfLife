add_library(simulation_module STATIC
    SimulationEngine.hpp
    SimulationEngine.cpp
)

target_include_directories(simulation_module PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(simulation_module PUBLIC 
    core_module
    sfml-system
)
