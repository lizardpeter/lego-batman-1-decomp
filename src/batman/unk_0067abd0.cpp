// batman/unk_0067abd0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "displaymaterials.h"
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "worldmap.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0067abd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067abd0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// GLOBAL: LEGOBATMAN 0x00968de4
extern i16 g_unk00968de4;

static __forceinline u32 RingColour(numtl_s *mtl, u8 bl, u8 g, u8 r, u8 al) {
  i32 dyn = DynamicMaterialManager::IsDynamicMaterial(mtl);
  if (mtl != 0 && !dyn) {
    bl = (u8)(r * mtl->diffuse_r);
    g = (u8)(r * mtl->diffuse_g);
    r = (u8)(r * mtl->diffuse_b);
  }
  return ((al << 8 | r) << 8 | g) << 8 | bl;
}

// FUNCTION: LEGOBATMAN 0x0067abf0
void WorldMapBase::RenderPointerSprite(f32 scale, f32 alpha) {
  if (pointer_scene != 0) {
    VuVec a = pointer_pos;
    f32 r = info.pointer_radius;
    a.x = a.x - (f64)r / GetDisplayAspectRatio();
    VuVec b = pointer_pos;
    a.y = a.y - info.pointer_radius;
    a.z = 0.0f;
    a.w = 0.0f;
    f32 r2 = info.pointer_radius;
    b.x = b.x + (f64)r2 / GetDisplayAspectRatio();
    b.y = info.pointer_radius + b.y;
    b.z = 1.0f;
    b.w = 1.0f;
    u8 base = (u8)(alpha * 255.0);
    static const f32 tbl[3] = {1.0f, 0.5f, 0.8f};
    f64 sc = scale * 128.0;
    for (i32 i = 0; i < 3; i++) {
      f32 d = depth;
      numtl_s *mtl = pointer_mtls[i];
      RenderRectangle(a, b,
                      RingColour(mtl, base, base, base,
                                 (i16)(i64)(tbl[i] * sc) / g_unk00968de4),
                      pointer_mtls[i], d, angles[i]);
    }
  }
}
