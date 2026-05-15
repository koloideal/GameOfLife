#include "Label.hpp"
#include "config/ThemeConfig.hpp"

Label::Label(float x, float y, const std::string& text,
             unsigned int charSize, const sf::Font& font)
    : text_(font)
{
    text_.setString(text);
    text_.setCharacterSize(charSize);
    text_.setFillColor(Theme::TextPrimary);
    text_.setPosition({x, y});
}

void Label::draw(sf::RenderWindow& window)
{
    window.draw(text_);
}

void Label::handleEvent(const sf::Event& event)
{
}

void Label::setText(const std::string& text)
{
    text_.setString(text);
}

void Label::updateTheme()
{
    text_.setFillColor(Theme::TextPrimary);
}
