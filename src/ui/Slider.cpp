#include "Slider.hpp"
#include "config/ThemeConfig.hpp"
#include <sstream>
#include <iomanip>
#include <algorithm>

Slider::Slider(float x, float y, float width, float height,
               float minValue, float maxValue, float initialValue,
               const std::string& label, const sf::Font& font)
    : font_(font)
    , labelText_(font)
    , valueText_(font)
    , minValue_(minValue)
    , maxValue_(maxValue)
    , currentValue_(initialValue)
    , isDragging_(false)
{
    labelText_.setString(label);
    labelText_.setCharacterSize(12);
    labelText_.setFillColor(Theme::TextPrimary);
    labelText_.setPosition({x, y});
    
    float trackY = y + 16.0f;
    float trackHeight = 4.0f;
    
    trackBounds_ = sf::FloatRect({x, trackY}, {width - 40.0f, trackHeight});
    track_.setPosition({x, trackY});
    track_.setSize({width - 40.0f, trackHeight});
    track_.setFillColor(Theme::ButtonNormal);
    
    handle_.setSize({12.0f, height});
    handle_.setFillColor(Theme::ButtonHover);
    
    valueText_.setCharacterSize(12);
    valueText_.setFillColor(Theme::TextPrimary);
    
    updateHandlePosition();
    updateValueText();
}

void Slider::draw(sf::RenderWindow& window)
{
    window.draw(labelText_);
    window.draw(track_);
    window.draw(handle_);
    window.draw(valueText_);
}

void Slider::handleEvent(const sf::Event& event)
{
    if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (pressed->button == sf::Mouse::Button::Left)
        {
            sf::Vector2f pos(pressed->position);
            if (handleBounds_.contains(pos) || trackBounds_.contains(pos))
            {
                isDragging_ = true;
                setValueFromPosition(pos.x);
            }
        }
    }
    
    if (const auto* released = event.getIf<sf::Event::MouseButtonReleased>())
    {
        if (released->button == sf::Mouse::Button::Left)
        {
            isDragging_ = false;
        }
    }
    
    if (const auto* moved = event.getIf<sf::Event::MouseMoved>())
    {
        if (isDragging_)
        {
            setValueFromPosition(static_cast<float>(moved->position.x));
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

void Slider::setOnChange(std::function<void(float)> callback)
{
    onChange_ = callback;
}

void Slider::updateHandlePosition()
{
    float t = (currentValue_ - minValue_) / (maxValue_ - minValue_);
    sf::Vector2f trackPos = track_.getPosition();
    sf::Vector2f trackSize = track_.getSize();
    sf::Vector2f handleSize = handle_.getSize();
    
    float handleX = trackPos.x + t * trackSize.x - handleSize.x / 2.0f;
    float handleY = trackPos.y + trackSize.y / 2.0f - handleSize.y / 2.0f;
    
    handle_.setPosition({handleX, handleY});
    handleBounds_ = sf::FloatRect(handle_.getPosition(), handleSize);
}

void Slider::updateValueText()
{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(0) << currentValue_;
    valueText_.setString(oss.str());
    
    sf::Vector2f trackPos = track_.getPosition();
    sf::Vector2f trackSize = track_.getSize();
    valueText_.setPosition({trackPos.x + trackSize.x + 10.0f, trackPos.y - 8.0f});
}

void Slider::setValueFromPosition(float x)
{
    sf::Vector2f trackPos = track_.getPosition();
    sf::Vector2f trackSize = track_.getSize();
    
    float t = std::clamp((x - trackPos.x) / trackSize.x, 0.0f, 1.0f);
    float newValue = minValue_ + t * (maxValue_ - minValue_);
    
    if (newValue != currentValue_)
    {
        currentValue_ = newValue;
        updateHandlePosition();
        updateValueText();
        
        if (onChange_)
            onChange_(currentValue_);
    }
}
