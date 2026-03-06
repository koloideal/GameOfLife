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
    void handleEvent(const sf::Event& event, Grid& grid, bool isPaused, sf::RenderWindow& window);
    
    void setViewportSize(uint32_t width, uint32_t height);
    void setAvailableWidth(float w);
    
    void beginPan(const sf::Vector2i& pos);
    void continuePan(const sf::Vector2i& pos, sf::RenderWindow& window);
    void endPan();
    
    void beginDraw(const sf::Vector2i& pos, CellState state, sf::RenderWindow& window, Grid& grid);
    void continueDraw(const sf::Vector2i& pos, sf::RenderWindow& window, Grid& grid);
    void endDraw();
    
private:
    sf::View gridView_;
    sf::VertexArray vertices_;
    sf::VertexArray gridLines_;
    
    float cellSize_;
    float zoomLevel_;
    float availableW_;
    float availableH_;
    
    bool panning_;
    sf::Vector2i panAnchor_;
    
    bool isDrawing_;
    CellState drawState_;
    Grid* currentGrid_;
    
    void updateVertices(const Grid& grid);
    void updateGridLines(const Grid& grid);
    
    void handleZoom(float delta, const sf::Vector2i& position);
    void handleCellInteraction(const sf::Vector2i& position, Grid& grid, CellState state, sf::RenderWindow& window);
};
