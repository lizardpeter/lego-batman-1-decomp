// nu2api/nu3d: NuDeferredFilterGen (RTTI vtable 0x897e34; saga
// NuDeferredFilterGen.h, nupostfilter_generic.cpp). PC layout; file name by
// analogy with the nuprocesscolourfilter_gen.cpp anchor; unproven.

#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"

#include "../../batman/cnuconsole_unk_api.h"
#include "../../batman/pc/d3dCore.h"
#include "../nucore/numem_unk_api.h"
#include "../nucore/nupad_gen_api.h"
#include "../numath/nuvec4_unk_api.h"
#include "../nustreamprocess/nustreamprocess.h"
#include "nupostfilter_inl.h"
#include "nutex.h"
#include "pc/NuMovieGrab_PC_api.h"
#include "pc/nutex_pc_api.h"
#include "unk_006f3b70_api.h"
#include "unk_007040c0_api.h"

// GLOBAL: LEGOBATMAN 0x029f3e2c
nushaderprogram_s *g_unk029f3e2c; // copy program
// GLOBAL: LEGOBATMAN 0x029f3e48
nushaderprogram_s *g_unk029f3e48; // blur program

// FUNCTION: LEGOBATMAN 0x007080e0
NuDeferredFilterGen::NuDeferredFilterGen() {
  enabled = false;
  i38 = 0;
  f3c = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00708100
bool NuDeferredFilterGen::isEnabled() {
  return enabled && (first_light != 0 || light_count > 0);
}

// SYNTHETIC: LEGOBATMAN 0x00708120 NuDeferredFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00708140
void NuDeferredFilterGen::initResources() { resetAll(); }

// FUNCTION: LEGOBATMAN 0x00708150
void NuDeferredFilterGen::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x00708160
void NuDeferredFilterGen::initTextureResources(i32 width, i32 height) {
  for (i32 i = 0; i < 2; i++) {
    shadow_maps[i] = shadow_depth[i];
    PCGraphicsEffectTextureSetLowNibbles(shadow_depth[i], 0, 1);
    PCGraphicsEffectTextureSetWrapFields(shadow_depth[i], 3, 3);
    PCGraphicsEffectTextureSetSamplerExtra(shadow_depth[i], -1);
    PCGraphicsEffectTextureSetFilterFields(shadow_depth[i], 1, 1, 0);
  }
  i32 half = width / 2;
  i32 same = half == width;
  tex0c = !(b1c = same) ? g_unk029dcc08
                        : NuEffectTexCreate2D(half, height, 1, 0x21, 2);
  if (nuapi.unkcc != 0) {
    nueffecttex_s *tex = tex0c;
    i32 h = PCGraphicsEffectTextureHeight(tex);
    tex = tex0c;
    i32 w = PCGraphicsEffectTextureWidth(tex);
    tex10 = NuEffectTexCreate2D(w, h, 1, 0x21, 2);
  } else
    tex10 = 0;
  tex14 = tex0c;
  if (!b1c)
    tex18 = g_unk029dcc08;
  else
    tex18 = NuEffectTexCreate2D(0x200, 0x200, 4, 0x21, 2);
  levels = NuEffectTexGetLevels(tex18) > 4 ? 4 : NuEffectTexGetLevels(tex18);
  if (levels == 0)
    levels = 4;
}

// FUNCTION: LEGOBATMAN 0x00708280
void NuDeferredFilterGen::destroyTextureResources() {
  for (i32 i = 0; i < 2; i++) {
    if (shadow_color[i] != 0) {
      NuEffectTexDestroy(shadow_color[i]);
      shadow_color[i] = 0;
    }
    if (shadow_depth[i] != 0) {
      NuEffectTexDestroy(shadow_depth[i]);
      shadow_depth[i] = 0;
    }
  }
  tex14 = 0;
  tex10 = 0;
}

// FUNCTION: LEGOBATMAN 0x007082d0
void NuDeferredFilterGen::resetAll() {
  i38 = 0;
  i3c = 0;
  i40 = 0;
  i44 = 0;
  first_light = 0;
  lights = 0;
  light_count = 0;
}

extern "C" void PCDeviceSetPixelShader(void *shader);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;
void FUN_006e84a0();
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

// GLOBAL: LEGOBATMAN 0x0094e324
extern u8 PCDeviceStateCacheEnabled;
// GLOBAL: LEGOBATMAN 0x009d6b64
extern i32 g_unk009d6b64;
// GLOBAL: LEGOBATMAN 0x00851018
extern f64 g_unk00851018;
// GLOBAL: LEGOBATMAN 0x00851088
extern f64 g_unk00851088;
// GLOBAL: LEGOBATMAN 0x029f3e88
extern nushaderprogram_s *g_unk029f3e88;

static void Unk_BindSampled(nueffecttex_s *tex, u32 stage) {
  if (tex != 0) {
    u32 *s = PCGraphicsEffectTextureSampler(tex);
    if (PCDeviceSamplerInvalidation[stage][0] != s[0] ||
        PCDeviceSamplerInvalidation[stage][1] != s[1]) {
      PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(tex));
    }
  }
  PCGraphicsBindEffectTexture(tex, stage);
}

