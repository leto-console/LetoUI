#include "UI_Circle.hpp"

NEW_LETO_UI_USING

#include <cstring>

UI_Circle::UI_Circle(Point2_i size, UI_Object *parent, int outline)
    : UI_Object{ size, parent }, outline{ outline }
{
}

void UI_Circle::ObjectDraw(LetoScreen_V1 *screen)
{
    Point2_i pos = GetPosition();
    Point2_i size = GetSize();
    
    leto_api_v1->Graphics->DrawEllipse(
        screen,
        pos.x,
        pos.y,
        size.x,
        size.y,
        outline,
        color
    );
}

void UI_Circle::SetOutline(int outline)
{
    if (this->outline != outline)
    {
        Invalidate();
        this->outline = outline;
        Invalidate();
    }
}

void UI_Circle::SetMainColor(LetoColor_V1 color)
{
    if (memcmp(&this->color, &color, sizeof(LetoColor_V1)) != 0)
    {
        Invalidate();
        this->color = color;
        Invalidate();
    }
}

