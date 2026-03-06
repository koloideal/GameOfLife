#pragma once

#include "core/Grid.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/Window/Event.hpp>

class GridRenderer
{
public:
    GridRenderer(uint32_t viewportWidth, uint32_t viewportHeight);
    
    void draw(sf::RenderWindow& window, const Grid& grid);
    void handleEvent(const sf::Event& event, Grid& grid, bool isPaused);
    
    void setViewportSize(uint32_t width, uint32_t height);
    
private:
    sf::View gridView_;
    sf::VertexArray vertices_;
    sf::VertexArray gridLines_;
    
    float cellSize_;
    float zoom_;
    
    bool isPanning_;
    sf::Vector2i lastMousePos_;
    
    bool isDrawing_;
    bool isErasing_;
    
    void updateVertices(const Grid& grid);
    void updateGridLines(const Grid& grid);
    
    void handleZoom(float delta, const sf::Vector2i& position);
    void handlePan(const sf::Vector2i& currentPos);
    void handleCellInteraction(const sf::Vector2i& position, Grid& grid, CellState state);
};
