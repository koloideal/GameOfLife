#include "Grid.hpp"
#include <random>

Grid::Grid(uint32_t width, uint32_t height)
    : width_(width), height_(height)
{
    cells_.resize(height_);
    for (auto& row : cells_)
    {
        row.resize(width_, CellState::Dead);
    }
}

uint32_t Grid::getWidth() const
{
    return width_;
}

uint32_t Grid::getHeight() const
{
    return height_;
}

CellState Grid::getCell(uint32_t x, uint32_t y) const
{
    if (x >= width_ || y >= height_)
        return CellState::Dead;
    return cells_[y][x];
}

void Grid::setCell(uint32_t x, uint32_t y, CellState state)
{
    if (x < width_ && y < height_)
    {
        cells_[y][x] = state;
    }
}

void Grid::toggleCell(uint32_t x, uint32_t y)
{
    if (x < width_ && y < height_)
    {
        cells_[y][x] = (cells_[y][x] == CellState::Alive) ? CellState::Dead : CellState::Alive;
    }
}

void Grid::clear()
{
    for (auto& row : cells_)
    {
        for (auto& cell : row)
        {
            cell = CellState::Dead;
        }
    }
}

void Grid::randomize(float density)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dis(0.0f, 1.0f);
    
    for (auto& row : cells_)
    {
        for (auto& cell : row)
        {
            cell = (dis(gen) < density) ? CellState::Alive : CellState::Dead;
        }
    }
}

void Grid::resize(uint32_t width, uint32_t height)
{
    width_ = width;
    height_ = height;
    cells_.clear();
    cells_.resize(height_);
    for (auto& row : cells_)
    {
        row.resize(width_, CellState::Dead);
    }
}

int Grid::countNeighbors(uint32_t x, uint32_t y, bool toroidal) const
{
    int count = 0;
    
    for (int dy = -1; dy <= 1; ++dy)
    {
        for (int dx = -1; dx <= 1; ++dx)
        {
            if (dx == 0 && dy == 0)
                continue;
            
            int nx = static_cast<int>(x) + dx;
            int ny = static_cast<int>(y) + dy;
            
            if (toroidal)
            {
                nx = (nx + static_cast<int>(width_)) % static_cast<int>(width_);
                ny = (ny + static_cast<int>(height_)) % static_cast<int>(height_);
            }
            else
            {
                if (nx < 0 || nx >= static_cast<int>(width_) || 
                    ny < 0 || ny >= static_cast<int>(height_))
                    continue;
            }
            
            if (cells_[ny][nx] == CellState::Alive)
                ++count;
        }
    }
    
    return count;
}

Grid Grid::tick(bool toroidal) const
{
    Grid next(width_, height_);
    
    for (uint32_t y = 0; y < height_; ++y)
    {
        for (uint32_t x = 0; x < width_; ++x)
        {
            int neighbors = countNeighbors(x, y, toroidal);
            CellState current = cells_[y][x];
            
            if (current == CellState::Alive)
            {
                next.cells_[y][x] = (neighbors == 2 || neighbors == 3) ? CellState::Alive : CellState::Dead;
            }
            else
            {
                next.cells_[y][x] = (neighbors == 3) ? CellState::Alive : CellState::Dead;
            }
        }
    }
    
    return next;
}

uint32_t Grid::countAliveCells() const
{
    uint32_t count = 0;
    for (const auto& row : cells_)
    {
        for (const auto& cell : row)
        {
            if (cell == CellState::Alive)
                ++count;
        }
    }
    return count;
}
