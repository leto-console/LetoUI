/**
 * @file UI_Rectangle.hpp
 * @date Dec 20, 2026
 * @author Rakhimov T.
 */

#pragma once

#include "LetoUIExport.h"

#include <LetoUI/Base/UI_Object.hpp>

NEW_LETO_UI_BEGIN

class LETO_UI_EXPORT UI_Rectangle : public UI_Object
{
public:
	// Радиус и размер контура (при outline = 0 круг заливается)
	UI_Rectangle(Point2_i size = {}, UI_Object* parent = nullptr, int border_outline = 0, int border_radius = 0);

	void SetBorderOutline(int border_outline);
	constexpr int GetBorderOutline() const { return border_outline; }

    void SetBorderRadius(int border_radius);
	constexpr int GetBorderRadius() const { return border_radius; }

    void SetColor(LetoColor_V1 main_color, LetoColor_V1 border_color);

	void SetMainColor(LetoColor_V1 main_color);
    constexpr LetoColor_V1 GetMainColor() const { return main_color; }

    void SetBorderColor(LetoColor_V1 border_color);
    constexpr LetoColor_V1 GetBorderColor() const { return border_color; }

protected:
	int border_outline{};
    int border_radius{};

	LetoColor_V1 main_color{};
	LetoColor_V1 border_color{};

    void ObjectDraw(LetoScreen_V1* screen) override;
};

NEW_LETO_UI_END
