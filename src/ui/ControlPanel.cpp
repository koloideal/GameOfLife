#include "ControlPanel.hpp"
#include "config/ThemeConfig.hpp"

ControlPanel::ControlPanel(const sf::Vector2f& position, const sf::Vector2f& size, const sf::Font& font)
    : font_(font)
{
    background_.setPosition(position);
    background_.setSize(size);
    background_.setFillColor(Theme::SidebarBg);
    
    float x = position.x + 10.0f;
    float y = position.y + 20.0f;
    float buttonWidth = size.x - 20.0f;
    float buttonHeight = 35.0f;
    float spacing = 10.0f;
    
    startPauseButton_ = std::make_unique<ToggleButton>(
        sf::Vector2f(x, y), sf::Vector2f(buttonWidth, buttonHeight),
        "Start", "Pause", font
    );
    widgets_.push_back(startPauseButton_.get());
    y += buttonHeight + spacing;
    
    stepButton_ = std::make_unique<Button>(
        sf::Vector2f(x, y), sf::Vector2f(buttonWidth, buttonHeight),
        "Step", font
    );
    widgets_.push_back(stepButton_.get());
    y += buttonHeight + spacing;
    
    resetButton_ = std::make_unique<Button>(
        sf::Vector2f(x, y), sf::Vector2f(buttonWidth, buttonHeight),
        "Reset", font
    );
    widgets_.push_back(resetButton_.get());
    y += buttonHeight + spacing;
    
    clearButton_ = std::make_unique<Button>(
        sf::Vector2f(x, y), sf::Vector2f(buttonWidth, buttonHeight),
        "Clear", font
    );
    widgets_.push_back(clearButton_.get());
    y += buttonHeight + spacing;
    
    randomizeButton_ = std::make_unique<Button>(
        sf::Vector2f(x, y), sf::Vector2f(buttonWidth, buttonHeight),
        "Randomize", font
    );
    widgets_.push_back(randomizeButton_.get());
    y += buttonHeight + spacing * 2;
}

    speedSlider_ = std::make_unique<Slider>(
        sf::Vector2f(x, y), buttonWidth - 40.0f,
        "Speed (gen/s):", 1.0f, 60.0f, font
    );
    widgets_.push_back(speedSlider_.get());
    y += 50.0f;
    
    densitySlider_ = std::make_unique<Slider>(
        sf::Vector2f(x, y), buttonWidth - 40.0f,
        "Density (%):", 1.0f, 100.0f, font
    );
    densitySlider_->setValue(30.0f);
    widgets_.push_back(densitySlider_.get());
    y += 50.0f;
    
    toroidalButton_ = std::make_unique<ToggleButton>(
        sf::Vector2f(x, y), sf::Vector2f(buttonWidth, buttonHeight),
        "Toroidal: OFF", "Toroidal: ON", font
    );
    toroidalButton_->setState(true);
    widgets_.push_back(toroidalButton_.get());
    y += buttonHeight + spacing * 2;
    
    saveButton_ = std::make_unique<Button>(
        sf::Vector2f(x, y), sf::Vector2f(buttonWidth, buttonHeight),
        "Save Pattern", font
    );
    widgets_.push_back(saveButton_.get());
    y += buttonHeight + spacing;
    
    loadButton_ = std::make_unique<Button>(
        sf::Vector2f(x, y), sf::Vector2f(buttonWidth, buttonHeight),
        "Load Pattern", font
    );
    widgets_.push_back(loadButton_.get());
    y += buttonHeight + spacing * 2;
    
    gridDimensionsLabel_ = std::make_unique<Label>(
        sf::Vector2f(x, y), "Grid: 0x0", font
    );
    widgets_.push_back(gridDimensionsLabel_.get());
}

void ControlPanel::draw(sf::RenderWindow& window)
{
    if (!visible_)
        return;
    
    window.draw(background_);
    
    for (auto* widget : widgets_)
    {
        widget->draw(window);
    }
}

void ControlPanel::handleEvent(const sf::Event& event)
{
    if (!visible_)
        return;
    
    for (auto* widget : widgets_)
    {
        widget->handleEvent(event);
    }
}

void ControlPanel::setStartPauseCallback(std::function<void(bool)> callback)
{
    startPauseButton_->setToggleCallback(callback);
}

void ControlPanel::setStepCallback(std::function<void()> callback)
{
    stepButton_->setCallback(callback);
}

void ControlPanel::setResetCallback(std::function<void()> callback)
{
    resetButton_->setCallback(callback);
}

void ControlPanel::setClearCallback(std::function<void()> callback)
{
    clearButton_->setCallback(callback);
}

void ControlPanel::setRandomizeCallback(std::function<void()> callback)
{
    randomizeButton_->setCallback(callback);
}

void ControlPanel::setSaveCallback(std::function<void()> callback)
{
    saveButton_->setCallback(callback);
}

void ControlPanel::setLoadCallback(std::function<void()> callback)
{
    loadButton_->setCallback(callback);
}

void ControlPanel::setSpeedChangeCallback(std::function<void(float)> callback)
{
    speedSlider_->setOnChangeCallback(callback);
}

void ControlPanel::setDensityChangeCallback(std::function<void(float)> callback)
{
    densitySlider_->setOnChangeCallback(callback);
}

void ControlPanel::setToroidalCallback(std::function<void(bool)> callback)
{
    toroidalButton_->setToggleCallback(callback);
}

void ControlPanel::setGridDimensionsText(const std::string& text)
{
    gridDimensionsLabel_->setText(text);
}

void ControlPanel::setStartPauseState(bool isRunning)
{
    startPauseButton_->setState(isRunning);
}
