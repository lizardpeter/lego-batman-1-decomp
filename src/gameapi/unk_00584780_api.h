#pragma once
// What other files use of gameapi/unk_00584780.cpp.

#include "../nu2api/nucore/common.h"

struct AddPartParams;
struct NUGSCN_s;
struct PART_s;

void NuPartSetSeed(u32 seed);
void PartRandomizeSeedsUnk(char *p);
void PartsRunCallback_005845c0(f32);
void KillPart(PART_s *part, i32 reason);
void KillPartsByScene(void *scene);
i32 edpartLoadPage(char *path, i8 mode, NUGSCN_s *scene);
PART_s *AddPart(AddPartParams *parameters);
void Unk_00588c70(char *);
