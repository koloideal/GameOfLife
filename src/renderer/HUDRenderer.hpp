#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/System/Clock.hpp>
#include <memory>

class HUDRenderer
{
public:
    HUDRenderer();
    
    bool loadFont(const std::string& fontPath);
    void draw(sf::RenderWindow& window, uint64_t generation, uint32_t aliveCount);
    void updateTheme();
    
private:
    std::unique_ptr<sf::Font> font_;
    std::unique_ptr<sf::Text> generationText_;
    std::unique_ptr<sf::Text> aliveText_;
    std::unique_ptr<sf::Text> fpsText_;
    sf::Clock fpsClock_;
    int frameCount_;
    float currentFPS_;
    
    void updateFPS();
};
