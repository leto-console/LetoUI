#include "UI_Menu.hpp"

NEW_LETO_UI_USING

UI_Menu::UI_Menu(Point2_i size, UI_Object *parent, UI_OrientationType type)
    : UI_Container{ size, parent, type },
    prev_catcher{ this, &UI_Menu::OnPrev },
    next_catcher{ this, &UI_Menu::OnNext },
    enc_catcher{ this, &UI_Menu::OnRotate }
{
    AddChild(&prev_catcher);
    AddChild(&next_catcher);
    AddChild(&enc_catcher);
}

void UI_Menu::ButtonCatchPrev(uint8_t button_id)
{ 
    prev_catcher.Catch(button_id, BCM_SINGLE_PRESS | BCM_HOLD_REPETITION);
    prev_catcher.SetHoldTime(200, 100);
}

void UI_Menu::ButtonCatchNext(uint8_t button_id)
{ 
    next_catcher.Catch(button_id, BCM_SINGLE_PRESS | BCM_HOLD_REPETITION);
    next_catcher.SetHoldTime(200, 100);
}

void UI_Menu::EncoderCatch(uint8_t encoder_id)
{
    enc_catcher.Catch(encoder_id, ECM_ROTATE);
}

void UI_Menu::GetLength(int &before, int &after) const
{
    int cnt = (begin_idx == -1) ? 0 : begin_idx;
    for (const UI_Object* layer : GetLayers())
    {
        if (!layer->IsVisible()) continue;
        if (cnt > 0) 
        {
            before += GetAxis(layer->GetSize());
            before += GetMargin();
            cnt--;
            continue; 
        }
        after += GetAxis(layer->GetSize());
        after += GetMargin();
    }
}

void UI_Menu::UpdateCurrentLayer()
{
    for (UI_Object* layer : GetLayers())
        layer->Hover(false);
            
    if (IsSelected() && GetLayers().get(layer_idx, layer_ptr)) 
    {
        if (begin_idx == -1) begin_idx = layer_idx;
        layer_ptr->Hover(true);
    }
    else
    {
        layer_ptr = nullptr;
    }
}

bool UI_Menu::ObjectOnEvent(const AppEvent &event)
{
    if (IsUIEvent(event))
    {
        UI_Container::ObjectOnEvent(event);

        if (IsUIEvent(event, UIE_ON_SELECT))
            UpdateCurrentLayer();
        if (event.data & UID_FROM_CHILD) 
            return false;
    }
    
    if (layer_ptr)
        return layer_ptr->OnEvent(event);

    return UI_Container::ObjectOnEvent(event);
}

void UI_Menu::ObjectLoop()
{
    if (!layer_ptr)
        UpdateCurrentLayer();
}

void UI_Menu::OnPrev()
{
    if (layer_ptr && layer_ptr->IsSelected()) return;
    if (layer_idx > 0)
    {
        --layer_idx;
        UpdateCurrentLayer();
        while (begin_idx > 0 && layer_ptr && !layer_ptr->InRect(GetRect()))
        {
            --begin_idx;
            RefreshAlign();
        }
    }
}

void UI_Menu::OnNext()
{
    if (layer_ptr && layer_ptr->IsSelected()) return;
    if (layer_idx + 1 < GetLayers().size())
    {
        ++layer_idx;
        UpdateCurrentLayer();
        while (begin_idx + 1 < GetLayers().size() && layer_ptr && !layer_ptr->InRect(GetRect()))
        {
            ++begin_idx;
            RefreshAlign();
        }
    }
}

void UI_Menu::OnRotate(bool left)
{
    if (left)   OnPrev();
    else        OnNext();
}
