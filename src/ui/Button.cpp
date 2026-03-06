#include "Button.hpp"
#include "config/ThemeConfig.hpp"

Button::Button(const sf::Vector2f& position, const sf::Vector2f& size, 
               const std::string& label, const sf::Font& font)
    : state_(State::Normal)
{
    shape_.setPosition(position);
    shape_.setSize(size);
    shape_.setFillColor(Theme::ButtonNormal);
    
    text_.setFont(font);
    text_.setString(label);
    text_.setCharacterSize(14);
    text_.setFillColor(Theme::TextPrimary);
    
    sf::FloatRect textBounds = text_.getLocalBounds();
    text_.setOrigin(textBounds.width / 2.0f, textBounds.height / 2.0f);
    text_.setPosition(position.x + size.x / 2.0f, position.y + size.y / 2.0f - 2.0f);
}

void Button::draw(sf::RenderWindow& window)
{
    if (!visible_)
        return;
    
    window.draw(shape_);
    window.draw(text_);
}

void Button::handleEvent(const sf::Event& event)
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
                if (callback_)
                    callback_();
            }
            
            if (contains(mouseReleased->position))
                state_ = State::Hover;
            else
                state_ = State::Normal;
            
            updateAppearance();
        }
    }
}

void Button::setCallback(std::function<void()> callback)
{
    callback_ = callback;
}

void Button::setLabel(const std::string& label)
{
    text_.setString(label);
    sf::FloatRect textBounds = text_.getLocalBounds();
    sf::Vector2f pos = shape_.getPosition();
    sf::Vector2f size = shape_.getSize();
    text_.setOrigin(textBounds.width / 2.0f, textBounds.height / 2.0f);
    text_.setPosition(pos.x + size.x / 2.0f, pos.y + size.y / 2.0f - 2.0f);
}

bool Button::contains(const sf::Vector2i& point) const
{
    return shape_.getGlobalBounds().contains(static_cast<sf::Vector2f>(point));
}

void Button::updateAppearance()
{
    switch (state_)
    {
        case State::Normal:
            shape_.setFillColor(Theme::ButtonNormal);
            break;
        case State::Hover:
            shape_.setFillColor(Theme::ButtonHover);
            break;
        case State::Pressed:
            shape_.setFillColor(Theme::ButtonActive);
            break;
    }
}
