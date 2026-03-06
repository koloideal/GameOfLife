#include "ControlPanel.hpp"
#include "config/AppConfig.hpp"
#include "config/ThemeConfig.hpp"
#include "io/PatternSerializer.hpp"
#include <sstream>

ControlPanel::ControlPanel(float x, float windowHeight, const sf::Font& font,
                           SimulationEngine& engine)
    : x_(x)
    , font_(font)
    , engine_(engine)
{
    background_.setPosition({x_, 0.0f});
    background_.setSize({AppConfig::SIDEBAR_WIDTH, windowHeight});
    background_.setFillColor(Theme::SidebarBg);
    
    float y = 20.0f;
    const float buttonWidth = AppConfig::SIDEBAR_WIDTH - 20.0f;
    const float buttonHeight = 36.0f;
    const float padding = 8.0f;
    
    auto startBtn = std::make_unique<ToggleButton>(
        x_ + 10.0f, y, buttonWidth, buttonHeight,
        "Start", "Pause", font_
    );
    startBtn->setOnToggle([&](bool on) {
        if (on)
            engine_.start();
        else
            engine_.pause();
    });
    startPauseButton_ = startBtn.get();
    widgets_.push_back(std::move(startBtn));
    y += buttonHeight + padding;
    
    auto stepBtn = std::make_unique<Button>(
        x_ + 10.0f, y, buttonWidth, buttonHeight,
        "Step", font_
    );
    stepBtn->setOnClick([&]() {
        engine_.step();
    });
    widgets_.push_back(std::move(stepBtn));
    y += buttonHeight + padding;
    
    auto resetBtn = std::make_unique<Button>(
        x_ + 10.0f, y, buttonWidth, buttonHeight,
        "Reset", font_
    );
    resetBtn->setOnClick([&]() {
        engine_.reset();
    });
    widgets_.push_back(std::move(resetBtn));
    y += buttonHeight + padding;
    
    auto clearBtn = std::make_unique<Button>(
        x_ + 10.0f, y, buttonWidth, buttonHeight,
        "Clear", font_
    );
    clearBtn->setOnClick([&]() {
        engine_.clear();
    });
    widgets_.push_back(std::move(clearBtn));
    y += buttonHeight + padding;
    
    auto randomBtn = std::make_unique<Button>(
        x_ + 10.0f, y, buttonWidth, buttonHeight,
        "Randomize", font_
    );
    randomBtn->setOnClick([&, this]() {
        engine_.getGrid().randomize(densitySlider_->getValue() / 100.0f);
    });
    widgets_.push_back(std::move(randomBtn));
    y += buttonHeight + padding + 10.0f;
    
    auto speedSlider = std::make_unique<Slider>(
        x_ + 10.0f, y, buttonWidth, 24.0f,
        1.0f, 60.0f, static_cast<float>(AppConfig::DEFAULT_SPEED),
        "Speed", font_
    );
    speedSlider->setOnChange([&](float v) {
        engine_.setSpeed(static_cast<int>(v));
    });
    speedSlider_ = speedSlider.get();
    widgets_.push_back(std::move(speedSlider));
    y += 24.0f + padding + 16.0f;
    
    auto densSlider = std::make_unique<Slider>(
        x_ + 10.0f, y, buttonWidth, 24.0f,
        1.0f, 100.0f, 30.0f,
        "Density", font_
    );
    densitySlider_ = densSlider.get();
    widgets_.push_back(std::move(densSlider));
    y += 24.0f + padding + 16.0f;
    
    auto toroidalBtn = std::make_unique<ToggleButton>(
        x_ + 10.0f, y, buttonWidth, buttonHeight,
        "Toroidal: OFF", "Toroidal: ON", font_
    );
    toroidalBtn->setOnToggle([&](bool on) {
        engine_.setToroidal(on);
    });
    toroidalBtn->setState(true);
    widgets_.push_back(std::move(toroidalBtn));
    y += buttonHeight + padding + 10.0f;
    
    auto saveBtn = std::make_unique<Button>(
        x_ + 10.0f, y, buttonWidth, buttonHeight,
        "Save Pattern", font_
    );
    saveBtn->setOnClick([&]() {
        std::string path = PatternSerializer::saveFileDialog();
        if (!path.empty())
        {
            PatternSerializer::saveToFile(engine_.getGrid(), path);
        }
    });
    widgets_.push_back(std::move(saveBtn));
    y += buttonHeight + padding;
    
    auto loadBtn = std::make_unique<Button>(
        x_ + 10.0f, y, buttonWidth, buttonHeight,
        "Load Pattern", font_
    );
    loadBtn->setOnClick([&, this]() {
        std::string path = PatternSerializer::openFileDialog();
        if (!path.empty())
        {
            auto grid = PatternSerializer::loadFromFile(path);
            if (grid.has_value())
            {
                engine_.getGrid() = *grid;
                updateGridDimensionsLabel(grid->getWidth(), grid->getHeight());
            }
        }
    });
    widgets_.push_back(std::move(loadBtn));
    y += buttonHeight + padding + 10.0f;
    
    auto gridLabel = std::make_unique<Label>(
        x_ + 10.0f, y,
        "Grid: 0x0", 12, font_
    );
    gridDimensionsLabel_ = gridLabel.get();
    widgets_.push_back(std::move(gridLabel));
}

void ControlPanel::draw(sf::RenderWindow& window)
{
    window.draw(background_);
    
    for (auto& widget : widgets_)
    {
        widget->draw(window);
    }
}

void ControlPanel::handleEvent(const sf::Event& event)
{
    for (auto& widget : widgets_)
    {
        widget->handleEvent(event);
    }
}

void ControlPanel::updateGridDimensionsLabel(uint32_t width, uint32_t height)
{
    std::ostringstream oss;
    oss << "Grid: " << width << "x" << height;
    gridDimensionsLabel_->setText(oss.str());
}

void ControlPanel::setStartPauseState(bool isRunning)
{
    startPauseButton_->setState(isRunning);
}
