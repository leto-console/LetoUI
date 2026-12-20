/**
 * @file UI_Menu.hpp
 * @date Dec 19, 2026
 * @author Rakhimov T.
 */

#pragma once

#include "LetoUIExport.h"

#include <Input/SystemInputID.hpp>
#include <LetoUI/Layout/UI_Container.hpp>

NEW_LETO_UI_BEGIN

class LETO_UI_EXPORT UI_Menu : public UI_Container
{
public:
    UI_Menu(Point2_i size, UI_Object* parent, UI_OrientationType type);

    void InitBaseCatchers()
	{
		ButtonCatchPrev(GetOrientationType() == UI_OrientationType::Horizontal ? SYSTEM_BTN_LEFT : SYSTEM_BTN_UP);
		ButtonCatchNext(GetOrientationType() == UI_OrientationType::Horizontal ? SYSTEM_BTN_RIGHT : SYSTEM_BTN_DOWN);
	}
	
	void ButtonCatchPrev(uint8_t button_id);
	void ButtonCatchNext(uint8_t button_id);
	void EncoderCatch(uint8_t encoder_id);

    bool GetCurrentLayer(UI_Object*& layer)
	{
		if (GetLayers().empty()) return false;
		layer = layer_ptr;
		return true;
	}

protected:
	uint32_t layer_idx = 0;
	UI_Object* layer_ptr = nullptr;	
    int begin_idx{ -1 };

	UI_ButtonCatcher<UI_Menu> prev_catcher, next_catcher;
	UI_EncoderCatcher<UI_Menu> enc_catcher;

    void GetLength(int& before, int& after) const override;
    void UpdateCurrentLayer();

    bool ObjectOnEvent(const AppEvent &event) override;
    void ObjectLoop() override;

    void OnPrev();
	void OnNext();
	void OnRotate(bool left);
};

NEW_LETO_UI_END
