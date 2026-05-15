#pragma once

#include <SFML/Graphics/Color.hpp>

namespace Theme
{
    inline sf::Color Background    = {15,  15,  20};
    inline sf::Color CellAlive     = {100, 220, 140};
    inline sf::Color CellDead      = {25,  25,  32};
    inline sf::Color GridLine      = {38,  38,  50};
    inline sf::Color SidebarBg     = {20,  20,  30};
    inline sf::Color SidebarBorder = {50,  50,  75};
    inline sf::Color ButtonNormal  = {40,  42,  60};
    inline sf::Color ButtonHover   = {60,  63,  90};
    inline sf::Color ButtonActive  = {85,  90, 140};
    inline sf::Color ButtonBorder  = {70,  73, 110};
    inline sf::Color ToggleOn      = {50,  110,  80};
    inline sf::Color ToggleOnHover = {60,  135,  95};
    inline sf::Color TextPrimary   = {225, 225, 235};
    inline sf::Color TextSecondary = {150, 150, 175};
    inline sf::Color SliderTrack   = {50,  50,  72};
    inline sf::Color AccentLine    = {70,  73, 110};
    
    namespace Dark
    {
        const sf::Color Background    = {15,  15,  20};
        const sf::Color CellAlive     = {100, 220, 140};
        const sf::Color CellDead      = {25,  25,  32};
        const sf::Color GridLine      = {38,  38,  50};
        const sf::Color SidebarBg     = {20,  20,  30};
        const sf::Color SidebarBorder = {50,  50,  75};
        const sf::Color ButtonNormal  = {40,  42,  60};
        const sf::Color ButtonHover   = {60,  63,  90};
        const sf::Color ButtonActive  = {85,  90, 140};
        const sf::Color ButtonBorder  = {70,  73, 110};
        const sf::Color ToggleOn      = {50,  110,  80};
        const sf::Color ToggleOnHover = {60,  135,  95};
        const sf::Color TextPrimary   = {225, 225, 235};
        const sf::Color TextSecondary = {150, 150, 175};
        const sf::Color SliderTrack   = {50,  50,  72};
        const sf::Color AccentLine    = {70,  73, 110};
    }
    
    namespace Light
    {
        const sf::Color Background    = {240, 240, 245};
        const sf::Color CellAlive     = {34,  139,  34};
        const sf::Color CellDead      = {220, 220, 225};
        const sf::Color GridLine      = {180, 180, 190};
        const sf::Color SidebarBg     = {230, 230, 235};
        const sf::Color SidebarBorder = {150, 150, 160};
        const sf::Color ButtonNormal  = {200, 200, 210};
        const sf::Color ButtonHover   = {180, 180, 195};
        const sf::Color ButtonActive  = {150, 150, 175};
        const sf::Color ButtonBorder  = {140, 140, 155};
        const sf::Color ToggleOn      = {60,  140,  90};
        const sf::Color ToggleOnHover = {80,  160, 110};
        const sf::Color TextPrimary   = {30,  30,  35};
        const sf::Color TextSecondary = {80,  80,  90};
        const sf::Color SliderTrack   = {170, 170, 185};
        const sf::Color AccentLine    = {140, 140, 155};
    }
    
    inline bool isDarkTheme = true;
    
    inline void setDarkTheme()
    {
        Background    = Dark::Background;
        CellAlive     = Dark::CellAlive;
        CellDead      = Dark::CellDead;
        GridLine      = Dark::GridLine;
        SidebarBg     = Dark::SidebarBg;
        SidebarBorder = Dark::SidebarBorder;
        ButtonNormal  = Dark::ButtonNormal;
        ButtonHover   = Dark::ButtonHover;
        ButtonActive  = Dark::ButtonActive;
        ButtonBorder  = Dark::ButtonBorder;
        ToggleOn      = Dark::ToggleOn;
        ToggleOnHover = Dark::ToggleOnHover;
        TextPrimary   = Dark::TextPrimary;
        TextSecondary = Dark::TextSecondary;
        SliderTrack   = Dark::SliderTrack;
        AccentLine    = Dark::AccentLine;
        isDarkTheme = true;
    }
    
    inline void setLightTheme()
    {
        Background    = Light::Background;
        CellAlive     = Light::CellAlive;
        CellDead      = Light::CellDead;
        GridLine      = Light::GridLine;
        SidebarBg     = Light::SidebarBg;
        SidebarBorder = Light::SidebarBorder;
        ButtonNormal  = Light::ButtonNormal;
        ButtonHover   = Light::ButtonHover;
        ButtonActive  = Light::ButtonActive;
        ButtonBorder  = Light::ButtonBorder;
        ToggleOn      = Light::ToggleOn;
        ToggleOnHover = Light::ToggleOnHover;
        TextPrimary   = Light::TextPrimary;
        TextSecondary = Light::TextSecondary;
        SliderTrack   = Light::SliderTrack;
        AccentLine    = Light::AccentLine;
        isDarkTheme = false;
    }
    
    inline void toggleTheme()
    {
        if (isDarkTheme)
            setLightTheme();
        else
            setDarkTheme();
    }
}
