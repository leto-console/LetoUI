/**
 * @file UI_Clonable.hpp
 * @date Dec 20, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <type_traits>

#include <LetoUI/Base/UI_Object.hpp>

NEW_LETO_UI_BEGIN

template <typename UI_Element>
class UI_Clonable
{
    //static_assert(std::is_base_of<UI_Object, UI_Element>::value);
public:
    UI_Clonable() = default;

    constexpr UI_Element* Clone() const { return new(self()->GetAllocator()) UI_Element{*self()}; }

protected:
	UI_Element*	        self()			{ return static_cast<UI_Element*>(this); }
	UI_Element const*	self() const	{ return static_cast<UI_Element const*>(this); }
};

NEW_LETO_UI_END
