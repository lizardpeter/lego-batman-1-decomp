#pragma once
// What other files use of gameapi/unk_00639330.cpp.

#include "../nu2api/nucore/common.h"

struct CONTEXTOPPONENT_s;
struct GameObject_s;

void SelectOpponent(GameObject_s *obj, f32 range, f32 extra_radius, i32 mode,
                    i32 gizmo_first, CONTEXTOPPONENT_s *ctx, u32 flags);
