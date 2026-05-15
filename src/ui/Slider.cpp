#include "Slider.hpp"
#include "config/ThemeConfig.hpp"
#include <cmath>
#include <algorithm>

Slider::Slider(float x, float y, float width, float height,
               float minValue, float maxValue, float initialValue,
               const std::string& label, const sf::Font& font)
    : x_(x)
    , y_(y)
    , width_(width)
    , font_(font)
    , labelText_(font)
    , valueText_(font)
    , minValue_(minValue)
    , maxValue_(maxValue)
    , currentValue_(initialValue)
    , dragging_(false)
{
    labelText_.setString(label);
    labelText_.setCharacterSize(13);
    labelText_.setFillColor(Theme::TextPrimary);
    labelText_.setPosition({x_, y_});
    
    valueText_.setCharacterSize(13);
    valueText_.setFillColor(Theme::TextSecondary);
    
    track_.setPosition({x_, y_ + 20.f});
    track_.setSize({width_, 4.f});
    track_.setFillColor(Theme::SliderTrack);
    
    thumb_.setRadius(7.f);
    thumb_.setFillColor(Theme::ButtonHover);
    
    updateThumbPosition();
    updateValueText();
}

void Slider::draw(sf::RenderWindow& window)
{
    window.draw(labelText_);
    window.draw(valueText_);
    window.draw(track_);
    window.draw(thumb_);
}

void Slider::handleEvent(const sf::Event& event)
{
    if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (pressed->button == sf::Mouse::Button::Left)
        {
            sf::Vector2f thumbCenter = thumb_.getPosition() + sf::Vector2f{7.f, 7.f};
            sf::Vector2f mousePos(static_cast<float>(pressed->position.x), 
                                  static_cast<float>(pressed->position.y));
            float dist = std::sqrt(std::pow(mousePos.x - thumbCenter.x, 2.f) + 
                                   std::pow(mousePos.y - thumbCenter.y, 2.f));
            if (dist <= 14.f)
            {
                dragging_ = true;
                thumb_.setFillColor(Theme::ButtonActive);
            }
        }
    }
    
    if (const auto* released = event.getIf<sf::Event::MouseButtonReleased>())
    {
        if (released->button == sf::Mouse::Button::Left)
        {
            dragging_ = false;
            thumb_.setFillColor(Theme::ButtonHover);
        }
    }
    
    if (const auto* moved = event.getIf<sf::Event::MouseMoved>())
    {
        if (dragging_)
        {
            float rel = (static_cast<float>(moved->position.x) - x_) / width_;
            rel = std::clamp(rel, 0.f, 1.f);
            currentValue_ = minValue_ + rel * (maxValue_ - minValue_);
            updateThumbPosition();
            updateValueText();
            if (onChange_)
                onChange_(currentValue_);
        }
    }
}

void Slider::setValue(float value)
{
    currentValue_ = std::clamp(value, minValue_, maxValue_);
    updateThumbPosition();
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

void Slider::updateThumbPosition()
{
    float t = (currentValue_ - minValue_) / (maxValue_ - minValue_);
    float thumbX = x_ + t * width_ - 7.f;
    float thumbY = y_ + 20.f + 2.f - 7.f;
    thumb_.setPosition({thumbX, thumbY});
}

void Slider::updateValueText()
{
    valueText_.setString(std::to_string(static_cast<int>(currentValue_)));
    sf::FloatRect valueBounds = valueText_.getLocalBounds();
    valueText_.setPosition({std::floor(x_ + width_ - valueBounds.size.x), y_});
}

void Slider::updateTheme()
{
    labelText_.setFillColor(Theme::TextPrimary);
    valueText_.setFillColor(Theme::TextSecondary);
    track_.setFillColor(Theme::SliderTrack);
    thumb_.setFillColor(dragging_ ? Theme::ButtonActive : Theme::ButtonHover);
}
