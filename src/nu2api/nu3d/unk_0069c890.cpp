// nu2api/nu3d/unk_0069c890.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "unk_0069c890_api.h"

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "shader_uniforms.h"

// FUNCTION: LEGOBATMAN 0x0069c890
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#include <string.h>

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nushader.h


// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shaderSemantics.cpp
// FUNCTION: LEGOBATMAN 0x0069c8b0
extern "C" ShaderUniformRecord *NuShaderUniformGetByString(const char *name) {
  i32 i;
  for (i = 0; i < 118; ++i) {
    if ((ShaderUniformRecords[i].fragment_name != NULL &&
         strcmp(ShaderUniformRecords[i].fragment_name, name) == 0) ||
        (ShaderUniformRecords[i].vertex_name != NULL &&
         strcmp(ShaderUniformRecords[i].vertex_name, name) == 0)) {
      return &ShaderUniformRecords[i];
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0069ca30
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0069cad0
static f32 NuCosApprox(i32 angle);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069c890(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}
