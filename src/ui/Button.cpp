#include "Button.hpp"
#include "config/ThemeConfig.hpp"

Button::Button(float x, float y, float width, float height,
               const std::string& label, const sf::Font& font)
    : font_(font)
    , text_(font)
    , hovered_(false)
    , pressed_(false)
{
    bounds_ = sf::FloatRect({x, y}, {width, height});
    
    shape_.setPosition({x, y});
    shape_.setSize({width, height});
    shape_.setFillColor(Theme::ButtonNormal);
    
    text_.setString(label);
    text_.setCharacterSize(14);
    text_.setFillColor(Theme::TextPrimary);
    
    sf::FloatRect textBounds = text_.getLocalBounds();
    text_.setOrigin({textBounds.size.x / 2.0f, textBounds.size.y / 2.0f});
    text_.setPosition({x + width / 2.0f, y + height / 2.0f - 2.0f});
}

void Button::draw(sf::RenderWindow& window)
{
    window.draw(shape_);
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

void Button::setOnClick(std::function<void()> callback)
{
    onClick_ = callback;
}

void Button::updateAppearance()
{
    if (pressed_)
        shape_.setFillColor(Theme::ButtonActive);
    else if (hovered_)
        shape_.setFillColor(Theme::ButtonHover);
    else
        shape_.setFillColor(Theme::ButtonNormal);
}
