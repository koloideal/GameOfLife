#include "Application.hpp"
#include "config/AppConfig.hpp"
#include "config/ThemeConfig.hpp"
#include "io/PatternSerializer.hpp"
#include <sstream>

Application::Application()
    : currentDensity_(0.3f)
{
    window_ = std::make_unique<sf::RenderWindow>(
        sf::VideoMode({AppConfig::WINDOW_WIDTH, AppConfig::WINDOW_HEIGHT}),
        "Game of Life"
    );
    window_->setFramerateLimit(60);
    
    font_ = std::make_unique<sf::Font>();
    if (!font_->openFromFile("assets/fonts/Roboto-Regular.ttf"))
    {
    }
    
    engine_ = std::make_unique<SimulationEngine>(
        AppConfig::DEFAULT_GRID_W,
        AppConfig::DEFAULT_GRID_H
    );
    engine_->getGrid().randomize(currentDensity_);
    engine_->setSpeed(AppConfig::DEFAULT_SPEED);
    
    uint32_t viewportWidth = AppConfig::WINDOW_WIDTH - AppConfig::SIDEBAR_WIDTH;
    gridRenderer_ = std::make_unique<GridRenderer>(viewportWidth, AppConfig::WINDOW_HEIGHT);
    
    hudRenderer_ = std::make_unique<HUDRenderer>();
    hudRenderer_->loadFont("assets/fonts/Roboto-Regular.ttf");
    
    controlPanel_ = std::make_unique<ControlPanel>(
        sf::Vector2f(static_cast<float>(viewportWidth), 0.0f),
        sf::Vector2f(static_cast<float>(AppConfig::SIDEBAR_WIDTH), 
                     static_cast<float>(AppConfig::WINDOW_HEIGHT)),
        *font_
    );
    
    setupCallbacks();
    updateGridDimensionsLabel();
}

void Application::run()
{
    while (window_->isOpen())
    {
        processEvents();
        update();
        render();
    }
}

void Application::processEvents()
{
    while (std::optional event = window_->pollEvent())
    {
        if (const auto* closed = event->getIf<sf::Event::Closed>())
        {
            window_->close();
        }
        
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyPressed->code == sf::Keyboard::Key::Escape)
            {
                window_->close();
            }
            else if (keyPressed->code == sf::Keyboard::Key::Space)
            {
                if (engine_->isRunning())
                {
                    handleStartPause(false);
                }
                else
                {
                    handleStartPause(true);
                }
            }
            else if (keyPressed->code == sf::Keyboard::Key::Right)
            {
                if (!engine_->isRunning())
                {
                    handleStep();
                }
            }
            else if (keyPressed->code == sf::Keyboard::Key::R)
            {
                handleReset();
            }
            else if (keyPressed->code == sf::Keyboard::Key::C)
            {
                handleClear();
            }
        }
        
        gridRenderer_->handleEvent(*event, engine_->getGrid(), !engine_->isRunning());
        controlPanel_->handleEvent(*event);
    }
}

void Application::update()
{
    engine_->update();
}

void Application::render()
{
    window_->clear(Theme::Background);
    
    gridRenderer_->draw(*window_, engine_->getGrid());
    hudRenderer_->draw(*window_, engine_->getGeneration(), engine_->getAliveCount());
    controlPanel_->draw(*window_);
    
    window_->display();
}

void Application::setupCallbacks()
{
    controlPanel_->setStartPauseCallback([this](bool isRunning) {
        handleStartPause(isRunning);
    });
    
    controlPanel_->setStepCallback([this]() {
        handleStep();
    });
    
    controlPanel_->setResetCallback([this]() {
        handleReset();
    });
    
    controlPanel_->setClearCallback([this]() {
        handleClear();
    });
    
    controlPanel_->setRandomizeCallback([this]() {
        handleRandomize();
    });
    
    controlPanel_->setSaveCallback([this]() {
        handleSave();
    });
    
    controlPanel_->setLoadCallback([this]() {
        handleLoad();
    });
    
    controlPanel_->setSpeedChangeCallback([this](float speed) {
        handleSpeedChange(speed);
    });
    
    controlPanel_->setDensityChangeCallback([this](float density) {
        handleDensityChange(density);
    });
    
    controlPanel_->setToroidalCallback([this](bool toroidal) {
        handleToroidalChange(toroidal);
    });
}

void Application::updateGridDimensionsLabel()
{
    std::ostringstream oss;
    oss << "Grid: " << engine_->getGrid().getWidth() << "x" << engine_->getGrid().getHeight();
    controlPanel_->setGridDimensionsText(oss.str());
}

void Application::handleStartPause(bool isRunning)
{
    if (isRunning)
    {
        engine_->start();
    }
    else
    {
        engine_->pause();
    }
    controlPanel_->setStartPauseState(isRunning);
}

void Application::handleStep()
{
    engine_->step();
}

void Application::handleReset()
{
    engine_->reset();
}

void Application::handleClear()
{
    engine_->clear();
}

void Application::handleRandomize()
{
    engine_->getGrid().randomize(currentDensity_);
}

void Application::handleSave()
{
    std::string path = PatternSerializer::saveFileDialog();
    if (!path.empty())
    {
        PatternSerializer::saveToFile(engine_->getGrid(), path);
    }
}

void Application::handleLoad()
{
    std::string path = PatternSerializer::openFileDialog();
    if (!path.empty())
    {
        auto grid = PatternSerializer::loadFromFile(path);
        if (grid.has_value())
        {
            engine_->getGrid() = *grid;
            updateGridDimensionsLabel();
        }
    }
}

void Application::handleSpeedChange(float speed)
{
    engine_->setSpeed(static_cast<int>(speed));
}

void Application::handleDensityChange(float density)
{
    currentDensity_ = density / 100.0f;
}

void Application::handleToroidalChange(bool toroidal)
{
    engine_->setToroidal(toroidal);
}
