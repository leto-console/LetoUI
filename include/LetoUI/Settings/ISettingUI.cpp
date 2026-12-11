#include <LetoUI/Settings/ISettingUI.hpp>

#include <Input/ButtonEvent.hpp>
#include <Input/SystemInputID.hpp>

#include <LetoAPI_V1/LetoAPI_V1.h> 
#include <Data/StaticText.hpp>

#include <LetoFunctions/Draw.hpp>
#include <LetoFunctions/Font.hpp>

// ====================================================================================================

void ISettingUI::DrawName(IScreen& screen)
{
	static constexpr StaticText<8> delim_symbol = ": ";

	// Инверсия цвета настройки при выделении, но не при редактировании
	bool reverse_name = IsSelected() && !IsCaptured();

	LetoColor_V1 main_clr = reverse_name ? BlackColor : WhiteColor;
	LetoColor_V1 back_clr = reverse_name ? WhiteColor : BlackColor;

	leto::graphics::DrawString(IScreen::ToHandle(&screen), {position.x, position.y}, name, setting_font, main_clr, back_clr);

	if (delimiter)
		leto::graphics::DrawString(
			IScreen::ToHandle(&screen), 
			{position.x + name_delim_offset, position.y}, 
			delim_symbol, setting_font, WhiteColor, BlackColor);
}

void ISettingUI::DrawValue(IScreen& screen)
{
	StaticText32 repr = CurrentValueRepr();
	if (name_value_offset + repr.TextLength() * 8 > screen.Width())
	{
		SetHeight(16);

		leto::graphics::DrawString(IScreen::ToHandle(&screen), {position.x, position.y + 8}, 
			CurrentValueRepr(), setting_font, WhiteColor, BlackColor);
	}
	else
		leto::graphics::DrawString(IScreen::ToHandle(&screen), {position.x + name_value_offset, position.y}, 
			CurrentValueRepr(), setting_font, WhiteColor, BlackColor);
}

ISettingUI::ISettingUI(const StaticText32& name, Point2_i position)
	: name{ name }
{
	SetPosition(position);
	SetHeight(8);
}

void ISettingUI::SetFont(const LetoFont_V1* setting_font)
{
	this->setting_font = setting_font;
}

void ISettingUI::Draw(IScreen& screen, Point2_i offset)
{
	if (name_value_offset < 0 || name_delim_offset < 0)
	{		
		name_delim_offset = leto::graphics::GetTextWidth(name, setting_font);
		name_value_offset = leto::graphics::GetTextWidth(name + ": ", setting_font);
	}

	UpdateCurrentValue();
	DrawName(screen);
	DrawValue(screen);
}

bool ISettingUI::ProcessInput(const AppEvent& event)
{
	return false;
}

// ====================================================================================================

void IEditableSettingUI::DrawValue(IScreen& screen)
{
	if (IsCaptured())
	{
		// TODO: добавить blink, основанный на таймере
		// Инверсия заливки при редактировании
		// Прописать сюда заливку сначала белым вокруг, потом черным - поля, которое редактируется

		leto::graphics::DrawString(IScreen::ToHandle(&screen), {position.x + name_value_offset, position.y}, 
			EditingValueRepr(), setting_font, BlackColor, WhiteColor);
		return;
	}

	ISettingUI::DrawValue(screen);
}

void IEditableSettingUI::ApplyEditing()
{
	SetEditingValue();
	uint32_t cur = leto_api_v1->Globals->GetCurrentMs();
	while (leto_api_v1->Globals->GetCurrentMs() - cur < 30);
	UpdateCurrentValue();
	Capture(false);
}

void IEditableSettingUI::CancelEditing()
{
	UpdateCurrentValue();
	Capture(false);
}

IEditableSettingUI::IEditableSettingUI(const StaticText32& name, Point2_i position)
	: ISettingUI{ name, position }
{
	//capture_blink_timer.Start(700);
}

bool IEditableSettingUI::ProcessInput(const AppEvent& event)
 {
	// Если не выделен и не захвачен, обработка передается следующему элементу в списке
	// + в инкапсуляции состояния, и отсутствии необходимости извне опрашивать состояние кнопки
	if (!IsSelected())
		return false;

	if (!IsCaptured())
	{
		if (IsSystemEnterEvent(event, true))
		{
			Capture();
			return true;
		}
		return false;
	}

	bool process_editing_event = ProcessEditingEvent(event);

	// Если настройка захватывает нажатие кнопки Влево, 
	// для выхода используется удерживание
	if (IsSystemLeftEvent(event, true))
	{
		if (process_editing_event)
			return_hold_handler.Press();
		else
			CancelEditing();
		return true;
	}
	else if (IsSystemLeftEvent(event, false))
	{
		return_hold_handler.Release();
		return true;
	}

	if (IsSystemEnterEvent(event, true))
	{
		if (process_editing_event)
			apply_hold_handler.Press();
		else
			ApplyEditing();
		return true;
	}
	else if (IsSystemEnterEvent(event, false))
	{
		apply_hold_handler.Release();
		return true;
	}

	return process_editing_event;
}

void IEditableSettingUI::Loop()
{
	if (IsCaptured())
	{
		if (return_hold_handler.Holded(1000))
		{
			// Удержать кнопку влево - отмена настройки
			CancelEditing();
		}
		if (apply_hold_handler.Holded(1000))
		{
			// Удержать кнопку вправо - применить настройку
			ApplyEditing();
		}
	}
	else
	{
		return_hold_handler.Release();
		apply_hold_handler.Release();
	}
}
