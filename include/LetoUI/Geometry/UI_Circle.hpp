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
protected:
	int radius{}, outline{};

	LetoColor_V1 color;

public:
	// Радиус и размер контура (при outline = 0 круг заливается)
	UI_Circle(Point2_i size = {}, UI_Object* parent = nullptr, int outline = 0);

	void SetOutline(int outline);
	int GetOutline() const { return outline; }

	void SetColor(LetoColor_V1 color);
    LetoColor_V1 GetColor() const { return color; }

protected:
    void ObjectDraw(LetoScreen_V1* screen) override;
};

NEW_LETO_UI_END
