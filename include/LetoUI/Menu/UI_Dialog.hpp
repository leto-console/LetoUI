/**
 * @file UI_Dialog.hpp
 * @date Dec 19, 2026
 * @author Rakhimov T.
 */

#pragma once

#include "LetoUIExport.h"

#include <LetoUI/Geometry/UI_Rectangle.hpp>
#include <LetoUI/Layout/UI_Container.hpp>
#include <LetoUI/Text/UI_Label.hpp>
#include <LetoUI/Menu/UI_Menu.hpp>

#include <Utils/Caller.hpp>

NEW_LETO_UI_BEGIN

class LETO_UI_EXPORT UI_Dialog : public UI_Container
{
public:
    UI_Dialog(Point2_i size, UI_Object* parent);

    void SetMessage(StaticTextView text, int height = 0);
    StaticTextView GetMessage() const { return message.GetText(); }

    UI_Menu& Menu();

protected:
    UI_Rectangle box;
    UI_Label message;
    UI_Menu menu;

    bool ObjectOnEvent(const AppEvent& event) override;
};

class UI_DialogChanger : public ICaller
{
public:
    UI_DialogChanger(UI_Dialog* dialog, bool enable) 
        : dialog{ dialog }, enable{ enable }
    { }

    void Call() override
    {
        if (dialog) dialog->Enable(enable);
    }

protected:
    UI_Dialog* dialog;
    bool enable;
};

NEW_LETO_UI_END
