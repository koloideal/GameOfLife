#pragma once

#include "Widget.hpp"
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Font.hpp>
#include <string>

class Label : public Widget
{
public:
    Label(const sf::Vector2f& position, const std::string& text, const sf::Font& font);
    
    void draw(sf::RenderWindow& window) override;
    void handleEvent(const sf::Event& event) override;
    
    void setText(const std::string& text);
    std::string getText() const;
    
private:
    sf::Text text_;
};
