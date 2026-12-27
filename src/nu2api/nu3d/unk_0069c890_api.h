#pragma once
// What other files use of nu2api/nu3d/unk_0069c890.cpp.

#include "../nucore/common.h"

struct ShaderUniformRecord;

extern "C" ShaderUniformRecord *
NuShaderUniformGetByString(const char *name);
