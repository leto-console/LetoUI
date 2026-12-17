/**
 * @file TestUI.hpp
 * @date Nov 15, 2026
 * @author Rakhimov T.
 */

#pragma once

#include "LetoCoreExport.h"

#include <LetoABI/AppEvent.h>
#include <LetoAPI_V1/LetoAPI_V1.h>

#include <LetoUI/Base/UI_Container.hpp>
#include <LetoUI/Input/UI_ButtonCatcher.hpp>
#include <LetoUI/Text/UI_Label.hpp>
#include <LetoUI/EXPERIMENTS/UI_Scene.hpp>

#include <Utils/Caller.hpp>

#include <Time/Timer.hpp>

NEW_LETO_UI_BEGIN

class TestUI_Scene : public UI_Scene
{
protected:
    UI_Label* label = nullptr;
    Timer rand_timer;

public:
    TestUI_Scene(ISceneManager*);

    SCENE_NO_ARGS_BUILDER(TestUI_Scene)

protected:
    void ObjectDraw(LetoScreen_V1* screen) override;
    void ObjectLoop() override;
};

class TestContainer_Scene : public UI_Scene
{
protected:
    UI_Container container;
    Timer start;
    UI_ButtonCatcher<ISceneManager> return_catcher;

public:
    TestContainer_Scene(ISceneManager*, CallbackCaller::callback_t);

    SCENE_ONE_ARG_BUILDER(TestContainer_Scene, CallbackCaller::callback_t)

protected:
    void ObjectDraw(LetoScreen_V1* screen) override;
    void ObjectLoop() override;
    bool ObjectOnEvent(const AppEvent& event) override;
};

NEW_LETO_UI_END
