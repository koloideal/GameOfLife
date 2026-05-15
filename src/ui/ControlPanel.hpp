#pragma once

#include "Widget.hpp"
#include "Button.hpp"
#include "ToggleButton.hpp"
#include "Slider.hpp"
#include "Label.hpp"
#include "simulation/SimulationEngine.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#include <memory>
#include <vector>

class ControlPanel : public Widget
{
public:
    ControlPanel(float x, float windowHeight, const sf::Font& font,
                 SimulationEngine& engine);
    
    void draw(sf::RenderWindow& window) override;
    void handleEvent(const sf::Event& event) override;
    bool containsPoint(sf::Vector2i pos) const override;
    
    void updateGridDimensionsLabel(uint32_t width, uint32_t height);
    void setStartPauseState(bool isRunning);
    bool isHoveringAnyWidget(sf::Vector2i mousePos) const;
    
    bool isCollapsed() const;
    float currentWidth() const;
    void updateTheme();
    
private:
    float x_;
    float windowHeight_;
    const sf::Font& font_;
    SimulationEngine& engine_;
    
    sf::RectangleShape background_;
    
    std::vector<std::unique_ptr<Widget>> widgets_;
    
    ToggleButton* startPauseButton_;
    ToggleButton* toroidalButton_;
    Slider* speedSlider_;
    Slider* densitySlider_;
    Label* gridDimensionsLabel_;
    
    bool collapsed_;
    sf::RectangleShape toggleBtn_;
    sf::Text toggleLabel_;
    sf::FloatRect toggleBtnBounds_;
    
    void repositionToggle();
};
