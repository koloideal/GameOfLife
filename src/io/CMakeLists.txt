add_library(io_module STATIC
    PatternSerializer.hpp
    PatternSerializer.cpp
)

target_include_directories(io_module PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(io_module PUBLIC core_module)
