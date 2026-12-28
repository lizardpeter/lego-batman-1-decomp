#pragma once
// What other files use of gameapi/edtools/edfile_unk.cpp.

#include "../../nu2api/nucore/common.h"

struct nuvec_s;

extern "C" iptr edmainQueryLocVec(void);
extern "C" void EdFileReadNuVec(nuvec_s *out);
