/**
 * @file UI_Object.hpp
 * @date Nov 15, 2026
 * @author Rakhimov T.
 */

#pragma once

#include "LetoUIExport.h"

#include <cstdint>

#include <Data/Point2.hpp>
#include <Data/Rect.hpp>
#include <Data/List.hpp>

#include <LetoABI/AppEventSources.h>
#include <LetoABI/AppEvent.h>
#include <LetoAPI_V1/LetoAPI_V1.h>

#define NEW_LETO_UI_BEGIN namespace LetoNewUI {
#define NEW_LETO_UI_END	}
#define NEW_LETO_UI_USING using namespace LetoNewUI;

NEW_LETO_UI_BEGIN

/**
 * @brief UI event identifiers.
 * @note For all UI events, AppEvent::payload points to the originating
 *       UI_Object (the object whose state changed).
 */
enum UI_Events
{
	UIE_NONE = 0,

	UIE_ON_ENABLE,				///< UI object is enabled (by Enable), data: UID_TRUE | UID_FALSE
	UIE_ON_SHOW,				///< UI object is visible (by Show), data: UID_TRUE | UID_FALSE
	UIE_ON_SELECT,				///< UI object is selected (by Select), data: UID_TRUE | UID_FALSE
	UIE_ON_HOVER,				///< UI object is hovered (by Select), data: UID_TRUE | UID_FALSE
	UIE_ON_MOVE,				///< UI object is moved (by SetPosition)
	UIE_ON_RESIZE,				///< UI object is resized (by SetSize)
};

enum UI_DataFlag
{
	UID_ANY_DATA 	= 0,				///< Any UI data
	UID_FROM_PARENT = (1u << 0),		///< UI event from parent to childs
	UID_FROM_CHILD 	= (1u << 1),		///< UI event from child to parent
	UID_FALSE 		= (1u << 2),		///< UI data `false`
	UID_TRUE 		= (1u << 3),		///< UI data `true`
};

class LETO_UI_EXPORT UI_Object
{
protected:
	enum
	{
		UIF_ENABLED,		///< Object enabled flag
		UIF_VISIBLE,		///< Object visible flag
		UIF_SELECTED, 		///< Object selected flag
		UIF_HOVERED, 		///< Object hovered flag
	};

	void SendUIEvent(uint16_t event, uint32_t data = UID_ANY_DATA) 
	{
		OnEvent({ AE_UserInterface, event, data, this });
	}

	bool IsUIEvent(const AppEvent& check_event) const 
	{ 
		return check_event.source == AE_UserInterface; 
	}

	bool IsUIEvent(const AppEvent& check_event, uint16_t event_id, uint32_t event_data = UID_ANY_DATA) const
	{
		return IsUIEvent(check_event) && check_event.id == event_id && (check_event.data & event_data) == event_data;
	}

	bool IsUIEventOwn(const AppEvent& check_event, uint16_t event_id, uint32_t event_data = UID_ANY_DATA) const
	{
		return IsUIEvent(check_event, event_id, event_data) &&
			(check_event.data & (UID_FROM_PARENT | UID_FROM_CHILD)) == 0;
	}

public:
	UI_Object(Point2_i size = {}, UI_Object* parent = nullptr) 
		: object_rect{ {}, size }, parent{ parent }
	{ 
		if (parent) childs.init_allocator(parent->GetAllocator());
		Show();
	}
	virtual ~UI_Object() = default;

	constexpr const LetoAllocator_V1* GetAllocator() const
	{
		return childs.get_allocator();
	}

	constexpr const UI_Object* GetParent() const
	{
		return parent;
	}
		
	void Enable(bool enable) 
	{ 
		if (SetFlag(UIF_ENABLED, enable))
		{
			SendUIEvent(UIE_ON_ENABLE, enable ? UID_TRUE : UID_FALSE);
			Invalidate();
		}
	}
	void Enable() 			{ Enable(true); }
	void Disable() 			{ Enable(false); }
	bool IsEnabled() const 	{ return CheckFlag(UIF_ENABLED); }
	
