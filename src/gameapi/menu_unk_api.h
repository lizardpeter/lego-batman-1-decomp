#pragma once
// What other files use of gameapi/menu_unk.cpp.

#include "../nu2api/nucore/common.h"

struct menu_s;

extern "C" void MenuRememberCursor(menu_s *menu);
extern "C" menu_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
