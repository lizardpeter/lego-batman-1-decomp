#pragma once
// What other files use of batman/unk_0042dc90.cpp.

#include "../nu2api/nucore/common.h"

struct AISYS_s;
struct Unk0042AiSys;
struct Unk42de40;
struct Unk42e480;

void Players_Init(void);
void InitAICreatures(AISYS_s *system);
void DropInOutCode(Unk42de40 *o);
f32 FUN_0042e480(Unk42e480 *o);
i32 PlayersDropInOut(void);
