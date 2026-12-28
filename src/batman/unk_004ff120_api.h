#pragma once
// What other files use of batman/unk_004ff120.cpp.

#include "../nu2api/nucore/common.h"

struct DrawBeamObj;
struct WORLDINFO_s;
struct GIZMOBLOWUP_s;
struct GameObject_s;
struct GameObject_s;
struct GameObject_s;
struct nuvec_s;

void Transform_DrawBeam(DrawBeamObj *obj, nuvec_s *target);
void Unk_ResetGlowState(GameObject_s *o);
void Transform_DrawTarget(i32 type, i32 flag, nuvec_s *pos, f32 a, f32 b);
GameObject_s *Transform_TargettedByObj(void *target);
void FUN_00500590(WORLDINFO_s *world, GameObject_s *obj, i32 flag, f32 radius);
void GizmoBlowup_TransformDraw_Game(GIZMOBLOWUP_s *blowup);
