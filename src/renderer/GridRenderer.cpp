#include "GridRenderer.hpp"
#include "config/AppConfig.hpp"
#include "config/ThemeConfig.hpp"
#include <algorithm>

GridRenderer::GridRenderer(uint32_t viewportWidth, uint32_t viewportHeight)
    : vertices_(sf::PrimitiveType::Triangles)
    , gridLines_(sf::PrimitiveType::Lines)
    , cellSize_(AppConfig::DEFAULT_CELL_SIZE)
    , zoomLevel_(1.0f)
    , panning_(false)
    , isDrawing_(false)
{
    gridView_ = sf::View(sf::FloatRect({0.0f, 0.0f}, 
                         {static_cast<float>(viewportWidth), 
                          static_cast<float>(viewportHeight)}));
}

void GridRenderer::draw(sf::RenderWindow& window, const Grid& grid)
{
    updateVertices(grid);
    
    if (cellSize_ * zoomLevel_ > 4.0f)
    {
        updateGridLines(grid);
    }
    
    sf::View originalView = window.getView();
    window.setView(gridView_);
    
    window.draw(vertices_);
    
    if (cellSize_ * zoomLevel_ > 4.0f)
    {
        window.draw(gridLines_);
    }
    
    window.setView(originalView);
}

void GridRenderer::handleEvent(const sf::Event& event, Grid& grid, bool isPaused)
{
    if (const auto* mouseWheel = event.getIf<sf::Event::MouseWheelScrolled>())
    {
        handleZoom(mouseWheel->delta, mouseWheel->position);
    }
    
    if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (mousePressed->button == sf::Mouse::Button::Right)
        {
            beginPan(mousePressed->position);
        }
        else if (isPaused && mousePressed->button == sf::Mouse::Button::Left)
        {
            isDrawing_ = true;
            handleCellInteraction(mousePressed->position, grid, CellState::Alive);
        }
    }
    
    if (const auto* mouseReleased = event.getIf<sf::Event::MouseButtonReleased>())
    {
        if (mouseReleased->button == sf::Mouse::Button::Right)
        {
            endPan();
        }
        else if (mouseReleased->button == sf::Mouse::Button::Left)
        {
            isDrawing_ = false;
        }
    }
    
    if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>())
    {
        continuePan(mouseMoved->position);
        
        if (isDrawing_)
        {
            handleCellInteraction(mouseMoved->position, grid, CellState::Alive);
        }
    }
}

void GridRenderer::setViewportSize(uint32_t width, uint32_t height)
{
    gridView_.setSize({static_cast<float>(width), static_cast<float>(height)});
}

void GridRenderer::beginPan(const sf::Vector2i& pos)
{
    panning_ = true;
    panAnchor_ = pos;
}

void GridRenderer::continuePan(const sf::Vector2i& pos)
{
    if (!panning_)
        return;
    
    sf::Vector2f delta(static_cast<float>(panAnchor_.x - pos.x),
                       static_cast<float>(panAnchor_.y - pos.y));
    gridView_.move(delta * (1.f / zoomLevel_));
    panAnchor_ = pos;
}

void GridRenderer::endPan()
{
    panning_ = false;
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

void GridRenderer::handleCellInteraction(const sf::Vector2i& pos, Grid& grid, CellState state)
{
    sf::Vector2f world = gridView_.getInverseTransform().transformPoint(sf::Vector2f(pos));
    
    int col = static_cast<int>(world.x / cellSize_);
    int row = static_cast<int>(world.y / cellSize_);
    
    if (col >= 0 && col < static_cast<int>(grid.getWidth()) && 
        row >= 0 && row < static_cast<int>(grid.getHeight()))
    {
        grid.setCell(static_cast<uint32_t>(col), static_cast<uint32_t>(row), state);
    }
}
