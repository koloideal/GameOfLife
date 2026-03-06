#include "Slider.hpp"
#include "config/ThemeConfig.hpp"
#include <sstream>
#include <iomanip>
#include <algorithm>

Slider::Slider(const sf::Vector2f& position, float width, 
               const std::string& label, float minValue, float maxValue, 
               const sf::Font& font)
    : label_(label)
    , minValue_(minValue)
    , maxValue_(maxValue)
    , currentValue_(minValue)
    , isDragging_(false)
{
    track_.setPosition(position.x, position.y + 20.0f);
    track_.setSize({width, 4.0f});
    track_.setFillColor(Theme::ButtonNormal);
    
    handle_.setSize({12.0f, 16.0f});
    handle_.setFillColor(Theme::ButtonHover);
    
    labelText_.setFont(font);
    labelText_.setString(label);
    labelText_.setCharacterSize(12);
    labelText_.setFillColor(Theme::TextPrimary);
    labelText_.setPosition(position);
    
    valueText_.setFont(font);
    valueText_.setCharacterSize(12);
    valueText_.setFillColor(Theme::TextPrimary);
    
    updateHandlePosition();
    updateValueText();
}

void Slider::draw(sf::RenderWindow& window)
{
    if (!visible_)
        return;
    
    window.draw(labelText_);
    window.draw(valueText_);
    window.draw(track_);
    window.draw(handle_);
}

void Slider::handleEvent(const sf::Event& event)
{
    if (!visible_)
        return;
    
    if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (mousePressed->button == sf::Mouse::Button::Left)
        {
            if (handleContains(mousePressed->position) || 
                track_.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePressed->position)))
            {
                isDragging_ = true;
                setValueFromPosition(static_cast<float>(mousePressed->position.x));
            }
        }
    }
    
    if (const auto* mouseReleased = event.getIf<sf::Event::MouseButtonReleased>())
    {
        if (mouseReleased->button == sf::Mouse::Button::Left)
        {
            isDragging_ = false;
        }
    }
    
    if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>())
    {
        if (isDragging_)
        {
            setValueFromPosition(static_cast<float>(mouseMoved->position.x));
        }
    }
}

void Slider::setValue(float value)
{
    currentValue_ = std::clamp(value, minValue_, maxValue_);
    updateHandlePosition();
    updateValueText();
}

float Slider::getValue() const
{
    return currentValue_;
}

void Slider::setOnChangeCallback(std::function<void(float)> callback)
{
    onChangeCallback_ = callback;
}

void Slider::updateHandlePosition()
{
    float t = (currentValue_ - minValue_) / (maxValue_ - minValue_);
    float trackWidth = track_.getSize().x;
    float handleX = track_.getPosition().x + t * trackWidth - handle_.getSize().x / 2.0f;
    float handleY = track_.getPosition().y + track_.getSize().y / 2.0f - handle_.getSize().y / 2.0f;
    handle_.setPosition(handleX, handleY);
}

void Slider::updateValueText()
{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(0) << currentValue_;
    valueText_.setString(oss.str());
    
    sf::FloatRect bounds = valueText_.getLocalBounds();
    sf::Vector2f trackPos = track_.getPosition();
    valueText_.setPosition(trackPos.x + track_.getSize().x + 10.0f, trackPos.y - 8.0f);
}

bool Slider::handleContains(const sf::Vector2i& point) const
{
    return handle_.getGlobalBounds().contains(static_cast<sf::Vector2f>(point));
}

void Slider::setValueFromPosition(float x)
{
    float trackX = track_.getPosition().x;
    float trackWidth = track_.getSize().x;
    
    float t = std::clamp((x - trackX) / trackWidth, 0.0f, 1.0f);
    float newValue = minValue_ + t * (maxValue_ - minValue_);
    
    if (newValue != currentValue_)
    {
        currentValue_ = newValue;
        updateHandlePosition();
        updateValueText();
        
        if (onChangeCallback_)
            onChangeCallback_(currentValue_);
    }
}
