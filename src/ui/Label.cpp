#include "Label.hpp"
#include "config/ThemeConfig.hpp"

Label::Label(const sf::Vector2f& position, const std::string& text, const sf::Font& font)
{
    text_.setFont(font);
    text_.setString(text);
    text_.setCharacterSize(12);
    text_.setFillColor(Theme::TextPrimary);
    text_.setPosition(position);
}

void Label::draw(sf::RenderWindow& window)
{
    if (!visible_)
        return;
    
    window.draw(text_);
}

void Label::handleEvent(const sf::Event& event)
{
}

void Label::setText(const std::string& text)
{
    text_.setString(text);
}

std::string Label::getText() const
{
    return text_.getString();
}
