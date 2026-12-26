#pragma once
// What other files use of batman/unk_0048a7c0.cpp.

#include "../nu2api/nucore/common.h"

struct WORLDINFO_s;
struct GIZMOSYS_s;
struct nuvec_s;

i32 GizmoSys_SetBestBoltTarget(GIZMOSYS_s *system, WORLDINFO_s *world,
                               char *object, nuvec_s *position,
                               nuvec_s *direction, f32 radius,
                               f32 range_squared, i32 directional, i32 planar,
                               i32 bolt_id);
void Unk0048af80(void *unused, char *obj);
