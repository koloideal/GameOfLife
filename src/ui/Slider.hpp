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
    Slider(float x, float y, float width, float height,
           float minValue, float maxValue, float initialValue,
           const std::string& label, const sf::Font& font);
    
    void draw(sf::RenderWindow& window) override;
    void handleEvent(const sf::Event& event) override;
    
    void setValue(float value);
    float getValue() const;
    
    void setOnChange(std::function<void(float)> callback);
    
private:
    const sf::Font& font_;
    sf::RectangleShape track_;
    sf::RectangleShape handle_;
    sf::Text labelText_;
    sf::Text valueText_;
    
    sf::FloatRect trackBounds_;
    sf::FloatRect handleBounds_;
    
    float minValue_;
    float maxValue_;
    float currentValue_;
    
    bool isDragging_;
    
    std::function<void(float)> onChange_;
    
    void updateHandlePosition();
    void updateValueText();
    void setValueFromPosition(float x);
};
