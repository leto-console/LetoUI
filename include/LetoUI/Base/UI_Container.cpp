#include "UI_Container.hpp"

#include <LetoUI/Base/UI_Themes.hpp>

NEW_LETO_UI_USING

void UI_Container::ObjectDraw(LetoScreen_V1 *screen)
{
    for (UI_Object* layer : layers)
        layer->Draw(screen);
        
    if (BaseDrawSelection(screen, *this)) return;
    if (BaseDrawHover(screen, *this)) return;
}

bool UI_Container::ObjectOnEvent(const AppEvent &event)
{            
    UI_Alignable::ObjectOnEvent(event);

    if (IsUIEvent(event))
    {
        if (IsUIEvent(event, UIE_ON_SELECT))
            UpdateLayer();
        if (event.data & UID_FROM_CHILD) 
            return false;
    }

    return layer_ptr && layer_ptr->OnEvent(event);
}

void UI_Container::ObjectLoop()
{
    UI_Alignable::ObjectLoop();

    for (UI_Object* layer : layers)
        layer->Loop();
}

void UI_Container::OnPrev()
{
    if (layer_ptr && layer_ptr->IsSelected()) return;
    if (layer_idx > 0)
    {
        --layer_idx;
        UpdateLayer();
    }
}

void UI_Container::OnNext()
{
    if (layer_ptr && layer_ptr->IsSelected()) return;
    if (layer_idx + 1 < layers.size())
    {
        ++layer_idx;
        UpdateLayer();
    }
}

UI_Container::UI_Container(Point2_i size, UI_Object *parent, UI_ContainerType type)
    : UI_Alignable{ size, parent },
    prev_catcher{ this, &UI_Container::OnPrev },
    next_catcher{ this, &UI_Container::OnNext },
    type{ type }
{
    AddChild(&prev_catcher);
    AddChild(&next_catcher);
    if (parent) 
        layers.init_allocator(parent->GetAllocator());
}

void UI_Container::ButtonCatchPrev(uint8_t button_id)
{ 
    prev_catcher.Catch(button_id, BCM_SINGLE_PRESS | BCM_HOLD_REPETITION);
    prev_catcher.SetHoldTime(200, 100);
}

void UI_Container::ButtonCatchNext(uint8_t button_id)
{ 
    next_catcher.Catch(button_id, BCM_SINGLE_PRESS | BCM_HOLD_REPETITION);
    next_catcher.SetHoldTime(200, 100);
}

//                 [--]
//               [--|---]
//            [--|---|-----]
void UI_Container::RefreshAlign()
{
    // Пересобрать сетку (при изменении выравнивания или ещё чего-нибудь)
    int length = 0;
    for (const UI_Object* layer : layers)
    {
        length += GetAxis(layer->GetSize());
        length += margin;
    }

    Point2_i align_offset{};
    switch (GetContainerAlign())
    {
    case UI_ContainerAlign::Center:
        GetAxis(align_offset) = (GetAxis(GetSize()) - length) / 2;
        break;
    case UI_ContainerAlign::End:
        GetAxis(align_offset) = GetAxis(GetSize()) - length;
        break;
    case UI_ContainerAlign::Begin:
    default:
        break;
    };

    Point2_i list_offset{};

    for (UI_Object* layer : layers)
    {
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

void UI_Container::UpdateLayer()
{		
    for (UI_Object* layer : layers)
        layer->Hover(false);
            
    if (IsSelected() && layers.get(layer_idx, layer_ptr)) 
    {
        layer_ptr->Hover(true);
    }
    else
    {
        layer_ptr = nullptr;
    }
}
