#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/System/Vector2.hpp>

class Widget
{
public:
    virtual ~Widget() = default;
    
    virtual void draw(sf::RenderWindow& window) = 0;
    virtual void handleEvent(const sf::Event& event) = 0;
    virtual bool containsPoint(sf::Vector2i pos) const { return false; }
    virtual void updateTheme() {}
};
