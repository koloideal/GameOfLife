#pragma once

#include "Button.hpp"

class ToggleButton : public Button
{
public:
    ToggleButton(const sf::Vector2f& position, const sf::Vector2f& size, 
                 const std::string& labelOff, const std::string& labelOn, 
                 const sf::Font& font);
    
    void handleEvent(const sf::Event& event) override;
    
    void setToggleCallback(std::function<void(bool)> callback);
    void setState(bool on);
    bool getState() const;
    
private:
    bool isOn_;
    std::string labelOff_;
    std::string labelOn_;
    std::function<void(bool)> toggleCallback_;
    
    void updateLabel();
};
