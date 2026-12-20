#include "TestUI.hpp"

#include <LetoUI/Base/UI_Object.hpp>
#include <LetoUI/Base/UI_Root.hpp>
#include <LetoUI/Input/UI_LabelButton.hpp>
#include <LetoUI/Text/UI_Label.hpp>

#include <Input/EncoderEvent.hpp>

#include <cstdlib>


NEW_LETO_UI_USING

static float RandomFloat()
{
    return (float) rand() / (float)RAND_MAX;
}

template <typename Type>
static Type Random(Type a, Type b)
{
    float r = RandomFloat();
    if (r >= 1.0f)
        return (Type) (b - 1);
    return (Type) (r * (b - a)) + a;
}

static UI_Label* SetupLabel(UI_Label* label)
{
    const char* texts[]
    {
        "Привет!",
        "Как дела?",
        "Hello!",
        "How are you?",
        "МЕНЮ",
        "Меню",
        "Игровой центр",
        "ИГРОВОЙ ЦЕНТР",
        "GAME CENTER",
        "Game Center",
        "Настройки",
        "НАСТРОЙКИ",
    };

    int rand_txt = Random<int>(0, sizeof(texts)/sizeof(*texts));
    label->SetText(texts[rand_txt]);
    label->SetFont(leto_api_v1->Font->FindFont(7, LFT_V1_MONO_NORMAL));
    label->SetStyle({1,1});
    label->SetAlign(UI_XAlign::CENTER, UI_YAlign::CENTER);
    
    struct
    {
        RGBColor m, b;
    }
    pairs[6]
    {
        { RedColor, YellowColor },
        { RedColor, BlueColor },
        { BlueColor, YellowColor },

        { YellowColor, RedColor },
        { BlueColor, RedColor },
        { YellowColor, BlueColor },
    };
    
    int rand_clr = Random<int>(0, sizeof(pairs)/sizeof(*pairs));
    //label->SetTextColor(pairs[rand_clr].m);
    //label->SetBackroundColor(pairs[rand_clr].b);
    label->SetTextColor(WhiteColor);
    label->SetBackroundColor(GreenColor);
    //if (rand_clr % 2 == 0)
    //    label->Select(true);
    //IButtonCatcher* catcher = leto_new ButtonCatcher<UI_Object>(label, &UI_Object::Select);
    //catcher->Catch(SYSTEM_BTN_ENTER, BCM_SINGLE_PRESS);
    //label->AddChild(catcher, true);

    Point2_i pos;
    pos.x = Random<int>(0, 160);
    pos.y = Random<int>(0, 128);
    label->SetPosition(pos);

    label->Enable(true);
    return label;
}

static UI_Object* get_root()
{
    static UI_Root root_ui(leto_api_v1->Globals->GetAllocator());
    return &root_ui;
}

struct Caller : public ICaller
{
    void Call() override { }
};

#include <LetoUI/Menu/UI_Dialog.hpp>

