#include "InfoOverlay.hpp"
#include "config/ThemeConfig.hpp"
#include <cmath>

InfoOverlay::InfoOverlay(const sf::Font& font, unsigned int windowW, unsigned int windowH)
    : visible_(false)
    , titleText_(font)
    , subtitleText_(font)
    , descText_(font)
    , controlsText_(font)
{
    background_.setSize({static_cast<float>(windowW), static_cast<float>(windowH)});
    background_.setFillColor(sf::Color(10, 10, 18, 215));
    
    float yTitle = windowH * 0.06f;
    float ySubtitle = yTitle + 36.f;
    float yDesc = ySubtitle + 28.f;
    
    titleText_.setString(sf::String(L"Игра \"Жизнь\""));
    titleText_.setCharacterSize(28);
    titleText_.setStyle(sf::Text::Bold);
    titleText_.setFillColor(Theme::CellAlive);
    
    auto tb = titleText_.getLocalBounds();
    titleText_.setPosition({
        std::floor((windowW - tb.size.x) / 2.f - tb.position.x),
        std::floor(yTitle)
    });
    
    subtitleText_.setString(sf::String(L"Клеточный автомат Джона Конвея, 1970"));
    subtitleText_.setCharacterSize(14);
    subtitleText_.setFillColor(Theme::TextSecondary);
    
    auto stb = subtitleText_.getLocalBounds();
    subtitleText_.setPosition({
        std::floor((windowW - stb.size.x) / 2.f - stb.position.x),
        std::floor(ySubtitle)
    });
    
    descText_.setString(sf::String(
        L"Поле состоит из клеток, каждая из которых живая или мёртвая.\n"
        L"На каждом шаге симуляции все клетки обновляются одновременно\n"
        L"по следующим правилам:\n\n"
        L"  * Живая клетка с 2 или 3 живыми соседями - выживает\n"
        L"  * Живая клетка с менее чем 2 соседями - умирает от одиночества\n"
        L"  * Живая клетка с более чем 3 соседями - умирает от перенаселения\n"
        L"  * Мёртвая клетка ровно с 3 живыми соседями - оживает\n\n"
        L"Несмотря на простоту, система порождает удивительные структуры:\n"
        L"планеры, осцилляторы, пушки Госпера и устойчивые колонии.\n\n"
        L"* Тороидальный режим (Toroidal) *\n"
        L"В обычном режиме клетки за краем поля считаются мёртвыми.\n"
        L"В тороидальном режиме левый край поля соединён с правым,\n"
        L"а верхний - с нижним. Поле замыкается в форму тора (бублика),\n"
        L"что устраняет граничные эффекты и делает симуляцию бесконечной."
    ));
    descText_.setCharacterSize(14);
    descText_.setFillColor(Theme::TextPrimary);
    
    auto db = descText_.getLocalBounds();
    descText_.setPosition({
        std::floor((windowW - db.size.x) / 2.f - db.position.x),
        std::floor(yDesc)
    });
    
    float yControls = yDesc + db.size.y + 26.f;
    
    controlsText_.setString(sf::String(
        L"* * *  Управление  * * *\n\n"
        L"  Пробел            -  пауза / продолжить симуляцию\n"
        L"  Стрелка вправо    -  один шаг вперёд (только в паузе)\n"
        L"  R                 -  сброс: стоп + очистка поля\n"
        L"  I                 -  открыть / закрыть эту справку\n"
        L"  Escape            -  закрыть справку или выйти из программы\n\n"
        L"  ЛКМ удержание     -  рисовать живые клетки на поле\n"
        L"  Ctrl + ЛКМ        -  стирать клетки (удержание и водить мышью)\n"
        L"  ПКМ удержание     -  перемещать поле (панорамирование)\n"
        L"  Колесо мыши       -  масштаб (приближение / отдаление)\n"
        L"  Кнопка > / <      -  свернуть или развернуть панель управления\n\n"
        L"  Speed             -  скорость: 1-60 поколений в секунду\n"
        L"  Density           -  плотность при случайной генерации\n"
        L"  Toroidal          -  включить тороидальное поле\n\n"
        L"             Нажмите I или Escape, чтобы закрыть"
    ));
    controlsText_.setCharacterSize(13);
    controlsText_.setFillColor(Theme::TextSecondary);
    
    auto cb = controlsText_.getLocalBounds();
    controlsText_.setPosition({
        std::floor((windowW - cb.size.x) / 2.f - cb.position.x),
        std::floor(yControls)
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
    window.draw(subtitleText_);
    window.draw(descText_);
    window.draw(controlsText_);
}
