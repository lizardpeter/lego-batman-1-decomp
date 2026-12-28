#pragma once
// What other files use of gameapi/unk_006320d0.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct EntryList00632630;
struct List006326a0;
struct RailSys00632230;

i32 RailSys_CreateRailCreature(RailSys00632230 *sys, char *obj, i32 arg);
void Rail_SetRailSpecial(EntryList00632630 *list, iptr index, u32 *pos);
void Rail_SetJump(List006326a0 *list, iptr index, i32 on);
i32 Rail_GetRailId(List006326a0 *list, GameObject_s *e);
