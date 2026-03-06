#pragma once

#include "CellState.hpp"
#include <vector>
#include <cstdint>

class Grid
{
public:
    Grid(uint32_t width, uint32_t height);
    
    uint32_t getWidth() const;
    uint32_t getHeight() const;
    
    CellState getCell(uint32_t x, uint32_t y) const;
    void setCell(uint32_t x, uint32_t y, CellState state);
    void toggleCell(uint32_t x, uint32_t y);
    
    void clear();
    void randomize(float density);
    void resize(uint32_t width, uint32_t height);
    
    Grid tick(bool toroidal) const;
    uint32_t countAliveCells() const;
    
private:
    uint32_t width_;
    uint32_t height_;
    std::vector<std::vector<CellState>> cells_;
    
    int countNeighbors(uint32_t x, uint32_t y, bool toroidal) const;
};
