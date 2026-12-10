#include "TestUI.hpp"

#include <LetoUI/Base/UI_Object.hpp>
#include <LetoUI/Base/UI_Container.hpp>
#include <LetoUI/Base/UI_Root.hpp>
#include <LetoUI/Base/UI_Button.hpp>
#include <LetoUI/Text/UI_Label.hpp>

#include <Input/EncoderEvent.hpp>

#include <Time/Timer.hpp>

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
    label->SetTextColor(pairs[rand_clr].m);
    label->SetBackroundColor(pairs[rand_clr].b);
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

class TestUI_Scene : public UI_Object
{
protected:
    UI_Label* label = nullptr;
    Timer rand_timer;

public:
    TestUI_Scene() : UI_Object{ {160, 128}, get_root() }
    {
        //srand(0xC1A0C1A0);
        rand_timer.Start(50);
        Point2_i p{90, 20};

        for (int i = 0; i < 32; ++i)
            AddChild(SetupLabel(leto_new UI_Label(p)));
 
        Enable(true);
    }

    void ObjectDraw(LetoScreen_V1* screen) override
    {
    }

    void ObjectLoop() override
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
};

struct Caller : public ICaller
{
    void Call() override { }
};

class TestContainer_Scene : public UI_Object
{
protected:
    UI_Container container;
    Timer start;

public:
    TestContainer_Scene() : UI_Object{ {160, 128}, get_root() },
        container{ {120, 0 }, this, UI_ContainerType::Vertical }
    {
        //srand(0xC1A0C1A0);
        //container = leto_new UI_Container(UI_ContainerType::Vertical, {40, 128}, *this);
        container.InitBaseCatchers();
        container.SetPosition({20, 10});
        container.SetAlign(UI_XAlign::CENTER, UI_YAlign::CENTER);
        container.Select(true);

        const Point2_i size{110, 20};

        UI_Button<UI_Label>* button = leto_new UI_Button<UI_Label>(*(leto_new Caller), size, &container);
        button->InitBaseCatchers();
        container << SetupLabel(button);

        container << SetupLabel(leto_new UI_Label(size, &container));
        container << SetupLabel(leto_new UI_Label(size, &container));
        container << SetupLabel(leto_new UI_Label(size, &container));
        container << SetupLabel(leto_new UI_Label(size, &container));

        //container.Invalidate();
        start.Start(800);
        AddChild(&container, true);
    }

    void ObjectDraw(LetoScreen_V1* screen) override
    {
    }

    void ObjectLoop() override
    {
        if (!start.Expired(false))
        {
            Point2_i size = container.GetSize();
            size.y = start.GetProgress() * 108;
            container.SetSize(size);
        }
    }

    bool ObjectOnEvent(const AppEvent& event) override
    {
        if (EncoderEvent::IsTurnedLeft(event))
        {
            Point2_i size = container.GetSize();
            size.x--;
            container.SetSize(size);
            return true;
        }
        else if (EncoderEvent::IsTurnedRight(event))
        {
            UI_Object* cur_obj;
            if (container.GetCurrentLayer(cur_obj))
            {
                Point2_i size = cur_obj->GetSize();
                size.y++;
                cur_obj->SetSize(size);
            }
            return true;
        }
        return false;
    }
};

static UI_Object* object = nullptr;

void TestUI_Init()
{
    object = leto_new TestContainer_Scene{};
    object->Enable(true);
    object->Show(true);
}

void TestUI_DeInit()
{
    object = nullptr;
}

void TestUI_Draw(LetoScreen_V1* screen)
{
    if (!object) return;
    object->Draw(screen);
}

void TestUI_OnEvent(const AppEvent &event)
{
    if (!object) return;
    object->OnEvent(event);
}

void TestUI_Loop()
{
    if (!object) return;
    object->Loop();
}
