#pragma once
// What other files use of nu2api/nu3d/unk_0069c950.cpp.

#include "../nucore/common.h"

struct ShaderObjView0069c9f0;
struct nushaderobjectbase_s;

extern "C" void NuShaderObjectBaseDestroy(nushaderobjectbase_s *shader);
void NuShaderObjectBaseUnInit(ShaderObjView0069c9f0 *s);
extern "C" void NuShaderObjectBaseSetWaterSpeed(f32 speed);
