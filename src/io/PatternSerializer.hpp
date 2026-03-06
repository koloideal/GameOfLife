#pragma once

#include "core/Grid.hpp"
#include <string>
#include <optional>

class PatternSerializer
{
public:
    static bool saveToFile(const Grid& grid, const std::string& path);
    static std::optional<Grid> loadFromFile(const std::string& path);
    
    static std::string openFileDialog();
    static std::string saveFileDialog();
};
