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
#include "nutex.h"
#include "pc/NuMovieGrab_PC_api.h"
#include "pc/nutex_pc_api.h"
#include "unk_006f3b70_api.h"
#include "unk_007040c0_api.h"

struct nushaderprogram_s;

struct NuPostFilter {
  static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                   i32 dst_level, nushaderprogram_s *program,
                   nueffecttex_s *extra);
  static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);
};

// GLOBAL: LEGOBATMAN 0x029f3e2c
extern nushaderprogram_s *g_unk029f3e2c; // copy program
// GLOBAL: LEGOBATMAN 0x029f3e48
extern nushaderprogram_s *g_unk029f3e48; // blur program

struct NuPostFilterGen {
  virtual ~NuPostFilterGen() {}
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
  i32 program;  // 0x08
};

struct NuDeferredFilterGen : NuPostFilterGen {
  NuDeferredFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void resetAll();
  virtual bool isEnabled();
  virtual void template_blurLuminanceMap(); // 9
  void FUN_007082f0(struct DeferredLight7082f0 *light, bool first,
                    nueffecttex_s *normal, nueffecttex_s *depth);

  nueffecttex_s *tex0c;    // 0x0c
  nueffecttex_s *i10;      // 0x10
  nueffecttex_s *i14;      // 0x14
  nueffecttex_s *tex18;    // 0x18
  u8 b1c;                  // 0x1c
  nueffecttex_s *tex20[2]; // 0x20
  nueffecttex_s *tex28[2]; // 0x28
  nueffecttex_s *tex30[2]; // 0x30
  i32 i38;                 // 0x38
  union {
    i32 i3c; // 0x3c, zeroed as an int in resetAll
    f32 f3c; // and as a float in the ctor
  };
  i32 i40;                     // 0x40
  i32 i44;                     // 0x44
  i32 dynamic_light_count;     // 0x48
  i32 i4c;                     // 0x4c
  i32 deferred_geometry_count; // 0x50
};

