#pragma once
// What other files use of gameapi/arcade_unk.cpp.

#include "../nu2api/nucore/common.h"

struct tbl;
struct ArcLevel;

ArcLevel *FUN_00648170(i32 *out, ArcLevel **tbl[]);
void Arcade_AIKilled(i32 p);
i32 Arcade_BothPlayersActive(void);
