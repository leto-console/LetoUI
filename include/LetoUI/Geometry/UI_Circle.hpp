/**
 * @file UI_Circle.hpp
 * @date Dec 14, 2026
 * @author Rakhimov T.
 */

#pragma once

#include "LetoUIExport.h"

#include <LetoUI/Base/UI_Object.hpp>

NEW_LETO_UI_BEGIN

class LETO_UI_EXPORT UI_Circle : public UI_Object
{
public:
	// Радиус и размер контура (при outline = 0 круг заливается)
	UI_Circle(Point2_i size = {}, UI_Object* parent = nullptr, int outline = 0);

	void SetOutline(int outline);
	constexpr int GetOutline() const { return outline; }

	void SetMainColor(LetoColor_V1 color);
    constexpr LetoColor_V1 GetMainColor() const { return color; }

protected:
	int outline{};
	LetoColor_V1 color{};

    void ObjectDraw(LetoScreen_V1* screen) override;
};

NEW_LETO_UI_END