// FUNCTION: LEGOBATMAN 0x007080e0
NuDeferredFilterGen::NuDeferredFilterGen() {
  enabled = false;
  i38 = 0;
  f3c = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x00708100
bool NuDeferredFilterGen::isEnabled() {
  return enabled && (dynamic_light_count != 0 || deferred_geometry_count > 0);
}

// SYNTHETIC: LEGOBATMAN 0x00708120 NuDeferredFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00708140
void NuDeferredFilterGen::initResources() { resetAll(); }

// FUNCTION: LEGOBATMAN 0x00708150
void NuDeferredFilterGen::destroyResources() {}

// FUNCTION: LEGOBATMAN 0x00708160
void NuDeferredFilterGen::initTextureResources(i32 width, i32 height) {
  for (i32 i = 0; i < 2; i++) {
    tex30[i] = tex20[i];
    PCGraphicsEffectTextureSetLowNibbles(tex20[i], 0, 1);
    PCGraphicsEffectTextureSetWrapFields(tex20[i], 3, 3);
    PCGraphicsEffectTextureSetSamplerExtra(tex20[i], -1);
    PCGraphicsEffectTextureSetFilterFields(tex20[i], 1, 1, 0);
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
    i10 = NuEffectTexCreate2D(w, h, 1, 0x21, 2);
  } else
    i10 = 0;
  i14 = tex0c;
  if (!b1c)
    tex18 = g_unk029dcc08;
  else
    tex18 = NuEffectTexCreate2D(0x200, 0x200, 4, 0x21, 2);
  program = NuEffectTexGetLevels(tex18) > 4 ? 4 : NuEffectTexGetLevels(tex18);
  if (program == 0)
    program = 4;
}

// FUNCTION: LEGOBATMAN 0x00708280
void NuDeferredFilterGen::destroyTextureResources() {
  for (i32 i = 0; i < 2; i++) {
    if (tex28[i] != 0) {
      NuEffectTexDestroy(tex28[i]);
      tex28[i] = 0;
    }
    if (tex20[i] != 0) {
      NuEffectTexDestroy(tex20[i]);
      tex20[i] = 0;
    }
  }
  i14 = 0;
  i10 = 0;
}

// FUNCTION: LEGOBATMAN 0x007082d0
void NuDeferredFilterGen::resetAll() {
  i38 = 0;
  i3c = 0;
  i40 = 0;
  i44 = 0;
  dynamic_light_count = 0;
  i4c = 0;
  deferred_geometry_count = 0;
}

struct Unk006fe540Shaders {
  void *vertex;
  void *pixel;
};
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
extern Unk006fe540Shaders *g_unk029f3e88;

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
static void Nu3dSetShaders(Unk006fe540Shaders *shaders) {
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
extern Unk006fe540Shaders *g_unk029f3e50;
// GLOBAL: LEGOBATMAN 0x029f3e70
extern Unk006fe540Shaders *g_unk029f3e70;
// GLOBAL: LEGOBATMAN 0x029f3e74
extern Unk006fe540Shaders *g_unk029f3e74;
// GLOBAL: LEGOBATMAN 0x029f3e78
extern Unk006fe540Shaders *g_unk029f3e78;
// GLOBAL: LEGOBATMAN 0x029f3e7c
extern Unk006fe540Shaders *g_unk029f3e7c;
// GLOBAL: LEGOBATMAN 0x029f3e80
extern Unk006fe540Shaders *g_unk029f3e80;
// GLOBAL: LEGOBATMAN 0x029f3e84
extern Unk006fe540Shaders *g_unk029f3e84;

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
    if (i14 == tex0c) {
      i14 = i10;
    } else {
      i14 = tex0c;
    }
  }
  bool use_stencil = b1c && light->type != 0;
  nueffecttex_s *previous = first ? 0 : (i14 == tex0c ? i10 : tex0c);
  FUN_006f4a80(i14, (use_stencil ? depth : 0), 0);
  if (first) {
    NuMovieGrabClear(0x100, 0xff0000, 1.0f);
  } else if (light->type != 0) {
    DeferredSetOpaqueState();
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
    Nu3dSetShaders((Unk006fe540Shaders *)g_unk029f3e2c);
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
  Unk006fe540Shaders *shaders;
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
    if (tex28[i] != 0) {
      PCGraphicsEffectTextureSetWrapFields(tex28[i], 3, 3);
      PCGraphicsEffectTextureSetSamplerExtra(tex28[i], -1);
    }
    if (tex20[i] != 0) {
      PCGraphicsEffectTextureSetWrapFields(tex20[i], 3, 3);
      PCGraphicsEffectTextureSetSamplerExtra(tex20[i], -1);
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
  if (g_d3dCoreGrab.f750 != 0) {
    Unk_BindSampled(tex28[0], 4);
    Unk_BindSampled(tex28[1], 5);
  } else {
    Unk_BindSampled(tex30[0], 4);
    Unk_BindSampled(tex30[1], 5);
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
      FUN_006f4a80(i14, 0, 0);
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
  NuPostFilter::copy(tex18, 0, i14, 0, g_unk029f3e2c, 0);
  NuPostFilter::blur7x7(tex18, 0, tex18, 1, 2, program - 1, true, 1.0f,
                        g_unk029f3e48);
}

struct DeferredItem {
  i32 pad0;
  char flag;
};
struct DeferredItemList {
  char pad0[0x4c];
  DeferredItem **items;
  i32 count;
  void FUN_00708c80(nueffecttex_s *a, nueffecttex_s *b, nueffecttex_s *c);
  void FUN_00708a40(nueffecttex_s *a, nueffecttex_s *b, nueffecttex_s *c);
};

struct DeferredFilterView {
  char pad0[8];
  i32 program; // 0x08
  char pad1[8];
  nueffecttex_s *filter14; // 0x14
  char pad2[4];
  char b1c; // 0x1c
  char pad3[0x1f];
  f32 f3c; // 0x3c
  f32 f40; // 0x40
  f32 f44; // 0x44
};

// FUNCTION: LEGOBATMAN 0x00708a40
void DeferredItemList::FUN_00708a40(nueffecttex_s *a, nueffecttex_s *b,
                                    nueffecttex_s *c) {
  DeferredFilterView *f = (DeferredFilterView *)this;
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
  if (f->f3c > 0.0f) {
    v = (f32)((f64)f->program - 1.0);
  }
  Nu3dSetShaders(g_unk029f3e88);
  Unk_BindSampled(t0, 0);
  Unk_BindSampled(t2, 2);
  Unk_BindSampled(g_unk029dcc0c, 6);
  f32 data[4];
  f32 x = (f32)(f->f3c * 0.5);
  data[0] = x;
  data[1] = v;
  data[2] = f->f40;
  data[3] = f->f44;
  PCDeviceSetPixelShaderConstantsF(0xa0, data, 1);
  i32 n = f->b1c ? 1 : 2;
  PCGraphicsEffectTextureSetFilterFields(f->filter14, n, n, 0);
  Unk_BindSampled(f->filter14, 5);
  g_d3dCoreGrab.FUN_0052bb00(0, 1, 0);
  FUN_006e84a0();
  g_d3dCoreGrab.FUN_0052bb00(0, 0, 0);
  PCGraphicsBindEffectTexture(0, 5);
}

// FUNCTION: LEGOBATMAN 0x00708c80
void DeferredItemList::FUN_00708c80(nueffecttex_s *a, nueffecttex_s *b,
                                    nueffecttex_s *c) {
  for (i32 i = 0; i != 8; i++) {
    PCGraphicsBindEffectTexture(0, i);
  }
  for (i32 i = 0; i != count; i++) {
    DeferredItem *item = items[i];
    if (item->flag != 0) {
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

void Unk_0058fc70(i32 id);
// GLOBAL: LEGOBATMAN 0x029f557c
extern i32 g_unk029f557c;

// FUNCTION: LEGOBATMAN 0x00708cf0
void NuWaitForOcclusionCalculation(void) { Unk_0058fc70(g_unk029f557c); }
