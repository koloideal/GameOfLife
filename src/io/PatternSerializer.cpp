#define NOMINMAX

#include "PatternSerializer.hpp"
#include <fstream>
#include <sstream>
#include <windows.h>
#include <commdlg.h>

bool PatternSerializer::saveToFile(const Grid& grid, const std::string& path)
{
    std::ofstream file(path);
    if (!file.is_open())
        return false;
    
    file << "!Name: Game of Life Pattern\n";
    file << "!Size: " << grid.getWidth() << "x" << grid.getHeight() << "\n";
    
    for (uint32_t y = 0; y < grid.getHeight(); ++y)
    {
        for (uint32_t x = 0; x < grid.getWidth(); ++x)
        {
            file << (grid.getCell(x, y) == CellState::Alive ? 'O' : '.');
        }
        file << '\n';
    }
    
    return true;
}

std::optional<Grid> PatternSerializer::loadFromFile(const std::string& path)
{
    std::ifstream file(path);
    if (!file.is_open())
        return std::nullopt;
    
    std::vector<std::string> lines;
    std::string line;
    
    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '!')
            continue;
        lines.push_back(line);
    }
    
    if (lines.empty())
        return std::nullopt;
    
    uint32_t height = static_cast<uint32_t>(lines.size());
    uint32_t width = 0;
    
    for (const auto& l : lines)
    {
        width = std::max(width, static_cast<uint32_t>(l.size()));
    }
    
    Grid grid(width, height);
    
    for (uint32_t y = 0; y < height; ++y)
    {
        for (uint32_t x = 0; x < lines[y].size(); ++x)
        {
            if (lines[y][x] == 'O' || lines[y][x] == 'o')
            {
                grid.setCell(x, y, CellState::Alive);
            }
        }
    }
    
    return grid;
}

std::string PatternSerializer::openFileDialog()
{
    OPENFILENAMEA ofn;
    char szFile[260] = {0};
    
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = "Cell Files\0*.cells\0All Files\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = NULL;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
    
    if (GetOpenFileNameA(&ofn) == TRUE)
    {
        return std::string(ofn.lpstrFile);
    }
    
    return "";
}

std::string PatternSerializer::saveFileDialog()
{
    OPENFILENAMEA ofn;
    char szFile[260] = {0};
    
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = sizeof(szFile);
    ofn.lpstrFilter = "Cell Files\0*.cells\0All Files\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = NULL;
    ofn.lpstrDefExt = "cells";
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;
    
    if (GetSaveFileNameA(&ofn) == TRUE)
    {
        return std::string(ofn.lpstrFile);
    }
    
    return "";
}
