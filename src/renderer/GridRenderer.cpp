#include "GridRenderer.hpp"
#include "config/AppConfig.hpp"
#include "config/ThemeConfig.hpp"

GridRenderer::GridRenderer(uint32_t viewportWidth, uint32_t viewportHeight)
    : vertices_(sf::PrimitiveType::Triangles)
    , gridLines_(sf::PrimitiveType::Lines)
    , cellSize_(AppConfig::DEFAULT_CELL_SIZE)
    , zoom_(1.0f)
    , isPanning_(false)
    , isDrawing_(false)
    , isErasing_(false)
{
    gridView_ = sf::View(sf::FloatRect({0.0f, 0.0f}, 
                         {static_cast<float>(viewportWidth), 
                          static_cast<float>(viewportHeight)}));
}

void GridRenderer::draw(sf::RenderWindow& window, const Grid& grid)
{
    updateVertices(grid);
    
    if (cellSize_ * zoom_ > 4.0f)
    {
        updateGridLines(grid);
    }
    
    sf::View originalView = window.getView();
    window.setView(gridView_);
    
    window.draw(vertices_);
    
    if (cellSize_ * zoom_ > 4.0f)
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
        if (mousePressed->button == sf::Mouse::Button::Middle)
        {
            isPanning_ = true;
            lastMousePos_ = mousePressed->position;
        }
        else if (isPaused && mousePressed->button == sf::Mouse::Button::Left)
        {
            isDrawing_ = true;
            handleCellInteraction(mousePressed->position, grid, CellState::Alive);
        }
        else if (isPaused && mousePressed->button == sf::Mouse::Button::Right)
        {
            isErasing_ = true;
            handleCellInteraction(mousePressed->position, grid, CellState::Dead);
        }
    }
    
    if (const auto* mouseReleased = event.getIf<sf::Event::MouseButtonReleased>())
    {
        if (mouseReleased->button == sf::Mouse::Button::Middle)
        {
            isPanning_ = false;
        }
        else if (mouseReleased->button == sf::Mouse::Button::Left)
        {
            isDrawing_ = false;
        }
        else if (mouseReleased->button == sf::Mouse::Button::Right)
        {
            isErasing_ = false;
        }
    }
    
    if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>())
    {
        if (isPanning_)
        {
            handlePan(mouseMoved->position);
        }
        else if (isDrawing_)
        {
            handleCellInteraction(mouseMoved->position, grid, CellState::Alive);
        }
        else if (isErasing_)
        {
            handleCellInteraction(mouseMoved->position, grid, CellState::Dead);
        }
    }
}

void GridRenderer::setViewportSize(uint32_t width, uint32_t height)
{
    gridView_.setSize({static_cast<float>(width), static_cast<float>(height)});
}

void GridRenderer::updateVertices(const Grid& grid)
{
    vertices_.clear();
    
    uint32_t width = grid.getWidth();
    uint32_t height = grid.getHeight();
    
    for (uint32_t y = 0; y < height; ++y)
    {
        for (uint32_t x = 0; x < width; ++x)
        {
            sf::Color color = (grid.getCell(x, y) == CellState::Alive) 
                ? Theme::CellAlive 
                : Theme::CellDead;
            
            float px = static_cast<float>(x) * cellSize_;
            float py = static_cast<float>(y) * cellSize_;
            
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
    
    uint32_t width = grid.getWidth();
    uint32_t height = grid.getHeight();
    
    for (uint32_t x = 0; x <= width; ++x)
    {
        float px = static_cast<float>(x) * cellSize_;
        gridLines_.append({{px, 0}, Theme::GridLine});
        gridLines_.append({{px, static_cast<float>(height) * cellSize_}, Theme::GridLine});
    }
    
    for (uint32_t y = 0; y <= height; ++y)
    {
        float py = static_cast<float>(y) * cellSize_;
        gridLines_.append({{0, py}, Theme::GridLine});
        gridLines_.append({{static_cast<float>(width) * cellSize_, py}, Theme::GridLine});
    }
}

void GridRenderer::handleZoom(float delta, const sf::Vector2i& position)
{
    float factor = (delta > 0) ? 1.1f : 0.9f;
    zoom_ *= factor;
    
    if (zoom_ < AppConfig::MIN_ZOOM)
        zoom_ = AppConfig::MIN_ZOOM;
    if (zoom_ > AppConfig::MAX_ZOOM)
        zoom_ = AppConfig::MAX_ZOOM;
    
    gridView_.zoom(1.0f / factor);
}

void GridRenderer::handlePan(const sf::Vector2i& currentPos)
{
    sf::Vector2i delta = lastMousePos_ - currentPos;
    gridView_.move({static_cast<float>(delta.x), static_cast<float>(delta.y)});
    lastMousePos_ = currentPos;
}

void GridRenderer::handleCellInteraction(const sf::Vector2i& position, Grid& grid, CellState state)
{
    sf::Vector2f worldPos = gridView_.getInverseTransform().transformPoint(sf::Vector2f(position));
    
    int x = static_cast<int>(worldPos.x / cellSize_);
    int y = static_cast<int>(worldPos.y / cellSize_);
    
    if (x >= 0 && x < static_cast<int>(grid.getWidth()) && 
        y >= 0 && y < static_cast<int>(grid.getHeight()))
    {
        grid.setCell(static_cast<uint32_t>(x), static_cast<uint32_t>(y), state);
    }
}
