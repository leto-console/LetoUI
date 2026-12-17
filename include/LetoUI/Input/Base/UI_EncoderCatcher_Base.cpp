#include "UI_EncoderCatcher_Base.hpp"

NEW_LETO_UI_USING

void UI_EncoderCatcher_Base::Reset()
{
}

void UI_EncoderCatcher_Base::Catch(uint8_t _encoder_id, uint16_t _mode)
{ 
    this->encoder_id = _encoder_id;
    this->mode = _mode;
}

void UI_EncoderCatcher_Base::ObjectLoop()
{
    // TODO: handle mode
}

bool UI_EncoderCatcher_Base::ObjectOnEvent(const AppEvent &event)
{
    if (event.source != AE_Encoder ||
        event.id != encoder_id)
        return false;
    
    if (EncoderEvent::IsTurnedLeft(event))
    {
        if (mode & ECM_ROTATE) Callback(true);
        return true;
    }
    else if (EncoderEvent::IsTurnedRight(event))
    {
        if (mode & ECM_ROTATE) Callback(false);
        return true;
    }
    
    return false;
}
