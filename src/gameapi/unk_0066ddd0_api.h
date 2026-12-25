#pragma once
// What other files use of gameapi/unk_0066ddd0.cpp.

#include "../nu2api/nucore/common.h"

struct GAMEANIMOBJ_s;
struct GAMEANIMSET_s;

i32 GizmoFileReadGameAnimSet(GAMEANIMSET_s *set, char *world,
                             void (*read_data)(GAMEANIMOBJ_s *, u8), u8 version,
                             char *prefix, char *suffix);
