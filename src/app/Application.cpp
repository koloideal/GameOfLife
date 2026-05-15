#include "Application.hpp"
#include "config/AppConfig.hpp"
#include "config/ThemeConfig.hpp"
#include "core/CellState.hpp"
#include <SFML/Window/Keyboard.hpp>

namespace
{
bool isCtrlHeld()
{
    return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl)
        || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RControl);
}
}

Application::Application()
    : panning_(false)
{
    window_ = std::make_unique<sf::RenderWindow>(
        sf::VideoMode({AppConfig::WINDOW_WIDTH, AppConfig::WINDOW_HEIGHT}),
        "Game of Life"
    );
    window_->setFramerateLimit(60);
    
    cursorArrow_ = sf::Cursor::createFromSystem(sf::Cursor::Type::Arrow);
    cursorHand_ = sf::Cursor::createFromSystem(sf::Cursor::Type::Hand);
    cursorMove_ = sf::Cursor::createFromSystem(sf::Cursor::Type::SizeAll);
    
    font_ = std::make_unique<sf::Font>();
    if (!font_->openFromFile("assets/fonts/Roboto-Regular.ttf"))
    {
    }
    
    engine_ = std::make_unique<SimulationEngine>(
        AppConfig::DEFAULT_GRID_W,
        AppConfig::DEFAULT_GRID_H
    );
    engine_->setSpeed(AppConfig::DEFAULT_SPEED);
    engine_->setToroidal(true);
    
    uint32_t viewportWidth = AppConfig::WINDOW_WIDTH - AppConfig::SIDEBAR_WIDTH;
    gridRenderer_ = std::make_unique<GridRenderer>(viewportWidth, AppConfig::WINDOW_HEIGHT);
    
    hudRenderer_ = std::make_unique<HUDRenderer>();
    hudRenderer_->loadFont("assets/fonts/Roboto-Regular.ttf");
    
    controlPanel_ = std::make_unique<ControlPanel>(
        static_cast<float>(viewportWidth),
        static_cast<float>(AppConfig::WINDOW_HEIGHT),
        *font_,
        *engine_
    );
    
    infoOverlay_ = std::make_unique<InfoOverlay>(
        *font_,
        AppConfig::WINDOW_WIDTH,
        AppConfig::WINDOW_HEIGHT
    );
    
    controlPanel_->updateGridDimensionsLabel(
        engine_->getGrid().getWidth(),
        engine_->getGrid().getHeight()
    );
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
    while (const std::optional<sf::Event> event = window_->pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window_->close();
        }
        
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyPressed->code == sf::Keyboard::Key::Escape)
            {
                if (infoOverlay_->isVisible())
                    infoOverlay_->toggle();
                else
                    window_->close();
            }
            else if (keyPressed->code == sf::Keyboard::Key::I)
            {
                infoOverlay_->toggle();
            }
            else if (keyPressed->code == sf::Keyboard::Key::Space)
            {
                if (engine_->isRunning())
                {
                    engine_->pause();
                    controlPanel_->setStartPauseState(false);
                }
                else
                {
                    engine_->start();
                    controlPanel_->setStartPauseState(true);
                }
            }
            else if (keyPressed->code == sf::Keyboard::Key::Right)
            {
                if (!engine_->isRunning())
                {
                    engine_->step();
                }
            }
            else if (keyPressed->code == sf::Keyboard::Key::R)
            {
                engine_->reset();
            }
            else if (keyPressed->code == sf::Keyboard::Key::C)
            {
                engine_->clear();
            }
        }
        
        if (const auto* mb = event->getIf<sf::Event::MouseButtonPressed>())
        {
            if (mb->button == sf::Mouse::Button::Left)
            {
                const CellState state = isCtrlHeld() ? CellState::Dead : CellState::Alive;
                gridRenderer_->beginDraw(mb->position, state, *window_, engine_->getGrid());
            }
            if (mb->button == sf::Mouse::Button::Right)
            {
                gridRenderer_->beginPan(mb->position);
                panning_ = true;
                setCursor(cursorMove_);
            }
        }
        
        if (const auto* mb = event->getIf<sf::Event::MouseButtonReleased>())
        {
            if (mb->button == sf::Mouse::Button::Left)
                gridRenderer_->endDraw();
            if (mb->button == sf::Mouse::Button::Right)
            {
                gridRenderer_->endPan();
                panning_ = false;
                setCursor(cursorArrow_);
            }
        }
        
        if (const auto* mm = event->getIf<sf::Event::MouseMoved>())
        {
            gridRenderer_->continueDraw(mm->position, *window_, engine_->getGrid());
            gridRenderer_->continuePan(mm->position, *window_);
        }
        
        gridRenderer_->handleEvent(*event, engine_->getGrid(), !engine_->isRunning(), *window_);
        controlPanel_->handleEvent(*event);
    }
}

void Application::update()
{
    engine_->update();
    
    float availW = static_cast<float>(AppConfig::WINDOW_WIDTH) - controlPanel_->currentWidth();
    gridRenderer_->setAvailableWidth(availW);
    
    if (!panning_ && !controlPanel_->isCollapsed())
    {
        auto mpos = sf::Mouse::getPosition(*window_);
        if (controlPanel_->isHoveringAnyWidget(mpos))
            setCursor(cursorHand_);
        else
            setCursor(cursorArrow_);
    }
    else if (!panning_ && controlPanel_->isCollapsed())
    {
        setCursor(cursorArrow_);
    }
}

void Application::render()
{
    window_->clear(Theme::Background);
    
    gridRenderer_->draw(*window_, engine_->getGrid());
    hudRenderer_->draw(*window_, engine_->getGeneration(), engine_->getAliveCount());
    controlPanel_->draw(*window_);
    
    if (infoOverlay_->isVisible())
        infoOverlay_->draw(*window_);
    
    window_->display();
}

void Application::setCursor(const std::optional<sf::Cursor>& cursor)
{
    if (cursor.has_value())
        window_->setMouseCursor(*cursor);
}
