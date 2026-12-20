/**
 * @file UI_LabelButton.hpp
 * @date Nov 20, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <type_traits>

#include <LetoUI/Base/UI_Clonable.hpp>
#include <LetoUI/Base/UI_Object.hpp>
#include <LetoUI/Text/UI_Label.hpp>
#include <LetoUI/Input/UI_ButtonCatcher.hpp>

#include <Data/Point2.hpp>
#include <Input/SystemInputID.hpp>
#include <Utils/Caller.hpp>

#include <LetoAPI_V1/LetoAPI_V1.h>

#include <LetoFunctions/Draw.hpp>

NEW_LETO_UI_BEGIN

class UI_LabelButton : public UI_Label, public UI_Clonable<UI_LabelButton>
{
public:
	UI_LabelButton(Point2_i size = {}, UI_Object* parent = nullptr, ICaller* caller = nullptr);
    UI_LabelButton(const UI_LabelButton& button);
    
    void InitBaseCatchers()
    {
        ButtonCatchClick(SYSTEM_BTN_ENTER);
    }

    void ButtonCatchClick(uint8_t button_id, uint16_t mode = BCM_SINGLE_PRESS | BCM_SINGLE_RELEASE)
    {
        catcher.Catch(button_id, mode);
    }

protected:
    UI_ButtonCatcher<UI_LabelButton> catcher;
    ICaller* caller;

    void ObjectDraw(LetoScreen_V1* screen) override;

    void ButtonEvent(uint16_t mode);
};

NEW_LETO_UI_END
