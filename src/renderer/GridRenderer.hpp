#pragma once

#include "core/Grid.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/Window/Event.hpp>
#include <memory>
#include <optional>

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
    
    std::optional<sf::Vector2u> screenToGrid(const sf::Vector2i& screenPos, 
                                              const sf::RenderWindow& window, 
                                              const Grid& grid) const;
    
    void handleZoom(float delta);
    void handlePan(const sf::Vector2i& currentPos);
};
