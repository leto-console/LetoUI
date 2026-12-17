/**
 * @file UI_EncoderCatcher.hpp
 * @date Jul 24, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <LetoUI/Input/Base/UI_EncoderCatcher_Base.hpp>

NEW_LETO_UI_BEGIN

template <typename Class>
class UI_EncoderCatcher : public UI_EncoderCatcher_Base
{    
public:
    using OnCatchFunc = void(Class::*)(bool);

    UI_EncoderCatcher() = default;

    UI_EncoderCatcher(Class* instance, OnCatchFunc callback)
    {
    	InitInstance(instance, callback);
    }

    void InitInstance(Class* instance, OnCatchFunc callback)
	{
		this->instance = instance;
		this->callback = callback;
        Enable();
	}

protected:
    Class* instance;
    OnCatchFunc callback{};

    void Callback(bool left) override final
    {
        if (instance && callback)
            (instance->*callback)(left);
    }
};

NEW_LETO_UI_END

