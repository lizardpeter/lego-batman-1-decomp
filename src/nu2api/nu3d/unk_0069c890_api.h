#pragma once
// What other files use of nu2api/nu3d/unk_0069c890.cpp.

#include "../nucore/common.h"

struct shader_uniform_record_s;

extern "C" shader_uniform_record_s *
NuShaderUniformGetByString(const char *name);
