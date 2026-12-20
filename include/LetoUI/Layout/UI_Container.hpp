/**
 * @file UI_Container.hpp
 * @date Nov 17, 2026
 * @author Rakhimov T.
 */

#pragma once

#include "LetoUIExport.h"

#include <LetoAPI_V1/LetoAPI_V1.h>

#include <LetoUI/Base/UI_Object.hpp>
#include <LetoUI/Input/UI_ButtonCatcher.hpp>
#include <LetoUI/Input/UI_EncoderCatcher.hpp>
#include <LetoUI/Layout/UI_Alignable.hpp>

#include <Input/SystemInputID.hpp>

NEW_LETO_UI_BEGIN

enum class UI_OrientationType
{
	Vertical = 1,
	Horizontal,
};

class LETO_UI_EXPORT UI_Container : public UI_Alignable
{
public:
	UI_Container(Point2_i size, UI_Object* parent, UI_OrientationType type);

	void SetMargin(int margin);
	int GetMargin() const { return margin; }

	UI_OrientationType GetOrientationType() const { return type; }

	void AddLayer(UI_Object* layer, bool enable = false)
	{
		if (!layer || (layer->GetParent() && layer->GetParent() != this)) 
			return;
		if (enable) layer->Enable();
		layers.push_back(layer);
		RefreshAlign();
		Invalidate();
	}
	
	UI_Container& operator<<(UI_Object* layer)
	{
		AddLayer(layer);
        return *this;
	}

	List<UI_Object*>& GetLayers()
	{
		return layers;
	}

	const List<UI_Object*>& GetLayers() const
	{
		return layers;
	}

protected:	
	enum class UI_ContainerAlign
	{
		Begin = 1,		///< Align to begin of layer
		Center,			///< Align to center of layer
		End				///< Align to end of layer
	};
	
	int& GetAxis(Point2_i& p, bool inverse = false) const
	{
		return (type == UI_OrientationType::Vertical) == !inverse ? p.y : p.x;
	}
	
	int GetAxis(const Point2_i& p, bool inverse = false) const
	{
		return (type == UI_OrientationType::Vertical) == !inverse ? p.y : p.x;
	}

	virtual void GetLength(int& before, int& after) const;

	UI_ContainerAlign GetContainerAlign(bool inverse = false) const
	{
		UI_ContainerAlign align = UI_ContainerAlign::Begin;
		if ((type == UI_OrientationType::Vertical) == !inverse)
		{
			if (GetYAlign() == UI_YAlign::CENTER)
				align = UI_ContainerAlign::Center;
			else if (GetYAlign() == UI_YAlign::BOTTOM)
				align = UI_ContainerAlign::End;
		}
		else
		{
			if (GetXAlign() == UI_XAlign::CENTER)
				align = UI_ContainerAlign::Center;
			else if (GetXAlign() == UI_XAlign::RIGHT)
				align = UI_ContainerAlign::End;
		}
		return align;
	}

	void RefreshAlign() override;
	
	void ObjectDraw(LetoScreen_V1* screen) override;

	bool ObjectOnEvent(const AppEvent& event) override;
	
	void ObjectLoop() override;
		
private:
	UI_OrientationType type;
	List<UI_Object*> layers;
	uint32_t margin{ 2 };
};

NEW_LETO_UI_END
