#include "Button.hpp"
#include "ui/RoundedRect.hpp"
#include "config/ThemeConfig.hpp"
#include <cmath>

Button::Button(float x, float y, float width, float height,
               const std::string& label, const sf::Font& font)
    : font_(font)
    , text_(font)
    , hovered_(false)
    , pressed_(false)
{
    bounds_ = sf::FloatRect({x, y}, {width, height});
    
    text_.setString(label);
    text_.setCharacterSize(14);
    text_.setFillColor(Theme::TextPrimary);
    text_.setStyle(sf::Text::Bold);
    
    sf::FloatRect textBounds = text_.getLocalBounds();
    float tx = std::floor(bounds_.position.x + (bounds_.size.x - textBounds.size.x) / 2.f - textBounds.position.x);
    float ty = std::floor(bounds_.position.y + (bounds_.size.y - textBounds.size.y) / 2.f - textBounds.position.y);
    text_.setPosition({tx, ty});
}

void Button::draw(sf::RenderWindow& window)
{
    sf::VertexArray border = makeRoundedRect(
        bounds_.position.x - 1.f,
        bounds_.position.y - 1.f,
        bounds_.size.x + 2.f,
        bounds_.size.y + 2.f,
        6.0f,
        Theme::ButtonBorder
    );
    window.draw(border);
    
    sf::VertexArray background = makeRoundedRect(
        bounds_.position.x,
        bounds_.position.y,
        bounds_.size.x,
        bounds_.size.y,
        6.0f,
        getCurrentColor()
    );
    window.draw(background);
    
    window.draw(text_);
}

void Button::handleEvent(const sf::Event& event)
{
    if (const auto* moved = event.getIf<sf::Event::MouseMoved>())
    {
        hovered_ = bounds_.contains(sf::Vector2f(moved->position));
        updateAppearance();
    }
    
    if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (pressed->button == sf::Mouse::Button::Left &&
            bounds_.contains(sf::Vector2f(pressed->position)))
        {
            pressed_ = true;
            updateAppearance();
        }
    }
    
    if (const auto* released = event.getIf<sf::Event::MouseButtonReleased>())
    {
        if (released->button == sf::Mouse::Button::Left)
        {
            if (pressed_ && bounds_.contains(sf::Vector2f(released->position)))
            {
                if (onClick_)
                    onClick_();
            }
            pressed_ = false;
            updateAppearance();
        }
    }
}

bool Button::containsPoint(sf::Vector2i pos) const
{
    return bounds_.contains(sf::Vector2f(pos));
}

void Button::setOnClick(std::function<void()> callback)
{
    onClick_ = callback;
}

void Button::updateAppearance()
{
    text_.setFillColor(Theme::TextPrimary);
}

void Button::updateTheme()
{
    text_.setFillColor(Theme::TextPrimary);
}

sf::Color Button::getCurrentColor() const
{
    if (pressed_)
        return Theme::ButtonActive;
    else if (hovered_)
        return Theme::ButtonHover;
    else
        return Theme::ButtonNormal;
}
