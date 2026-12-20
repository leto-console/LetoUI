/**
 * @file UI_Label_new.hpp
 * @date Jun 28, 2026
 * @author Rakhimov T.
 */

#pragma once

#include "LetoUIExport.h"

#include <Data/StaticTextView.hpp>
#include <Graphics/RGBColor.hpp>

#include <LetoUI/Base/UI_Object.hpp>
#include <LetoUI/Layout/UI_Alignable.hpp>

NEW_LETO_UI_BEGIN

/// @brief Text label UI element
class LETO_UI_EXPORT UI_Label : public UI_Alignable
{
public:
	UI_Label(Point2_i size = {}, UI_Object* object = nullptr) 
		: UI_Alignable{ size, object }
	{ }
	
	void Setup(
		StaticTextView text,
		const LetoFont_V1* font, 
		LetoColor_V1 text_color, 
		LetoColor_V1 back_color = BlackColor, 
		LetoTextStyle_V1 style = {1, 1});
	
	/**
	 * @brief Ужать размеры объекта до размеров текста
	 */
	void Shrink();

	/**
	 * @warning UI_Label не хранит в себе полноценный текст
	 * Он хранит только указатель на строку и её размер
	 * 
	 * Лучшего всего подходят обычные строковые литералы,
	 * поскольку их компилятор навсегда укладывает в rodata секцию
	 * 
	 * Чтобы использовать StaticText нужно гарантировать,
	 * что он будет жить на протяжении работы UI_Label
	 */
    void SetText(StaticTextView text);
	StaticTextView GetText() const;

	void SetFont(const LetoFont_V1* font);
	const LetoFont_V1* GetFont() const;

	void SetTextColor(LetoColor_V1 color);
	LetoColor_V1 GetTextColor() const;

	void SetBackroundColor(LetoColor_V1 color);
	LetoColor_V1 GetBackroundColor() const;

	void SetColorInverse(bool inverse);
	
	void SetStyle(LetoTextStyle_V1 style);
	LetoTextStyle_V1 GetStyle() const;

protected:
	void ObjectDraw(LetoScreen_V1* screen) override;

	/**
	 * @param[in] iterator Текстовый итератор
	 * @param[out] point Координата отрисовки строки текста
	 * @param[in] line Стартовая линия отрисовки
	 * @param[out] text Тест для отрисовки
	 */
	bool GetTextLine(StaticTextViewIterator& iterator, Point2_i& point, int& line, StaticTextView& text) const;
	int GetTextHeight() const;
	Point2_i GetTextAligning() const;
	
	void RefreshAlign() override;

private:
	StaticTextView label_text;

	RGBColor label_text_color = WhiteColor;
	RGBColor label_background_color = BlackColor;
	bool label_inverse = false;

	int text_line_height{};
	Point2_i align_offset{};

	LetoTextStyle_V1 label_style{1, 1};
	const LetoFont_V1* label_font = nullptr;
};

NEW_LETO_UI_END
