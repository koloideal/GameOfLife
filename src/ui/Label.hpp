#pragma once

#include "Widget.hpp"
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Font.hpp>
#include <string>

class Label : public Widget
{
public:
    Label(float x, float y, const std::string& text,
          unsigned int charSize, const sf::Font& font);
    
    void draw(sf::RenderWindow& window) override;
    void handleEvent(const sf::Event& event) override;
    void updateTheme() override;
    
    void setText(const std::string& text);
    
private:
    sf::Text text_;
};
