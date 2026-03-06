#include "HUDRenderer.hpp"
#include "config/ThemeConfig.hpp"
#include <sstream>
#include <iomanip>

HUDRenderer::HUDRenderer()
    : font_(std::make_unique<sf::Font>())
    , frameCount_(0)
    , currentFPS_(0.0f)
{
}

bool HUDRenderer::loadFont(const std::string& fontPath)
{
    if (!font_->openFromFile(fontPath))
    {
        return false;
    }
    
    text_ = std::make_unique<sf::Text>(*font_);
    text_->setCharacterSize(14);
    text_->setFillColor(Theme::TextPrimary);
    text_->setPosition({10.0f, 10.0f});
    
    return true;
}

void HUDRenderer::draw(sf::RenderWindow& window, uint64_t generation, uint32_t aliveCount)
{
    if (!text_)
        return;
    
    updateFPS();
    
    std::ostringstream oss;
    oss << "Generation: " << generation 
        << "  Alive: " << aliveCount 
        << "  FPS: " << static_cast<int>(currentFPS_);
    
    text_->setString(oss.str());
    window.draw(*text_);
}

void HUDRenderer::updateFPS()
{
    ++frameCount_;
    
    if (fpsClock_.getElapsedTime().asSeconds() >= 1.0f)
    {
        currentFPS_ = static_cast<float>(frameCount_) / fpsClock_.getElapsedTime().asSeconds();
        frameCount_ = 0;
        fpsClock_.restart();
    }
}
