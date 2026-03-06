#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Font.hpp>

class InfoOverlay
{
public:
    InfoOverlay(const sf::Font& font, unsigned int windowW, unsigned int windowH);
    
    void toggle();
    bool isVisible() const;
    void draw(sf::RenderWindow& window) const;
    
private:
    bool visible_;
    sf::RectangleShape background_;
    sf::Text titleText_;
    sf::Text subtitleText_;
    sf::Text descText_;
    sf::Text controlsText_;
};
