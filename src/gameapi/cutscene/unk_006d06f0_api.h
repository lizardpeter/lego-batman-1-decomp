#pragma once
// What other files use of gameapi/cutscene/unk_006d06f0.cpp.

#include "../../nu2api/nucore/common.h"

struct CutDtorInst_s;
struct CutEndInst_s;

void FUN_006d1200(CutEndInst_s *inst);
extern "C" void instNuGCutSceneDestroy(CutDtorInst_s *inst);
