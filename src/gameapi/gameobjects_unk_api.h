#pragma once
// What other files use of gameapi/gameobjects_unk.cpp.

#include "../nu2api/nucore/common.h"

struct SOCKPOSITION_s;
struct nuvec_s;

i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position);
