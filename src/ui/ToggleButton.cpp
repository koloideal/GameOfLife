#include "ToggleButton.hpp"

ToggleButton::ToggleButton(const sf::Vector2f& position, const sf::Vector2f& size, 
                           const std::string& labelOff, const std::string& labelOn, 
                           const sf::Font& font)
    : Button(position, size, labelOff, font)
    , isOn_(false)
    , labelOff_(labelOff)
    , labelOn_(labelOn)
{
}

void ToggleButton::handleEvent(const sf::Event& event)
{
    if (!visible_)
        return;
    
    if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>())
    {
        if (contains(mouseMoved->position))
        {
            if (state_ != State::Pressed)
                state_ = State::Hover;
        }
        else
        {
            state_ = State::Normal;
        }
        updateAppearance();
    }
    
    if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (mousePressed->button == sf::Mouse::Button::Left && contains(mousePressed->position))
        {
            state_ = State::Pressed;
            updateAppearance();
        }
    }
    
    if (const auto* mouseReleased = event.getIf<sf::Event::MouseButtonReleased>())
    {
        if (mouseReleased->button == sf::Mouse::Button::Left)
        {
            if (state_ == State::Pressed && contains(mouseReleased->position))
            {
                isOn_ = !isOn_;
                updateLabel();
                
                if (toggleCallback_)
                    toggleCallback_(isOn_);
            }
            
            if (contains(mouseReleased->position))
                state_ = State::Hover;
            else
                state_ = State::Normal;
            
            updateAppearance();
        }
    }
}

void ToggleButton::setToggleCallback(std::function<void(bool)> callback)
{
    toggleCallback_ = callback;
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
    setLabel(isOn_ ? labelOn_ : labelOff_);
}
