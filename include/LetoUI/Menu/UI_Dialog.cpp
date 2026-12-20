#include "UI_Dialog.hpp"

#include <LetoFunctions/Font.hpp>

NEW_LETO_UI_USING

class UI_DialogBlocker : public UI_Object
{
public:
    UI_DialogBlocker(UI_Dialog* dialog) 
        : UI_Object{}, dialog{ dialog }
    { }

protected:
    UI_Dialog* dialog;

    bool ObjectOnEvent(const AppEvent &event) override
    {
        return dialog && dialog->IsEnabled();
    }
};

UI_Dialog::UI_Dialog(Point2_i size, UI_Object* parent)
    : UI_Container{ size, parent, UI_OrientationType::Vertical },
    box{ size, this, 1, 6 },
    message{ {size.x-4, size.y / 2 - 4}, this },
    menu{ {size.x-4, size.y / 2 - 4}, this, UI_OrientationType::Vertical }
{
    SetAlign(UI_XAlign::CENTER, UI_YAlign::CENTER);

    AddLayer(leto_new UI_DialogBlocker{this}, true);

    AddChild(&box, true);
    box.SetColor(WhiteColor, BlackColor);

    AddLayer(&message, true);
    message.SetAlign(UI_XAlign::CENTER, UI_YAlign::CENTER);
    message.Setup(
        {},
        leto::font::FindFont(7, LFT_V1_BASE_NORMAL),
        BlackColor,
        WhiteColor,
        {2, 2}
    );

    AddLayer(&menu, true);
    menu.InitBaseCatchers();
    menu.EncoderCatch(SYSTEM_ENC_MAIN);
    menu.SetAlign(UI_XAlign::CENTER, UI_YAlign::TOP);
    menu.SetMargin(2);
    menu.Select();

    Hide();
}

void UI_Dialog::SetMessage(StaticTextView text, int height)
{
    message.SetText(text);
    if (height) message.SetSize({message.GetSize().x, height});
}

UI_Menu &UI_Dialog::Menu()
{
    return menu;
}

bool UI_Dialog::ObjectOnEvent(const AppEvent &event)
{
    if (IsUIEventOwn(event, UIE_ON_ENABLE))
        Show(event.data == UID_TRUE ? true : false);
    else if (IsUIEventOwn(event, UIE_ON_MOVE))
        box.SetPosition(GetPosition());
    else if (IsUIEventOwn(event, UIE_ON_RESIZE))
        box.SetSize(GetSize());
    return UI_Container::ObjectOnEvent(event);
}
