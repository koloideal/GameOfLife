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
    
    float currentDensity_;
    
    void processEvents();
    void update();
    void render();
    
    void setupCallbacks();
    void updateGridDimensionsLabel();
    
    void handleStartPause(bool isRunning);
    void handleStep();
    void handleReset();
    void handleClear();
    void handleRandomize();
    void handleSave();
    void handleLoad();
    void handleSpeedChange(float speed);
    void handleDensityChange(float density);
    void handleToroidalChange(bool toroidal);
};
