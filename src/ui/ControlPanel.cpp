#include "ControlPanel.hpp"
#include "config/AppConfig.hpp"
#include "config/ThemeConfig.hpp"
#include "io/PatternSerializer.hpp"
#include <sstream>

ControlPanel::ControlPanel(float x, float windowHeight, const sf::Font& font,
                           SimulationEngine& engine)
    : x_(x)
    , windowHeight_(windowHeight)
    , font_(font)
    , engine_(engine)
{
    background_.setPosition({x_, 0.0f});
    background_.setSize({AppConfig::SIDEBAR_WIDTH, windowHeight});
    background_.setFillColor(Theme::SidebarBg);
    
    const float paddingX = 14.0f;
    const float paddingTop = 18.0f;
    const float buttonHeight = 38.0f;
    const float buttonGap = 10.0f;
    const float sectionGap = 20.0f;
    const float buttonWidth = AppConfig::SIDEBAR_WIDTH - paddingX * 2.0f;
    
    float y = paddingTop;
    
    auto startBtn = std::make_unique<ToggleButton>(
        x_ + paddingX, y, buttonWidth, buttonHeight,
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
    y += buttonHeight + buttonGap;
    
    auto stepBtn = std::make_unique<Button>(
        x_ + paddingX, y, buttonWidth, buttonHeight,
        "Step", font_
    );
    stepBtn->setOnClick([&]() {
        engine_.step();
    });
    widgets_.push_back(std::move(stepBtn));
    y += buttonHeight + buttonGap;
    
    auto resetBtn = std::make_unique<Button>(
        x_ + paddingX, y, buttonWidth, buttonHeight,
        "Reset", font_
    );
    resetBtn->setOnClick([&, this]() {
        engine_.pause();
        engine_.setSpeed(AppConfig::DEFAULT_SPEED);
        engine_.setToroidal(false);
        engine_.clearGrid();
        startPauseButton_->setState(false);
        speedSlider_->setValue(static_cast<float>(AppConfig::DEFAULT_SPEED));
        toroidalButton_->setState(false);
    });
    widgets_.push_back(std::move(resetBtn));
    y += buttonHeight + buttonGap;
    
    auto randomBtn = std::make_unique<Button>(
        x_ + paddingX, y, buttonWidth, buttonHeight,
        "Randomize", font_
    );
    randomBtn->setOnClick([&, this]() {
        engine_.pause();
        engine_.getGrid().randomize(densitySlider_->getValue() / 100.0f);
        startPauseButton_->setState(false);
    });
    widgets_.push_back(std::move(randomBtn));
    y += buttonHeight + sectionGap;
    
    auto speedSlider = std::make_unique<Slider>(
        x_ + paddingX, y, buttonWidth, 40.0f,
        1.0f, 60.0f, static_cast<float>(AppConfig::DEFAULT_SPEED),
        "Speed", font_
    );
    speedSlider->setOnChange([&](float v) {
        engine_.setSpeed(static_cast<int>(v));
    });
    speedSlider_ = speedSlider.get();
    widgets_.push_back(std::move(speedSlider));
    y += 40.0f + buttonGap + 10.0f;
    
    auto densSlider = std::make_unique<Slider>(
        x_ + paddingX, y, buttonWidth, 40.0f,
        1.0f, 100.0f, 15.0f,
        "Density", font_
    );
    densitySlider_ = densSlider.get();
    widgets_.push_back(std::move(densSlider));
    y += 40.0f + buttonGap + 10.0f;
    
    auto toroidalBtn = std::make_unique<ToggleButton>(
        x_ + paddingX, y, buttonWidth, buttonHeight,
        "Toroidal: OFF", "Toroidal: ON", font_
    );
    toroidalBtn->setOnToggle([&](bool on) {
        engine_.setToroidal(on);
    });
    toroidalBtn->setState(true);
    toroidalButton_ = toroidalBtn.get();
    widgets_.push_back(std::move(toroidalBtn));
    y += buttonHeight + sectionGap;
    
    auto gridLabel = std::make_unique<Label>(
        x_ + paddingX, y,
        "Grid: 0x0", 12, font_
    );
    gridDimensionsLabel_ = gridLabel.get();
    widgets_.push_back(std::move(gridLabel));
    
    const float bottomMargin = 14.0f;
    const float btnH = 38.0f;
    const float gap = 10.0f;
    float loadY = windowHeight_ - bottomMargin - btnH;
    float saveY = loadY - gap - btnH;
    
    auto saveBtn = std::make_unique<Button>(
        x_ + paddingX, saveY, buttonWidth, btnH,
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
    
    auto loadBtn = std::make_unique<Button>(
        x_ + paddingX, loadY, buttonWidth, btnH,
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
}

void ControlPanel::draw(sf::RenderWindow& window)
{
    window.draw(background_);
    
    sf::RectangleShape accentLine({1.f, windowHeight_});
    accentLine.setPosition({x_, 0.f});
    accentLine.setFillColor(Theme::AccentLine);
    window.draw(accentLine);
    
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

bool ControlPanel::containsPoint(sf::Vector2i pos) const
{
    return pos.x >= static_cast<int>(x_);
}

bool ControlPanel::isHoveringAnyWidget(sf::Vector2i mousePos) const
{
    for (const auto& widget : widgets_)
    {
        if (widget->containsPoint(mousePos))
            return true;
    }
    return false;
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
