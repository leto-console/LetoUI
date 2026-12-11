/**
 * @file EncoderCatcher.hpp
 * @date Jul 24, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <Input/CatchersNew/IEncoderCatcher.hpp>

NEW_LETO_UI_BEGIN

template <typename Class>
class EncoderCatcher : public IEncoderCatcher
{    
public:
    using OnCatchFunc = void(Class::*)(bool);

    EncoderCatcher() = default;

    EncoderCatcher(Class* instance, OnCatchFunc callback)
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

