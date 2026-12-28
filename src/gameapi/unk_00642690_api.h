#pragma once
// What other files use of gameapi/unk_00642690.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct SUPERCARRYSLOT;

SUPERCARRYSLOT *SuperCarry_FindCoopCarryByObj(GameObject_s *key);
u32 FUN_00642c00(char *obj, void *special, u16 target, f32 *out, f32 *out2,
                 i16 *rot, f32 *size);
i32 SuperCarry_BlowUp(iptr key, i32 arg);
void FUN_00643ec0(char *obj, i32 mode);
