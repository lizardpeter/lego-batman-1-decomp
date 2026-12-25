#pragma once
// What other files use of batman/hub_unk.cpp.

#include "../nu2api/nucore/common.h"

struct HubObjView;

void Hub_SetLevelSelectedCutscene(char *name);
i32 Hub_FindFreeCharacter(void);
void Unk_00496420(char *);
i32 Unk_00499190(void);
i32 Hub_CheckPlayerArea(HubObjView *o);
i32 Hub_CheckPlayerFlag(HubObjView *o);
void FUN_00499f20(i32 unused, i32 *a, i32 *b);
