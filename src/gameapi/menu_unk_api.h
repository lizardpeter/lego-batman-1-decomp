#pragma once
// What other files use of gameapi/menu_unk.cpp.

#include "../nu2api/nucore/common.h"

struct MENU_s;

extern "C" void MenuRememberCursor(MENU_s *menu);
extern "C" MENU_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
