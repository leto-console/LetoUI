#include "UI_Rectangle.hpp"

#include <LetoAPI_V1/LetoAPI_V1.h>

#include <cstring>

NEW_LETO_UI_USING

UI_Rectangle::UI_Rectangle(Point2_i size, UI_Object *parent, int border_outline, int border_radius)
    : UI_Object{ size, parent }, border_outline{ border_outline }, border_radius{ border_radius }
{
}

void UI_Rectangle::SetBorderOutline(int border_outline)
{
    if (this->border_outline != border_outline)
    {
        Invalidate();
        this->border_outline = border_outline;
        Invalidate();
    }
}

void UI_Rectangle::SetBorderRadius(int border_radius)
{
    if (this->border_radius != border_radius)
    {
        Invalidate();
        this->border_radius = border_radius;
        Invalidate();
    }
}

void UI_Rectangle::SetColor(LetoColor_V1 main_color, LetoColor_V1 border_color)
{
    SetMainColor(main_color);
    SetBorderColor(border_color);
}

void UI_Rectangle::SetMainColor(LetoColor_V1 main_color)
{
    if (memcmp(&this->main_color, &main_color, sizeof(LetoColor_V1)) != 0)
    {
        Invalidate();
        this->main_color = main_color;
        Invalidate();
    }
}

void UI_Rectangle::SetBorderColor(LetoColor_V1 border_color)
{
    if (memcmp(&this->border_color, &border_color, sizeof(LetoColor_V1)) != 0)
    {
        Invalidate();
        this->border_color = border_color;
        Invalidate();
    }
}

void UI_Rectangle::ObjectDraw(LetoScreen_V1 *screen)
{
    Point2_i pos = GetPosition();
    Point2_i size = GetSize();

    if (border_radius)
    {
        leto_api_v1->Graphics->DrawRoundRect(
            screen, 
            pos.x, pos.y,
            size.x, size.y,
            border_radius,
            0,
            main_color
        );

        if (border_outline)
        {
            leto_api_v1->Graphics->DrawRoundRect(
                screen, 
                pos.x, pos.y,
                size.x, size.y,
                border_radius,
                border_outline,
                border_color
            );
        }
    }
    else
    {
        leto_api_v1->Graphics->DrawRect(
            screen, 
            pos.x, pos.y,
            size.x, size.y,
            0,
            main_color
        );

        if (border_outline)
        {
            leto_api_v1->Graphics->DrawRect(
                screen, 
                pos.x, pos.y,
                size.x, size.y,
                border_outline,
                border_color
            );
        }
    }
}
