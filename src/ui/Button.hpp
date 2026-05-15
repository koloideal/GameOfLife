#pragma once

#include "Widget.hpp"
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Font.hpp>
#include <functional>
#include <string>

class Button : public Widget
{
public:
    Button(float x, float y, float width, float height,
           const std::string& label, const sf::Font& font);
    
    void draw(sf::RenderWindow& window) override;
    void handleEvent(const sf::Event& event) override;
    bool containsPoint(sf::Vector2i pos) const override;
    void updateTheme() override;
    
    void setOnClick(std::function<void()> callback);
    
protected:
    const sf::Font& font_;
    sf::Text text_;
    sf::FloatRect bounds_;
    
    bool hovered_;
    bool pressed_;
    
    std::function<void()> onClick_;
    
    void updateAppearance();
    sf::Color getCurrentColor() const;
};
