#pragma once
// What other files use of gameapi/screen_unk.cpp.

#include "../nu2api/nucore/common.h"

struct numtl_s;
struct nuvec_s;

void BackDrop_ResetColours(void);
void ScreenSpecialsDrawJitter(f32 alpha, i32 flag);
void KeepPointOnScreen(nuvec_s *position, nuvec_s *velocity);
numtl_s *GetPauseRndrMtl(void);
void Unk_005a63b0(char *);