TestMenu_Scene::TestMenu_Scene(ISceneManager* scene_manager, CallbackCaller::callback_t callback) 
    : UI_Scene{ {160, 128}, get_root(), scene_manager },
    menu{ {120, 0 }, this, UI_OrientationType::Vertical },
    return_catcher{ scene_manager, &ISceneManager::Return }
{
    AddChild(&menu, true);
    AddChild(&return_catcher);
    return_catcher.Catch(SYSTEM_BTN_LEFT, BCM_SINGLE_PRESS);

    UI_Dialog* dialog = leto_new UI_Dialog{{100, 80}, this};
    AddChild(dialog);
    dialog->SetPosition({30, 20});
    dialog->SetMessage("Hello my dear friend!\nI want to say", 30);

    UI_LabelButton* button = leto_new UI_LabelButton({}, &dialog->Menu(), leto_new UI_DialogChanger{dialog, false});
    button->InitBaseCatchers();
    SetupLabel(button);
    button->SetText("ЗАКРЫТЬ");
    button->SetTextColor(GreenColor);
    button->SetBackroundColor(IndigoColor);
    button->SetFont(leto_api_v1->Font->FindFont(6, LFT_V1_BASE_NORMAL));
    button->Shrink();
    button->SetSize(button->GetSize() + Point2_i{10, 5});
    dialog->Menu().AddLayer(button);
    dialog->Menu().SetMargin(1);

    button = button->Clone();
    //button->InitBaseCatchers();
    button->SetText("НЕТ");
    button->Shrink();
    button->SetSize(button->GetSize() + Point2_i{10, 5});
    dialog->Menu().AddLayer(button);

    button = button->Clone();
    button->SetText("ДА");
    button->Shrink();
    button->SetSize(button->GetSize() + Point2_i{10, 5});
    dialog->Menu().AddLayer(button);

    button = button->Clone();
    button->SetText("ХЗ");
    button->Shrink();
    button->SetSize(button->GetSize() + Point2_i{10, 5});
    dialog->Menu().AddLayer(button);

    //srand(0xC1A0C1A0);
    //menu = leto_new UI_Container(UI_OrientationType::Vertical, {40, 128}, *this);
    menu.InitBaseCatchers();
    menu.SetPosition({20, 10});
    menu.SetAlign(UI_XAlign::CENTER, UI_YAlign::TOP);
    menu.Select(true);

    const Point2_i size{110, 16};

    button = leto_new UI_LabelButton(size, &menu, leto_new Caller);
    button->InitBaseCatchers();
    menu << SetupLabel(button);

    button = leto_new UI_LabelButton(size, &menu, leto_new CallbackCaller(callback));
    button->InitBaseCatchers();
    menu << SetupLabel(button);

    button = leto_new UI_LabelButton(size, &menu, leto_new UI_DialogChanger{dialog, true});
    button->InitBaseCatchers();
    SetupLabel(button);
    button->SetText("DIALOG");
    menu << button;

    for (int i = 0; i < 5; ++i)
    {
        button = leto_new UI_LabelButton(size, &menu);
        button->InitBaseCatchers();
        menu << SetupLabel(button);
    }

    start.Start(800);

    Enable(true);
    Show(true);
}

void TestMenu_Scene::ObjectDraw(LetoScreen_V1* screen)
{
}

void TestMenu_Scene::ObjectLoop()
{
    if (!start.Expired(false))
    {
        Point2_i size = menu.GetSize();
        size.y = start.GetProgress() * 108;
        menu.SetSize(size);
    }
}

bool TestMenu_Scene::ObjectOnEvent(const AppEvent& event)
{
    if (EncoderEvent::IsTurnedLeft(event))
    {
        Point2_i size = menu.GetSize();
        size.x--;
        menu.SetSize(size);
        return true;
    }
    else if (EncoderEvent::IsTurnedRight(event))
    {
        UI_Object* cur_obj;
        if (menu.GetCurrentLayer(cur_obj))
        {
            Point2_i size = cur_obj->GetSize();
            size.y++;
            cur_obj->SetSize(size);
        }
        return true;
    }
    return false;
}

TestUI_Scene::TestUI_Scene(ISceneManager* manager)
    : UI_Scene{ {160, 128}, get_root() }
{
    //srand(0xC1A0C1A0);
    rand_timer.Start(50);
    Point2_i p{90, 20};

    for (int i = 0; i < 32; ++i)
        AddChild(SetupLabel(leto_new UI_Label(p)));

    Enable(true);
    Show(true);
}

void TestUI_Scene::ObjectDraw(LetoScreen_V1 *screen)
{
}

void TestUI_Scene::ObjectLoop()
{
    if (!rand_timer.Expired()) return;
    rand_timer.Start();
    
    uint8_t idx = 0;
    for (UI_Object* obj : GetChilds())
    {
        Point2_i pos = obj->GetPosition();
        if (pos.x > 0 && pos.x < 160 &&
            pos.y > 0 && pos.y < 128)
        {
            int A = (idx / 8) + 2;
            pos.x += Random<int>(-A, A+1);
            pos.y += Random<int>(-A, A+1);
        }
        else
        {
            pos.x = Random<int>(0, 160);
            pos.y = Random<int>(0, 128);
        }
        obj->SetPosition(pos);
        idx++;
    }
}