// Stand-in for 0x006fe540 (lives in numainfilter_gen_unk.cpp): gives the
// callers here its register convention.
static void Nu3dSetShaders(nushaderprogram_s *shaders) {
  if (shaders != 0) {
    if (g_nutex_029dcbec != shaders->vertex) {
      PCDeviceSetVertexShader(shaders->vertex);
      g_nutex_029dcbec = shaders->vertex;
    }
    if (g_nutex_029dcbf0 != shaders->pixel) {
      PCDeviceSetPixelShader(shaders->pixel);
      g_nutex_029dcbf0 = shaders->pixel;
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
}

struct DeferredLight7082f0 {
  i32 type; // 0x00
  char pad04[0x44 - 4];
  f32 f44, f48, f4c, f50;
  char pad54[0x58 - 0x54];
  f32 f58[16]; // 0x58
  u8 b98;      // 0x98
};
struct numtx_s;
void FUN_006ea560(char flag);
void FUN_006e84e0(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth,
                  char flag);
extern numtx_s numtx_identity;
// GLOBAL: LEGOBATMAN 0x029f3e50
extern nushaderprogram_s *g_unk029f3e50;
// GLOBAL: LEGOBATMAN 0x029f3e70
extern nushaderprogram_s *g_unk029f3e70;
// GLOBAL: LEGOBATMAN 0x029f3e74
extern nushaderprogram_s *g_unk029f3e74;
// GLOBAL: LEGOBATMAN 0x029f3e78
extern nushaderprogram_s *g_unk029f3e78;
// GLOBAL: LEGOBATMAN 0x029f3e7c
extern nushaderprogram_s *g_unk029f3e7c;
// GLOBAL: LEGOBATMAN 0x029f3e80
extern nushaderprogram_s *g_unk029f3e80;
// GLOBAL: LEGOBATMAN 0x029f3e84
extern nushaderprogram_s *g_unk029f3e84;

static __forceinline void DeferredSetOpaqueState() {
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
}

// FUNCTION: LEGOBATMAN 0x007082f0
void NuDeferredFilterGen::FUN_007082f0(DeferredLight7082f0 *light, bool first,
                                       nueffecttex_s *normal,
                                       nueffecttex_s *depth) {
  if (!first) {
    if (tex14 == tex0c) {
      tex14 = tex10;
    } else {
      tex14 = tex0c;
    }
  }
  bool use_stencil = b1c && light->type != 0;
  nueffecttex_s *previous = first ? 0 : (tex14 == tex0c ? tex10 : tex0c);
  FUN_006f4a80(tex14, (use_stencil ? depth : 0), 0);
  if (first) {
    NuMovieGrabClear(0x100, 0xff0000, 1.0f);
  } else if (light->type != 0) {
    DeferredSetOpaqueState();
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
    Nu3dSetShaders(g_unk029f3e2c);
    PCGraphicsEffectTextureSetFilterFields(previous, 1, 1, 0);
    Unk_BindSampled(previous, 0);
    FUN_006e84a0();
  }
  if (use_stencil) {
    FUN_006ea560(1);
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 1);
    PCDeviceSetRenderState(0x38, 8);
    PCDeviceSetRenderState(0xbd, 8);
    PCDeviceSetRenderState(0x36, 8);
    PCDeviceSetRenderState(0xbb, 7);
    PCDeviceSetRenderState(0x37, 1);
    PCDeviceSetRenderState(0xbc, 1);
    PCDeviceSetRenderState(0x39, 0xff);
    PCDeviceSetRenderState(0x3a, 0xff);
    PCDeviceSetRenderState(0x3b, 0xff);
    Nu3dSetShaders(g_unk029f3e50);
    FUN_00692d70(0x11, 0, 1, (i32)&numtx_identity);
    FUN_006e84e0((f32 *)light->f58, light->f48, light->f50, light->f4c,
                 light->f44, false);
    FUN_006ea560(0);
  }
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
  nushaderprogram_s *shaders;
  if (light->type == 0) {
    if (first) {
      shaders = g_unk029f3e70;
    } else {
      shaders = g_unk029f3e7c;
    }
  } else if (light->b98) {
    if (first) {
      shaders = g_unk029f3e78;
    } else {
      shaders = g_unk029f3e84;
    }
  } else {
    if (first) {
      shaders = g_unk029f3e74;
    } else {
      shaders = g_unk029f3e80;
    }
  }
  Nu3dSetShaders(shaders);
  PCGraphicsEffectTextureSetFilterFields(depth, 1, 1, 0);
  PCGraphicsEffectTextureSetFilterFields(normal, 1, 1, 0);
  for (i32 i = 0; i < 2; i++) {
    if (shadow_color[i] != 0) {
      PCGraphicsEffectTextureSetWrapFields(shadow_color[i], 3, 3);
      PCGraphicsEffectTextureSetSamplerExtra(shadow_color[i], -1);
    }
    if (shadow_depth[i] != 0) {
      PCGraphicsEffectTextureSetWrapFields(shadow_depth[i], 3, 3);
      PCGraphicsEffectTextureSetSamplerExtra(shadow_depth[i], -1);
    }
  }
  if (previous != 0) {
    PCGraphicsEffectTextureSetWrapFields(previous, 3, 3);
    PCGraphicsEffectTextureSetSamplerExtra(previous, 0);
    PCGraphicsEffectTextureSetFilterFields(previous, 1, 1, 0);
  }
  Unk_BindSampled(depth, 0);
  Unk_BindSampled(g_unk029dcc0c, 1);
  Unk_BindSampled(normal, 2);
  Unk_BindSampled(previous, 3);
  if (d3dCore.f750 != 0) {
    Unk_BindSampled(shadow_color[0], 4);
    Unk_BindSampled(shadow_color[1], 5);
  } else {
    Unk_BindSampled(shadow_maps[0], 4);
    Unk_BindSampled(shadow_maps[1], 5);
  }
  PCGraphicsBindEffectTexture(0, 6);
  PCGraphicsBindEffectTexture(0, 7);
  PCGraphicsBindEffectTexture(0, 8);
  if (light->type == 0) {
    DeferredSetOpaqueState();
    FUN_00706c90((char *)light, shaders);
    FUN_006e84a0();
  } else {
    if (use_stencil) {
      PCDeviceSetRenderState(0x16, 2);
      PCDeviceSetRenderState(0xb9, 0);
      PCDeviceSetRenderState(7, 0);
      PCDeviceSetRenderState(0x38, 3);
      PCDeviceSetRenderState(0x39, 1);
      PCDeviceSetRenderState(0x37, 2);
      PCDeviceSetRenderState(0x36, 1);
      PCDeviceSetRenderState(0x35, 1);
      PCDeviceSetRenderState(0x3a, 0xff);
      PCDeviceSetRenderState(0x3b, 0xff);
    } else {
      DeferredSetOpaqueState();
    }
    PCDeviceSetRenderState(0x16, 2);
    FUN_00706c90((char *)light, shaders);
    FUN_00692d70(0x11, 0, 1, (i32)&numtx_identity);
    FUN_006e84e0((f32 *)light->f58, light->f48, light->f50, light->f4c,
                 light->f44, use_stencil);
    PCDeviceSetRenderState(0x16, 1);
    DeferredSetOpaqueState();
    if (use_stencil) {
      PCDeviceSetRenderState(0x34, 0);
      FUN_006f4a80(tex14, 0, 0);
    }
  }
  for (i32 i = 0; i != 8; i++) {
    PCGraphicsBindEffectTexture(0, i);
  }
}

// FUNCTION: LEGOBATMAN 0x007089c0
void NuDeferredFilterGen::template_blurLuminanceMap() {
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  NuPostFilter::copy(tex18, 0, tex14, 0, g_unk029f3e2c, 0);
  NuPostFilter::blur7x7(tex18, 0, tex18, 1, 2, levels - 1, true, 1.0f,
                        g_unk029f3e48);
}

// FUNCTION: LEGOBATMAN 0x00708a40
void NuDeferredFilterGen::FUN_00708a40(nueffecttex_s *a, nueffecttex_s *b,
                                       nueffecttex_s *c) {
  nueffecttex_s *t2 = b;
  nueffecttex_s *t0 = c;
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  if (((char)PCDeviceStateCacheEnabled) == 0 || g_unk009d6b64 != 1) {
    PCDeviceSetRenderState(0xce, 0);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 6);
    g_unk009d6b64 = 1;
  }
  f32 v = 0.0f;
  if (f3c > 0.0f) {
    v = (f32)((f64)levels - 1.0);
  }
  Nu3dSetShaders(g_unk029f3e88);
  Unk_BindSampled(t0, 0);
  Unk_BindSampled(t2, 2);
  Unk_BindSampled(g_unk029dcc0c, 6);
  f32 data[4];
  f32 x = (f32)(f3c * 0.5);
  data[0] = x;
  data[1] = v;
  data[2] = f40;
  data[3] = f44;
  PCDeviceSetPixelShaderConstantsF(0xa0, data, 1);
  i32 n = b1c ? 1 : 2;
  PCGraphicsEffectTextureSetFilterFields(tex14, n, n, 0);
  Unk_BindSampled(tex14, 5);
  d3dCore.FUN_0052bb00(0, 1, 0);
  FUN_006e84a0();
  d3dCore.FUN_0052bb00(0, 0, 0);
  PCGraphicsBindEffectTexture(0, 5);
}

// FUNCTION: LEGOBATMAN 0x00708c80
void NuDeferredFilterGen::FUN_00708c80(nueffecttex_s *a, nueffecttex_s *b,
                                       nueffecttex_s *c) {
  for (i32 i = 0; i != 8; i++) {
    PCGraphicsBindEffectTexture(0, i);
  }
  for (i32 i = 0; i != light_count; i++) {
    Unk0073a920Item *item = lights[i];
    if (item->flag4 != 0) {
      FUN_00706d40((Unk706d40Light *)item, a, b, c);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00708ce0
static __declspec(noinline) u32 Unk_00708ce0(u32 value, u32 align) {
  return (value + align - 1) & ~(align - 1);
}

// Keeps Unk_00708ce0 alive and static: its callers are not known.
u32 Unk_InlineUser_00708ce0(u32 value, u32 align) {
  return Unk_00708ce0(value, align);
}

// GLOBAL: LEGOBATMAN 0x029f557c
extern i32 g_unk029f557c;

// FUNCTION: LEGOBATMAN 0x00708cf0
void NuWaitForOcclusionCalculation(void) {
  NuStreamProcessManager::WaitForJobs(g_unk029f557c);
}
