#pragma once
// What other files use of batman/unk_004e26d0.cpp.

#include "../nu2api/nucore/common.h"

struct Unk_004e29d0_Obj;
struct numtx_s;

i32 Unk_ReturnZero_004e3370(void);
i32 Unk_004e3380(void);
void FUN_004e2810(u8 *desc, u8 *target, u8 *owner);
void FUN_004e29d0(Unk_004e29d0_Obj *obj);
void FUN_004e2b10(char *owner, numtx_s *src, char *hit, f32 scale);
void FUN_004e3060(char *actor, char *state, char *src, char *desc, f32 amount,
                  char *limit, u32 index);
