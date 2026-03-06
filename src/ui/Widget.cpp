#include "Widget.hpp"

void Widget::setVisible(bool visible)
{
    visible_ = visible;
}

bool Widget::isVisible() const
{
    return visible_;
}
