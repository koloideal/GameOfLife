#include "GridRenderer.hpp"
#include "config/AppConfig.hpp"
#include "config/ThemeConfig.hpp"
#include <algorithm>

GridRenderer::GridRenderer(uint32_t viewportWidth, uint32_t viewportHeight)
    : vertices_(sf::PrimitiveType::Triangles)
    , gridLines_(sf::PrimitiveType::Lines)
    , panning_(false)
    , isDrawing_(false)
    , drawState_(CellState::Alive)
    , currentGrid_(nullptr)
{
    float gridAreaW = static_cast<float>(AppConfig::WINDOW_WIDTH - AppConfig::SIDEBAR_WIDTH);
    float winW = static_cast<float>(AppConfig::WINDOW_WIDTH);
    float winH = static_cast<float>(AppConfig::WINDOW_HEIGHT);
    
    availableW_ = gridAreaW;
    availableH_ = winH;
    
    float cellW = gridAreaW / static_cast<float>(AppConfig::DEFAULT_GRID_W);
    float cellH = availableH_ / static_cast<float>(AppConfig::DEFAULT_GRID_H);
    cellSize_ = std::min(cellW, cellH);
    zoomLevel_ = cellSize_ / AppConfig::DEFAULT_CELL_SIZE;
    
    float worldW = AppConfig::DEFAULT_GRID_W * cellSize_;
    float worldH = AppConfig::DEFAULT_GRID_H * cellSize_;
    
    gridView_.setSize({gridAreaW, availableH_});
    gridView_.setCenter({worldW / 2.f, worldH / 2.f});
    gridView_.setViewport(sf::FloatRect({0.f, 0.f}, {gridAreaW / winW, 1.0f}));
}

void GridRenderer::draw(sf::RenderWindow& window, const Grid& grid)
{
    currentGrid_ = const_cast<Grid*>(&grid);
    
    updateVertices(grid);
    
    if (cellSize_ * zoomLevel_ > 4.0f)
    {
        updateGridLines(grid);
    }
    
    window.setView(gridView_);
    
    window.draw(vertices_);
    
    if (cellSize_ * zoomLevel_ > 4.0f)
    {
        window.draw(gridLines_);
    }
    
    window.setView(window.getDefaultView());
}

void GridRenderer::handleEvent(const sf::Event& event, Grid& grid, bool isPaused, sf::RenderWindow& window)
{
    currentGrid_ = &grid;
    
    if (const auto* mouseWheel = event.getIf<sf::Event::MouseWheelScrolled>())
    {
        if (mouseWheel->position.x < static_cast<int>(availableW_))
        {
            handleZoom(mouseWheel->delta, mouseWheel->position);
        }
    }
}

void GridRenderer::setViewportSize(uint32_t width, uint32_t height)
{
    gridView_.setSize({static_cast<float>(width), static_cast<float>(height)});
}

void GridRenderer::setAvailableWidth(float w)
{
    if (std::abs(w - availableW_) < 0.5f) return;
    
    availableW_ = w;
    float winW = static_cast<float>(AppConfig::WINDOW_WIDTH);
    
    sf::Vector2f currentCenter = gridView_.getCenter();
    gridView_.setSize({availableW_, availableH_});
    gridView_.setCenter(currentCenter);
    gridView_.setViewport(sf::FloatRect({0.f, 0.f}, {availableW_ / winW, 1.0f}));
}

void GridRenderer::beginPan(const sf::Vector2i& pos)
{
    panning_ = true;
    panAnchor_ = pos;
}

void GridRenderer::continuePan(const sf::Vector2i& pos, sf::RenderWindow& window)
{
    if (!panning_)
        return;
    
    sf::Vector2f a = window.mapPixelToCoords(panAnchor_, gridView_);
    sf::Vector2f b = window.mapPixelToCoords(pos, gridView_);
    gridView_.move(a - b);
    panAnchor_ = pos;
}

void GridRenderer::endPan()
{
    panning_ = false;
}

void GridRenderer::beginDraw(const sf::Vector2i& pos, CellState state, sf::RenderWindow& window, Grid& grid)
{
    isDrawing_ = true;
    drawState_ = state;
    currentGrid_ = &grid;
    handleCellInteraction(pos, grid, state, window);
}

void GridRenderer::continueDraw(const sf::Vector2i& pos, sf::RenderWindow& window, Grid& grid)
{
    if (!isDrawing_)
        return;
    
    handleCellInteraction(pos, grid, drawState_, window);
}

void GridRenderer::endDraw()
{
    isDrawing_ = false;
}

void GridRenderer::updateVertices(const Grid& grid)
{
    vertices_.clear();
    
    uint32_t width = grid.getWidth();
    uint32_t height = grid.getHeight();
    
    for (uint32_t row = 0; row < height; ++row)
    {
        for (uint32_t col = 0; col < width; ++col)
        {
            sf::Color color = (grid.getCell(col, row) == CellState::Alive) 
                ? Theme::CellAlive 
                : Theme::CellDead;
            
            float px = static_cast<float>(col) * cellSize_;
            float py = static_cast<float>(row) * cellSize_;
            
            vertices_.append({{px, py}, color});
            vertices_.append({{px + cellSize_, py}, color});
            vertices_.append({{px, py + cellSize_}, color});
            
            vertices_.append({{px + cellSize_, py}, color});
            vertices_.append({{px + cellSize_, py + cellSize_}, color});
            vertices_.append({{px, py + cellSize_}, color});
        }
    }
}

void GridRenderer::updateGridLines(const Grid& grid)
{
    gridLines_.clear();
    
    if (cellSize_ <= 4.0f)
        return;
    
    uint32_t width = grid.getWidth();
    uint32_t height = grid.getHeight();
    
    for (uint32_t col = 0; col <= width; ++col)
    {
        float px = static_cast<float>(col) * cellSize_;
        gridLines_.append({{px, 0}, Theme::GridLine});
        gridLines_.append({{px, static_cast<float>(height) * cellSize_}, Theme::GridLine});
    }
    
    for (uint32_t row = 0; row <= height; ++row)
    {
        float py = static_cast<float>(row) * cellSize_;
        gridLines_.append({{0, py}, Theme::GridLine});
        gridLines_.append({{static_cast<float>(width) * cellSize_, py}, Theme::GridLine});
    }
}

void GridRenderer::handleZoom(float delta, const sf::Vector2i& mousePos)
{
    float factor = (delta > 0) ? 1.1f : (1.f / 1.1f);
    zoomLevel_ = std::clamp(zoomLevel_ * factor, AppConfig::MIN_ZOOM, AppConfig::MAX_ZOOM);
    cellSize_ = AppConfig::DEFAULT_CELL_SIZE * zoomLevel_;
    gridView_.zoom(1.f / factor);
}

void GridRenderer::handleCellInteraction(const sf::Vector2i& pos, Grid& grid, CellState state, sf::RenderWindow& window)
{
    sf::Vector2f world = window.mapPixelToCoords(pos, gridView_);
    
    int col = static_cast<int>(world.x / cellSize_);
    int row = static_cast<int>(world.y / cellSize_);
    
    if (col >= 0 && col < static_cast<int>(grid.getWidth()) && 
        row >= 0 && row < static_cast<int>(grid.getHeight()))
    {
        grid.setCell(static_cast<uint32_t>(col), static_cast<uint32_t>(row), state);
    }
}
