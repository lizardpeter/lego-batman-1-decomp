#pragma once
// What other files use of nu2api/nufile/nufile_unk.cpp.

#include "../nucore/common.h"

struct nudathdr_s;

extern "C" nudathdr_s *NuDatOpen(char *filepath, variptr_u *buf, i32 *unused);
