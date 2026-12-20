#include "UI_Label.hpp"

#include <LetoFunctions/Draw.hpp>
#include <LetoFunctions/Font.hpp>

#include <cstring>

#define __MIN__(x, y) (((x) < (y)) ? (x) : (y))

NEW_LETO_UI_USING

void UI_Label::ObjectDraw(LetoScreen_V1 *screen)
{
    LetoColor_V1 text_clr = GetTextColor();
    LetoColor_V1 back_clr = GetBackroundColor();

    StaticTextViewIterator iter = label_text;
    Point2_i text_pos{};
    int line{};
    StaticTextView text;

    while(GetTextLine(iter, text_pos, line, text))
    {
        leto::graphics::DrawString(screen, GetPosition() + text_pos + GetTextAligning(), text, label_font, text_clr, back_clr, label_style);
    }
}

Point2_i UI_Label::GetTextAligning() const
{
    Point2_i aligning{};

    switch (GetYAlign())
    {
    case UI_YAlign::CENTER:
        aligning.y = (GetSize().y - text_line_height) / 2;
        break;
    case UI_YAlign::BOTTOM:
        aligning.y = (GetSize().y - text_line_height);
        break;
    }

    return aligning;
}

bool UI_Label::GetTextLine(StaticTextViewIterator& iterator, Point2_i& point, int& line, StaticTextView& text) const
{
    if (!iterator) return false;
    StaticTextViewIterator start = iterator;
    
    const int text_height = leto_api_v1->Font->GetHeight(label_font);
    const int label_width = GetSize().x;

    const char* mask = " ,.!?\n";
    size_t new_line_pos = strcspn(iterator.ConstChar(), "\n");
    size_t text_pos = strcspn(iterator.ConstChar(), mask);

    int text_width = leto::graphics::GetTextWidth(start.substr(0, text_pos + 1), label_font, label_style);
    iterator = start + (text_pos + 1);

    if (new_line_pos != text_pos || text_pos == iterator.Capacity())
    {
        while (iterator && text_width < label_width)
        {
            new_line_pos = strcspn(iterator.ConstChar(), "\n");
            size_t add_pos = strcspn(iterator.ConstChar(), mask);
            int new_width = leto::graphics::GetTextWidth(start.substr(0, text_pos + add_pos + 1), label_font, label_style);

            if (new_width < label_width)
            {
                if (new_line_pos != add_pos || add_pos == iterator.Capacity())
                {
                    text_pos += (add_pos + 1);
                    text_width = new_width;
                    iterator = start + (text_pos + 1);
                }
                else
                {
                    iterator++;
                    break;
                }
            }
            else
                break;
        }
    }

    text = start.substr(0, text_pos + 1);

    Rect_i text_rect{ {}, { text_width, text_height } };
    Point2_i new_offset = AlignRect(text_rect);

    point.x = new_offset.x;
    point.y = line * (text_height + __MIN__(label_style.line_spacing, 1));
    line += 1;

    return true;
}

int UI_Label::GetTextHeight() const
{
    StaticTextViewIterator iter = label_text;
    Point2_i point{};
    int line{1};
    StaticTextView text;

    while(GetTextLine(iter, point, line, text));
    return point.y;
}

void UI_Label::RefreshAlign()
{
	//int text_width = leto::graphics::GetTextWidth(label_text, label_font, label_style);
    //int text_height = leto::font::GetHeight(label_font);
	//
	//Rect_i text_rect{ align_offset, { text_width, text_height } };
	//Point2_i new_offset = AlignRect(text_rect);
	//
	//if (new_offset != align_offset)
	//{
	//	text_rect.pos += GetPosition();
	//	InvalidateRect(text_rect);
	//}
	//
	//text_rect.pos = align_offset = new_offset;
	//text_rect.pos += GetPosition();
	//InvalidateRect(text_rect);

    text_line_height = GetTextHeight();
    Invalidate();
}

void UI_Label::Setup(StaticTextView text, const LetoFont_V1 *font, LetoColor_V1 text_color, LetoColor_V1 back_color, LetoTextStyle_V1 style)
{
    SetText(text);
    SetFont(font);
    SetTextColor(text_color);
    SetBackroundColor(back_color);
    SetStyle(style);
}

void UI_Label::Shrink()
{
    Point2_i size;
    size.x = leto::graphics::GetTextWidth(label_text, label_font, label_style);
    size.y = leto::font::GetHeight(label_font);
    SetSize(size);
}

void UI_Label::SetText(StaticTextView text)
{
    if (text != label_text)
    {
        label_text = text;
        RefreshAlign();
        Invalidate();
    }
}

StaticTextView UI_Label::GetText() const
{
    return label_text;
}

void UI_Label::SetFont(const LetoFont_V1 *font)
{
    if (font)
    {
        label_font = font;
        RefreshAlign();
        Invalidate();
    }
}

const LetoFont_V1 *UI_Label::GetFont() const
{
    return label_font;
}

void UI_Label::SetTextColor(LetoColor_V1 color)
{
    if (label_text_color != color)
    {
        label_text_color = color;
        Invalidate();
    }
}

LetoColor_V1 UI_Label::GetTextColor() const
{
    return label_inverse ? label_background_color : label_text_color;
}

void UI_Label::SetBackroundColor(LetoColor_V1 color)
{
    if (label_background_color != color)
    {
        label_background_color = color;
        Invalidate();
    }
}

LetoColor_V1 UI_Label::GetBackroundColor() const
{
    return label_inverse ? label_text_color : label_background_color;
}

void UI_Label::SetColorInverse(bool inverse)
{
    if (label_inverse != inverse)
    {
        label_inverse = inverse;
        Invalidate();
    }
}

void UI_Label::SetStyle(LetoTextStyle_V1 style)
{
    if (memcmp(&label_style, &style, sizeof(LetoTextStyle_V1)) != 0)
    {
        label_style = style;
        RefreshAlign();
        Invalidate();
    }
}

LetoTextStyle_V1 UI_Label::GetStyle() const
{
    return label_style;
}
