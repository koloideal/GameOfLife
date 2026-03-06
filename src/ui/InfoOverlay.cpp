#include "InfoOverlay.hpp"
#include "config/ThemeConfig.hpp"
#include <cmath>

InfoOverlay::InfoOverlay(const sf::Font& font, unsigned int windowW, unsigned int windowH)
    : visible_(false)
    , titleText_(font)
    , bodyText_(font)
{
    background_.setSize({static_cast<float>(windowW), static_cast<float>(windowH)});
    background_.setFillColor(sf::Color(10, 10, 18, 215));
    
    titleText_.setString(sf::String(L"Игра «Жизнь»"));
    titleText_.setCharacterSize(32);
    titleText_.setStyle(sf::Text::Bold);
    titleText_.setFillColor(Theme::CellAlive);
    
    sf::FloatRect tb = titleText_.getLocalBounds();
    titleText_.setPosition({
        std::floor((windowW - tb.size.x) / 2.f - tb.position.x),
        std::floor(windowH * 0.18f)
    });
    
    bodyText_.setString(sf::String(
        L"Клеточный автомат, придуманный математиком Джоном Конвеем в 1970 году.\n\n"
        L"Поле состоит из клеток, каждая из которых живая или мёртвая.\n"
        L"На каждом шаге применяются четыре правила:\n\n"
        L"  • Живая клетка с 2 или 3 соседями выживает.\n"
        L"  • Живая клетка с менее чем 2 или более чем 3 соседями умирает.\n"
        L"  • Мёртвая клетка ровно с 3 живыми соседями оживает.\n"
        L"  • Все остальные мёртвые клетки остаются мёртвыми.\n\n"
        L"Управление:\n"
        L"  Пробел — пауза / старт       R — сброс\n"
        L"  → — шаг вперёд               I — эта справка\n"
        L"  ЛКМ — нарисовать клетку      ПКМ — переместить поле\n"
        L"  Колесо мыши — масштаб\n\n"
        L"Нажмите I или Escape, чтобы закрыть."
    ));
    bodyText_.setCharacterSize(16);
    bodyText_.setFillColor(Theme::TextPrimary);
    
    sf::FloatRect bb = bodyText_.getLocalBounds();
    bodyText_.setPosition({
        std::floor((windowW - bb.size.x) / 2.f - bb.position.x),
        std::floor(windowH * 0.18f + 32.f + 40.f)
    });
}

void InfoOverlay::toggle()
{
    visible_ = !visible_;
}

bool InfoOverlay::isVisible() const
{
    return visible_;
}

void InfoOverlay::draw(sf::RenderWindow& window) const
{
    if (!visible_)
        return;
    
    window.draw(background_);
    window.draw(titleText_);
    window.draw(bodyText_);
}
