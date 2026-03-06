#pragma once

#include "Widget.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Font.hpp>
#include <functional>
#include <string>

class Slider : public Widget
{
public:
    Slider(const sf::Vector2f& position, float width, 
           const std::string& label, float minValue, float maxValue, 
           const sf::Font& font);
    
    void draw(sf::RenderWindow& window) override;
    void handleEvent(const sf::Event& event) override;
    
    void setValue(float value);
    float getValue() const;
    
    void setOnChangeCallback(std::function<void(float)> callback);
    
private:
    sf::RectangleShape track_;
    sf::RectangleShape handle_;
    sf::Text labelText_;
    sf::Text valueText_;
    
    std::string label_;
    float minValue_;
    float maxValue_;
    float currentValue_;
    
    bool isDragging_;
    
    std::function<void(float)> onChangeCallback_;
    
    void updateHandlePosition();
    void updateValueText();
    bool handleContains(const sf::Vector2i& point) const;
    void setValueFromPosition(float x);
};
