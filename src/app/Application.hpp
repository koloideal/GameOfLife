#pragma once

#include "simulation/SimulationEngine.hpp"
#include "renderer/GridRenderer.hpp"
#include "renderer/HUDRenderer.hpp"
#include "ui/ControlPanel.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Font.hpp>
#include <memory>

class Application
{
public:
    Application();
    void run();
    
private:
    std::unique_ptr<sf::RenderWindow> window_;
    std::unique_ptr<sf::Font> font_;
    
    std::unique_ptr<SimulationEngine> engine_;
    std::unique_ptr<GridRenderer> gridRenderer_;
    std::unique_ptr<HUDRenderer> hudRenderer_;
    std::unique_ptr<ControlPanel> controlPanel_;
    
    void processEvents();
    void update();
    void render();
};
