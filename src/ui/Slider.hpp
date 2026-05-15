#pragma once

#include "Widget.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/CircleShape.hpp>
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
    void updateTheme() override;
    
    void setValue(float value);
    float getValue() const;
    
    void setOnChange(std::function<void(float)> callback);
    
private:
    float x_;
    float y_;
    float width_;
    const sf::Font& font_;
    sf::RectangleShape track_;
    sf::CircleShape thumb_;
    sf::Text labelText_;
    sf::Text valueText_;
    
    float minValue_;
    float maxValue_;
    float currentValue_;
    
    bool dragging_;
    
    std::function<void(float)> onChange_;
    
    void updateThumbPosition();
    void updateValueText();
};
