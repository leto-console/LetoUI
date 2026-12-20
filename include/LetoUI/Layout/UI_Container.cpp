#include "UI_Container.hpp"

#include <LetoFunctions/Globals.hpp>
#include <Graphics/RGBColor.hpp>

NEW_LETO_UI_USING

void UI_Container::ObjectDraw(LetoScreen_V1 *screen)
{
    for (UI_Object* layer : layers)
    {
        if (!layer->InRect(GetRect())) continue;
        layer->Draw(screen);
    }
    
    int32_t x = GetPosition().x;
    int32_t y = GetPosition().y;
    int32_t width = GetSize().x;
    int32_t height = GetSize().y;

    if (IsSelected() && leto::globals::GetDebugMode())
    {
        leto_api_v1->Graphics->DrawRoundRect(screen, x, y, width, height, 6, 1, GrayColor );
    }
    else if (IsHovered())
    {
        leto_api_v1->Graphics->DrawRoundRect(screen, x, y, width, height, 6, 1, WhiteColor );
    }
}

bool UI_Container::ObjectOnEvent(const AppEvent &event)
{
    if (IsUIEvent(event))
    {
        UI_Alignable::ObjectOnEvent(event);

        if (event.data & UID_FROM_CHILD) 
            return false;
    }

    for (UI_Object* layer : layers.reversed())
        if (layer->OnEvent(event))
            return true;
    
    return false;
}

void UI_Container::ObjectLoop()
{
    UI_Alignable::ObjectLoop();

    for (UI_Object* layer : layers)
        layer->Loop();
}

UI_Container::UI_Container(Point2_i size, UI_Object *parent, UI_OrientationType type)
    : UI_Alignable{ size, parent }, type{ type }
{
    if (parent) 
        layers.init_allocator(parent->GetAllocator());
}

void UI_Container::SetMargin(int margin)
{
    if (this->margin != margin)
    {
        this->margin = margin;
        RefreshAlign();
    }
}

void UI_Container::GetLength(int& before, int& after) const
{
    before = 0;
    for (const UI_Object* layer : layers)
    {
        if (!layer->IsVisible()) continue;
        after += GetAxis(layer->GetSize());
        after += margin;
    }
}

//                 [--]
//               [--|---]
//            [--|---|-----]
void UI_Container::RefreshAlign()
{
    // Пересобрать сетку (при изменении выравнивания или ещё чего-нибудь)
    int length_before = 0;
    int length_after = 0;

    GetLength(length_before, length_after);

    Point2_i align_offset{};
    switch (GetContainerAlign())
    {
    case UI_ContainerAlign::Center:
        GetAxis(align_offset) = (GetAxis(GetSize()) - length_after) / 2;
        break;
    case UI_ContainerAlign::End:
        GetAxis(align_offset) = GetAxis(GetSize()) - length_after;
        break;
    case UI_ContainerAlign::Begin:
    default:
        break;
    };

    Point2_i list_offset{};
    GetAxis(list_offset) = -length_before;
    for (UI_Object* layer : layers)
    {
        if (!layer->IsVisible()) continue;

        Point2_i p = GetPosition() + align_offset;

        switch (GetContainerAlign(true))
        {
        case UI_ContainerAlign::Center:
            GetAxis(p, true) += (GetAxis(GetSize(), true) - GetAxis(layer->GetSize(), true)) / 2;
            break;
        case UI_ContainerAlign::End:
            GetAxis(p, true) += (GetAxis(GetSize(), true) - GetAxis(layer->GetSize(), true));
            break;
        case UI_ContainerAlign::Begin:
        default:
            break;
        };
        
        p += list_offset;

        layer->SetPosition(p);
        
        GetAxis(list_offset) += GetAxis(layer->GetSize());
        GetAxis(list_offset) += margin;
    }

    Invalidate();
}
