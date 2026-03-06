#pragma once

#include "Widget.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Font.hpp>
#include <functional>
#include <string>

class Button : public Widget
{
public:
    Button(const sf::Vector2f& position, const sf::Vector2f& size, 
           const std::string& label, const sf::Font& font);
    
    void draw(sf::RenderWindow& window) override;
    void handleEvent(const sf::Event& event) override;
    
    void setCallback(std::function<void()> callback);
    void setLabel(const std::string& label);
    
protected:
    sf::RectangleShape shape_;
    sf::Text text_;
    std::function<void()> callback_;
    
    enum class State { Normal, Hover, Pressed };
    State state_;
    
    bool contains(const sf::Vector2i& point) const;
    void updateAppearance();
};
