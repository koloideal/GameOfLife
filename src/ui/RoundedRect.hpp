#pragma once

#include <SFML/Graphics.hpp>
#include <cmath>

inline sf::VertexArray makeRoundedRect(float x, float y, float width, float height,
                                        float radius, sf::Color fillColor, unsigned int pointCount = 8)
{
    sf::VertexArray va(sf::PrimitiveType::TriangleFan);
    
    float cx = x + width / 2.f;
    float cy = y + height / 2.f;
    va.append({{cx, cy}, fillColor});
    
    const float pi = 3.14159265f;
    
    struct Corner { float ox, oy, startAngle; };
    Corner corners[4] = {
        {x + radius,         y + radius,          pi},
        {x + width - radius, y + radius,          3*pi/2},
        {x + width - radius, y + height - radius, 0},
        {x + radius,         y + height - radius, pi/2},
    };
    
    for (const auto& c : corners)
    {
        for (unsigned i = 0; i <= pointCount; ++i)
        {
            float angle = c.startAngle + (pi / 2.f) * i / pointCount;
            float px = c.ox + radius * std::cos(angle);
            float py = c.oy + radius * std::sin(angle);
            va.append({{px, py}, fillColor});
        }
    }
    
    va.append(va[1]);
    
    return va;
}