	void Show(bool show) 
	{ 
		if (SetFlag(UIF_VISIBLE, show))
		{
			SendUIEvent(UIE_ON_SHOW, show ? UID_TRUE : UID_FALSE);
			Invalidate();
		}
	}
	void Show() 			{ Show(true); }
	void Hide() 			{ Show(false); }
	bool IsVisible() const	{ return CheckFlag(UIF_VISIBLE); }

	void Select(bool select)
	{
		if (SetFlag(UIF_SELECTED, select))
		{
			SendUIEvent(UIE_ON_SELECT, select ? UID_TRUE : UID_FALSE);
			Invalidate();
		}
	}
	void Select() 			{ Select(true); }
	void Unselect() 		{ Select(false); }
	bool IsSelected() const { return CheckFlag(UIF_SELECTED); }

	void Hover(bool hover)
	{
		if (SetFlag(UIF_HOVERED, hover))
		{
			SendUIEvent(UIE_ON_HOVER, hover ? UID_TRUE : UID_FALSE);
			Invalidate();
		}
	}
	void Hover() 			{ Hover(true); }
	void Unhover() 			{ Hover(false); }
	bool IsHovered() const 	{ return CheckFlag(UIF_HOVERED); }

	Rect_i GetRect() const { return object_rect; }

	void SetPosition(Point2_i pos) 
	{ 
		if (object_rect.pos != pos)
		{
			object_rect.pos = pos;
			SendUIEvent(UIE_ON_MOVE);
			Invalidate();
		}
	}
	constexpr Point2_i GetPosition() const { return object_rect.pos; }
	
	void SetSize(Point2_i size) 
	{ 
		if (object_rect.size != size)
		{
			object_rect.size = size;
			SendUIEvent(UIE_ON_RESIZE);
			Invalidate();
		}
	}
	constexpr Point2_i GetSize() const { return object_rect.size; }

	constexpr bool InRect(const Rect_i& rect) const
	{
		return object_rect.In(rect);
	}

	List<UI_Object*>& GetChilds()
	{
		return childs;
	}

	const List<UI_Object*>& GetChilds() const
	{
		return childs;
	}
	
	/**
	 * @brief Обновить область на экране
	 */
	void InvalidateRect(const Rect_i& rect);

	/**
	 * @brief Обновить объект на экране
	 */
	void Invalidate();

	/**
	 * @brief Главная функция отрисовки
	 */
	void Draw(LetoScreen_V1* screen);
	
	/**
	 * @brief Главная функция фоновой обработки
	 */
	void Loop();
	
	/**
	 * @brief Главная функция обработки событий
	 */
	bool OnEvent(const AppEvent& event);
	
protected:
	virtual void ObjectDraw(LetoScreen_V1* screen) { (void)screen; };
	virtual void ObjectLoop() { };
	virtual bool ObjectOnEvent(const AppEvent& event) { (void)event; return false; };
	
	/**
	 * @brief Добавить дочерний объект
	 * @note Добавленный объект будет отрисован на самом переднем плане
	 */
	UI_Object& AddChild(UI_Object* child, bool enable = false)
	{
		if (!child || (child->GetParent() && child->GetParent() != this))
			return *this;
		if (enable) child->Enable(true);
		childs.push_back(child);
		Invalidate();
		return *this;
	}
	
	/**
	 * @brief Удалить дочерний объект
	 */
	UI_Object& RemoveChild(UI_Object* child)
	{
		if (!child || (child->GetParent() && child->GetParent() != this)) 
			return *this;
		childs.remove(child);
		Invalidate();
		return *this;
	}

	/**
	 * @brief Обработка событий дочерними объектами
	 */
	bool OnEventChilds(const AppEvent& event);
			
	/**
	 * @brief Обработка событий дочерними объектами
	 */
	bool OnEventParent(const AppEvent& event);

	/**
	 * @return Флаг изменился
	 */
	bool SetFlag(uint8_t flag, bool state);
	
	bool CheckFlag(uint8_t flag) const;

private:
	uint32_t flags{ };
	Rect_i object_rect{};

	UI_Object* parent{ };
	List<UI_Object*> childs;

	void InvalidateRect();
};

NEW_LETO_UI_END
