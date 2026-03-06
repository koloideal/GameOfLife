#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>

class Widget
{
public:
    virtual ~Widget() = default;
    
    virtual void draw(sf::RenderWindow& window) = 0;
    virtual void handleEvent(const sf::Event& event) = 0;
    
    void setVisible(bool visible);
    bool isVisible() const;
    
protected:
    bool visible_ = true;
};
