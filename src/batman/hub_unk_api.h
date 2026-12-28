#pragma once
// What other files use of batman/hub_unk.cpp.

#include "../nu2api/nucore/common.h"

struct WORLDINFO_s;
struct WORLDINFO_s;

void Hub_SetLevelSelectedCutscene(char *name);
i32 Hub_GetRandomCharType(void);
void Unk_00496420(char *);
i32 Unk_00499190(void);
i32 Hub_CheckPlayerArea(WORLDINFO_s *o);
i32 Hub_CheckPlayerFlag(WORLDINFO_s *o);
void FUN_00499f20(iptr unused, i32 *a, i32 *b);
void FUN_00495d20(WORLDINFO_s *wi, i32 unused);
void Unk_00497e30(WORLDINFO_s *wi);
void Unk_00497e90(WORLDINFO_s *wi);
void Hub_Reset(WORLDINFO_s *wi);
void Hub_Init(WORLDINFO_s *wi);
void Hub_Update(WORLDINFO_s *world);
void Hub_Draw3D(WORLDINFO_s *world);
void Hub_DrawPanel(WORLDINFO_s *world);
