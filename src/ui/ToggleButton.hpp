#pragma once

#include "Button.hpp"

class ToggleButton : public Button
{
public:
    ToggleButton(float x, float y, float width, float height,
                 const std::string& offLabel, const std::string& onLabel,
                 const sf::Font& font);
    
    void draw(sf::RenderWindow& window) override;
    void handleEvent(const sf::Event& event) override;
    void updateTheme() override;
    
    void setOnToggle(std::function<void(bool)> callback);
    void setState(bool on);
    bool getState() const;
    
protected:
    sf::Color getCurrentColor() const;
    
private:
    bool isOn_;
    std::string offLabel_;
    std::string onLabel_;
    std::function<void(bool)> onToggle_;
    
    void updateLabel();
};
