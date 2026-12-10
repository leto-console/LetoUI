/**
 * @file UI_Root.hpp
 * @date Dec 10, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <LetoUI/Base/UI_Object.hpp>
#include <LetoAPI_V1/Globals/LetoAllocator_V1.h>

NEW_LETO_UI_BEGIN

/**
 * @brief Корневной UI_Object
 */
class UI_Root : public UI_Object
{
public:
    UI_Root(const LetoAllocator_V1* allocator)
    {
        GetChilds().init_allocator(allocator);
        Enable(true);
    }
};

NEW_LETO_UI_END
