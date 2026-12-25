#pragma once
// What other files use of nu2api/nu3d/unk_00702160.cpp.

#include "../nucore/common.h"

struct nuvec_s;

extern "C" i32 NuIrradianceApply(void *obj, nuvec_s *pv, nuvec_s *pout,
                                 nuvec_s *paxes);
