#include "HUDRenderer.hpp"
#include "config/ThemeConfig.hpp"
#include <sstream>
#include <iomanip>
#include <cmath>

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
    
    generationText_ = std::make_unique<sf::Text>(*font_);
    generationText_->setCharacterSize(13);
    generationText_->setFillColor(Theme::TextPrimary);
    generationText_->setPosition({std::floor(10.f), std::floor(8.f)});
    
    aliveText_ = std::make_unique<sf::Text>(*font_);
    aliveText_->setCharacterSize(13);
    aliveText_->setFillColor(Theme::TextPrimary);
    aliveText_->setPosition({std::floor(10.f), std::floor(26.f)});
    
    fpsText_ = std::make_unique<sf::Text>(*font_);
    fpsText_->setCharacterSize(13);
    fpsText_->setFillColor(Theme::TextPrimary);
    fpsText_->setPosition({std::floor(10.f), std::floor(44.f)});
    
    return true;
}

void HUDRenderer::updateTheme()
{
    if (!generationText_ || !aliveText_ || !fpsText_)
        return;

    const sf::Color color = Theme::TextPrimary;
    generationText_->setFillColor(color);
    aliveText_->setFillColor(color);
    fpsText_->setFillColor(color);
}

void HUDRenderer::draw(sf::RenderWindow& window, uint64_t generation, uint32_t aliveCount)
{
    if (!generationText_ || !aliveText_ || !fpsText_)
        return;

    updateTheme();
    updateFPS();
    
    std::ostringstream genOss;
    genOss << "Generation: " << generation;
    generationText_->setString(genOss.str());
    
    std::ostringstream aliveOss;
    aliveOss << "Alive: " << aliveCount;
    aliveText_->setString(aliveOss.str());
    
    std::ostringstream fpsOss;
    fpsOss << "FPS: " << static_cast<int>(currentFPS_);
    fpsText_->setString(fpsOss.str());
    
    window.draw(*generationText_);
    window.draw(*aliveText_);
    window.draw(*fpsText_);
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
