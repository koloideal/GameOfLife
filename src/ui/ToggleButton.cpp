#include "ToggleButton.hpp"
#include <cmath>

ToggleButton::ToggleButton(float x, float y, float width, float height,
                           const std::string& offLabel, const std::string& onLabel,
                           const sf::Font& font)
    : Button(x, y, width, height, offLabel, font)
    , isOn_(false)
    , offLabel_(offLabel)
    , onLabel_(onLabel)
{
}

void ToggleButton::handleEvent(const sf::Event& event)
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
                isOn_ = !isOn_;
                updateLabel();
                if (onToggle_)
                    onToggle_(isOn_);
            }
            pressed_ = false;
            updateAppearance();
        }
    }
}

void ToggleButton::setOnToggle(std::function<void(bool)> callback)
{
    onToggle_ = callback;
}

void ToggleButton::setState(bool on)
{
    isOn_ = on;
    updateLabel();
}

bool ToggleButton::getState() const
{
    return isOn_;
}

void ToggleButton::updateLabel()
{
    text_.setString(isOn_ ? onLabel_ : offLabel_);
    sf::FloatRect textBounds = text_.getLocalBounds();
    float tx = std::floor(bounds_.position.x + (bounds_.size.x - textBounds.size.x) / 2.f - textBounds.position.x);
    float ty = std::floor(bounds_.position.y + (bounds_.size.y - textBounds.size.y) / 2.f - textBounds.position.y);
    text_.setPosition({tx, ty});
}
