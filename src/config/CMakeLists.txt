add_library(config_module STATIC
    AppConfig.hpp
    ThemeConfig.hpp
)

set_target_properties(config_module PROPERTIES LINKER_LANGUAGE CXX)

target_include_directories(config_module PUBLIC ${CMAKE_SOURCE_DIR}/src)

target_link_libraries(config_module PUBLIC sfml-graphics)
