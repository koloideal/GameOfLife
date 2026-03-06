#pragma once

#include "Widget.hpp"
#include "Button.hpp"
#include "ToggleButton.hpp"
#include "Slider.hpp"
#include "Label.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Font.hpp>
#include <memory>
#include <vector>
#include <functional>

class ControlPanel : public Widget
{
public:
    ControlPanel(const sf::Vector2f& position, const sf::Vector2f& size, const sf::Font& font);
    
    void draw(sf::RenderWindow& window) override;
    void handleEvent(const sf::Event& event) override;
    
    void setStartPauseCallback(std::function<void(bool)> callback);
    void setStepCallback(std::function<void()> callback);
    void setResetCallback(std::function<void()> callback);
    void setClearCallback(std::function<void()> callback);
    void setRandomizeCallback(std::function<void()> callback);
    void setSaveCallback(std::function<void()> callback);
    void setLoadCallback(std::function<void()> callback);
    void setSpeedChangeCallback(std::function<void(float)> callback);
    void setDensityChangeCallback(std::function<void(float)> callback);
    void setToroidalCallback(std::function<void(bool)> callback);
    
    void setGridDimensionsText(const std::string& text);
    void setStartPauseState(bool isRunning);
    
private:
    sf::RectangleShape background_;
    const sf::Font& font_;
    
    std::unique_ptr<ToggleButton> startPauseButton_;
    std::unique_ptr<Button> stepButton_;
    std::unique_ptr<Button> resetButton_;
    std::unique_ptr<Button> clearButton_;
    std::unique_ptr<Button> randomizeButton_;
    std::unique_ptr<Button> saveButton_;
    std::unique_ptr<Button> loadButton_;
    std::unique_ptr<Slider> speedSlider_;
    std::unique_ptr<Slider> densitySlider_;
    std::unique_ptr<ToggleButton> toroidalButton_;
    std::unique_ptr<Label> gridDimensionsLabel_;
    
    std::vector<Widget*> widgets_;
};
