#include "UI_LabelButton.hpp"

NEW_LETO_UI_USING

UI_LabelButton::UI_LabelButton(Point2_i size, UI_Object *parent, ICaller *caller)
    : UI_Label{ size, parent }, catcher{ this, &UI_LabelButton::ButtonEvent }, caller{ caller }
{
    UI_Object::AddChild(&catcher, true);
}

UI_LabelButton::UI_LabelButton(const UI_LabelButton& other)
    : UI_Label{ other }, catcher{ this, &UI_LabelButton::ButtonEvent }, caller{ other.caller }
{
    GetChilds().clear();
    UI_Object::AddChild(&catcher, true);
}

void UI_LabelButton::ObjectDraw(LetoScreen_V1 *screen)
{
    int32_t x = GetPosition().x;
    int32_t y = GetPosition().y;
    int32_t width = GetSize().x;
    int32_t height = GetSize().y;

    LetoColor_V1 text_clr = GetTextColor();
    LetoColor_V1 back_clr = GetBackroundColor();

    LetoColor_V1 bound_clr = text_clr;

    if (IsSelected())
    {
        bound_clr = TransparentColor;
        back_clr =  GrayColor; 
        text_clr = GetBackroundColor();
    }
    else if (IsHovered())
    {
        bound_clr = back_clr = GetTextColor();
        text_clr = GetBackroundColor();
    }

    leto_api_v1->Graphics->DrawRoundRect(screen, x, y, width, height, 6, 0, back_clr );

    StaticTextViewIterator iter = GetText();
    Point2_i text_pos{};
    int line{};
    StaticTextView text;

    while(GetTextLine(iter, text_pos, line, text))
    {
        leto::graphics::DrawString(screen, GetPosition() + text_pos + GetTextAligning(), text, GetFont(), text_clr, TransparentColor, GetStyle());
    }
    leto_api_v1->Graphics->DrawRoundRect(screen, x, y, width, height, 6, 1, bound_clr );
}

void UI_LabelButton::ButtonEvent(uint16_t mode)
{
    if (mode == BCM_SINGLE_PRESS)
    {
        UI_Object::Select(true);
    }
    else if (mode == BCM_SINGLE_RELEASE)
    {
        // Ужасная логика, подумай как исправить
        UI_Object::Select(false);
        if (caller) caller->Call();
    }
}
