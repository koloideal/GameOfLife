#include "InfoOverlay.hpp"
#include "config/ThemeConfig.hpp"
#include <cmath>

InfoOverlay::InfoOverlay(const sf::Font& font, unsigned int windowW, unsigned int windowH)
    : visible_(false)
    , titleText_(font)
    , descText_(font)
    , controlsText_(font)
{
    background_.setSize({static_cast<float>(windowW), static_cast<float>(windowH)});
    background_.setFillColor(sf::Color(10, 10, 18, 215));
    
    titleText_.setString(sf::String(L"Симулятор \"Игра Жизнь\""));
    titleText_.setCharacterSize(32);
    titleText_.setStyle(sf::Text::Bold);
    titleText_.setFillColor(Theme::CellAlive);
    
    float titleY = windowH * 0.07f;
    auto tb = titleText_.getLocalBounds();
    titleText_.setPosition({
        std::floor((windowW - tb.size.x) / 2.f - tb.position.x),
        std::floor(titleY)
    });
    
    descText_.setString(sf::String(
        L"Клеточный автомат, созданный британским математиком\n"
        L"Джоном Хортоном Конвеем в 1970 году.\n\n"
        L"Поле состоит из клеток — живых или мёртвых.\n"
        L"Каждое поколение все клетки обновляются одновременно\n"
        L"по четырём правилам:\n\n"
        L"  - Живая клетка с 2 или 3 соседями выживает\n"
        L"  - Живая клетка менее чем с 2 соседями умирает от одиночества\n"
        L"  - Живая клетка более чем с 3 соседями умирает от перенаселения\n"
        L"  - Мёртвая клетка ровно с 3 живыми соседями оживает\n\n"
        L"Несмотря на простоту правил, система порождает сложные\n"
        L"структуры: планеры, осцилляторы, пушки и целые экосистемы."
    ));
    descText_.setCharacterSize(15);
    descText_.setFillColor(Theme::TextPrimary);
    
    float descY = windowH * 0.07f + 48.f;
    auto db = descText_.getLocalBounds();
    descText_.setPosition({
        std::floor((windowW - db.size.x) / 2.f - db.position.x),
        std::floor(descY)
    });
    
    controlsText_.setString(sf::String(
        L"----------  Управление  ----------\n\n"
        L"  Пробел          -  пауза / возобновить симуляцию\n"
        L"  Стрелка вправо  -  один шаг (в режиме паузы)\n"
        L"  R               -  сброс: остановить и очистить поле\n"
        L"  I               -  открыть / закрыть эту справку\n"
        L"  Escape          -  закрыть справку / выйти\n\n"
        L"  ЛКМ (клик/drag)  -  нарисовать живые клетки\n"
        L"  ПКМ (drag)       -  перемещать поле\n"
        L"  Колесо мыши      -  масштаб\n\n"
        L"  Speed    -  скорость симуляции (1-60 пок./с)\n"
        L"  Density  -  плотность случайного заполнения\n"
        L"  Toroidal -  тороидальное поле (края замкнуты)\n\n"
        L"        Нажмите I или Escape, чтобы закрыть"
    ));
    controlsText_.setCharacterSize(14);
    controlsText_.setFillColor(Theme::TextSecondary);
    
    float controlsY = descY + db.size.y + 28.f;
    auto cb = controlsText_.getLocalBounds();
    controlsText_.setPosition({
        std::floor((windowW - cb.size.x) / 2.f - cb.position.x),
        std::floor(controlsY)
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
    window.draw(descText_);
    window.draw(controlsText_);
}
