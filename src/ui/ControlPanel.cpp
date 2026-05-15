#include "ControlPanel.hpp"
#include "config/AppConfig.hpp"
#include "config/ThemeConfig.hpp"
#include "io/PatternSerializer.hpp"
#include <sstream>
#include <cmath>

ControlPanel::ControlPanel(float x, float windowHeight, const sf::Font& font,
                           SimulationEngine& engine)
    : x_(x)
    , windowHeight_(windowHeight)
    , font_(font)
    , engine_(engine)
    , collapsed_(false)
    , toggleLabel_(font)
{
    background_.setPosition({x_, 0.0f});
    background_.setSize({AppConfig::SIDEBAR_WIDTH, windowHeight});
    background_.setFillColor(Theme::SidebarBg);
    
    toggleBtn_.setSize({static_cast<float>(AppConfig::TOGGLE_BTN_WIDTH),
                        static_cast<float>(AppConfig::TOGGLE_BTN_HEIGHT)});
    toggleBtn_.setFillColor(Theme::ButtonNormal);
    toggleBtn_.setOutlineThickness(1.f);
    toggleBtn_.setOutlineColor(Theme::ButtonBorder);
    
    toggleLabel_.setCharacterSize(12);
    toggleLabel_.setFillColor(Theme::TextPrimary);
    
    repositionToggle();
    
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
    y += buttonHeight + buttonGap;
    
    auto themeBtn = std::make_unique<ToggleButton>(
        x_ + paddingX, y, buttonWidth, buttonHeight,
        "Theme: Dark", "Theme: Light", font_
    );
    themeBtn->setOnToggle([&](bool on) {
        Theme::toggleTheme();
        background_.setFillColor(Theme::SidebarBg);
        toggleBtn_.setFillColor(Theme::ButtonNormal);
        toggleBtn_.setOutlineColor(Theme::ButtonBorder);
        toggleLabel_.setFillColor(Theme::TextPrimary);
        
        for (auto& widget : widgets_)
        {
            widget->updateTheme();
        }
    });
    themeBtn->setState(false);
    widgets_.push_back(std::move(themeBtn));
    
    const float bottomMargin = 14.0f;
    const float btnH = 38.0f;
    const float gap = 10.0f;
    float loadY = windowHeight_ - bottomMargin - btnH;
    float saveY = loadY - gap - btnH;
    float gridLabelY = saveY - gap - 20.0f;
    
    auto gridLabel = std::make_unique<Label>(
        x_ + paddingX, gridLabelY,
        "Grid: 0x0", 12, font_
    );
    gridDimensionsLabel_ = gridLabel.get();
    widgets_.push_back(std::move(gridLabel));
    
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

void ControlPanel::updateTheme()
{
    background_.setFillColor(Theme::SidebarBg);
    toggleBtn_.setFillColor(Theme::ButtonNormal);
    toggleBtn_.setOutlineColor(Theme::ButtonBorder);
    toggleLabel_.setFillColor(Theme::TextPrimary);

    for (auto& widget : widgets_)
    {
        widget->updateTheme();
    }
}

void ControlPanel::repositionToggle()
{
    float btnX = collapsed_
        ? static_cast<float>(AppConfig::WINDOW_WIDTH) - static_cast<float>(AppConfig::TOGGLE_BTN_WIDTH)
        : x_ - static_cast<float>(AppConfig::TOGGLE_BTN_WIDTH);
    float btnY = (windowHeight_ - static_cast<float>(AppConfig::TOGGLE_BTN_HEIGHT)) / 2.f;
    
    toggleBtn_.setPosition({btnX, btnY});
    toggleBtnBounds_ = sf::FloatRect({btnX, btnY},
                                     {static_cast<float>(AppConfig::TOGGLE_BTN_WIDTH),
                                      static_cast<float>(AppConfig::TOGGLE_BTN_HEIGHT)});
    
    sf::String arrow = collapsed_ ? sf::String(L"<") : sf::String(L">");
    toggleLabel_.setString(arrow);
    
    auto tb = toggleLabel_.getLocalBounds();
    toggleLabel_.setPosition({
        std::floor(btnX + (AppConfig::TOGGLE_BTN_WIDTH - tb.size.x) / 2.f - tb.position.x),
        std::floor(btnY + (AppConfig::TOGGLE_BTN_HEIGHT - tb.size.y) / 2.f - tb.position.y)
    });
}

void ControlPanel::draw(sf::RenderWindow& window)
{
    if (!collapsed_)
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
    
    window.draw(toggleBtn_);
    window.draw(toggleLabel_);
}

void ControlPanel::handleEvent(const sf::Event& event)
{
    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (mb->button == sf::Mouse::Button::Left &&
            toggleBtnBounds_.contains(sf::Vector2f(mb->position)))
        {
            collapsed_ = !collapsed_;
            repositionToggle();
            return;
        }
    }
    
    if (!collapsed_)
    {
        for (auto& widget : widgets_)
        {
            widget->handleEvent(event);
        }
    }
}

bool ControlPanel::containsPoint(sf::Vector2i pos) const
{
    return pos.x >= static_cast<int>(x_);
}

bool ControlPanel::isHoveringAnyWidget(sf::Vector2i mousePos) const
{
    if (collapsed_)
        return false;
    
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

bool ControlPanel::isCollapsed() const
{
    return collapsed_;
}

float ControlPanel::currentWidth() const
{
    return collapsed_ ? 0.f : AppConfig::SIDEBAR_WIDTH;
}
