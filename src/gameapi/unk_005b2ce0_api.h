#pragma once
// What other files use of gameapi/unk_005b2ce0.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct SPINNER_s;
struct WORLDINFO_s;
struct nuvec_s;

i32 GizSpinner_LookAtPos(GameObject_s *object, nuvec_s *position);
void GizSpinner_PushFail(GameObject_s *object, SPINNER_s *unused);
i32 FUN_005b46a0(SPINNER_s *spinner, i32 context);
i32 GizSpinner_FillRingPoints(SPINNER_s *obj, nuvec_s *out, nuvec_s *out2);
SPINNER_s *GizSpinner_Find(WORLDINFO_s *world, nuvec_s *position,
                           i32 include_pushed);
f32 GizSpinner_GetNearestTargetPoint(SPINNER_s *spinner, nuvec_s *origin,
                                     nuvec_s *position, nuvec_s *direction,
                                     i32 check_direction);
