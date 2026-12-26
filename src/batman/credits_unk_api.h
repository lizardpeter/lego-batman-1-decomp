#pragma once
// What other files use of batman/credits_unk.cpp.

#include "../nu2api/nucore/common.h"

struct CreditsObj_s;
struct WORLDINFO_s;

void MakeFreePlayModelList(i32 model1, i32 model2, i32 area, i32 level,
                           i32 mode);
void FUN_004abc30(CreditsObj_s *edi, char *esi, i32 flag);
void WorldInfo_Load(WORLDINFO_s *world);
void CreditsGetUnk004ab9e0(char *obj, i32 *out);
void FUN_004aba20(WORLDINFO_s *world);
