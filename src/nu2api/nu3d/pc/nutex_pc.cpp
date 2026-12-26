// nu2api/nu3d/pc/nutex_pc.cpp: certain range 0x006e6060..0x006e7bf0.

#include "nutex_pc_api.h"

#include "../../nucore/nufile.h"
#include "../../nucore/nustring.h"
#include "../../numath/nuinline_unk.h"
#include "../../numath/numtx_inline_unk.h"
#include "../../numath/nutrig_unk.h"
#include "../../numath/nuvec4.h"
#include "../../numath/nuvec4_state.h"
#include "../nu3d_types.h"
#include "../nuqfnt.h"
#include "pc_types.h"
#include <d3d9.h>
#include <stdio.h>
#include <string.h>

#include "../../../batman/cnuconsole_unk_api.h"
#include "../../../batman/pc/d3dCore.h"
#include "../../nucore/numem_unk_api.h"
#include "../../nucore/nupad_gen_api.h"
#include "../../nucore/pc/nufile_pc_api.h"
#include "../../numath/nuvec4_unk_api.h"
#include "../../numath/nuvec_unk_api.h"
#include "../../nuwin32/d3dCalls_unk_api.h"
#include "../numtl_unk_api.h"
#include "../nuspecial_unk_api.h"
#include "../nutex.h"
#include "../unk_00528e10_api.h"
#include "../unk_0069c950_api.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006e42b0
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x006e4310
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006e4100
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x006e4120
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006e41c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006e41d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x006e41f0
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006e4210
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006e4230
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x006e4250
static void NuVec4NormInline(f32 *out, f32 *v);
// FUNCTION: LEGOBATMAN 0x006e4270
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x006e4280
static f32 NuVecMagSqrInline(f32 *v);

// d3dCalls.cpp / d3dApiCalls.cpp wrappers (batman/), not yet named.
extern "C" void PCDeviceReleaseTexture(IDirect3DBaseTexture9 **tex);
extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *p);
extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *p);

// GLOBAL: LEGOBATMAN 0x029dcbd4
int g_nutex_029dcbd4;
// GLOBAL: LEGOBATMAN 0x029dcbdc
int g_nutex_029dcbdc;
// GLOBAL: LEGOBATMAN 0x029dcbe8
IUnknown *g_nutex_029dcbe8;
// GLOBAL: LEGOBATMAN 0x029dcbec
void *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
void *g_nutex_029dcbf0;
// GLOBAL: LEGOBATMAN 0x00b0ba90
D3DVIEWPORT9 g_nutex_viewport;
// GLOBAL: LEGOBATMAN 0x00b0bab0
f32 g_unk00b0bab0;
// GLOBAL: LEGOBATMAN 0x00b0baf8
f32 g_unk00b0baf8;
// GLOBAL: LEGOBATMAN 0x00b10548
i32 g_rndr_state_reflection;
// GLOBAL: LEGOBATMAN 0x00b1054c
void *g_rndr_state_reflection_state;
// GLOBAL: LEGOBATMAN 0x00b10550
f32 g_rndr_fog_far_b10550;
// GLOBAL: LEGOBATMAN 0x00b10554
f32 g_rndr_fog_b10554;
// GLOBAL: LEGOBATMAN 0x00b10558
f32 g_rndr_fog_b10558;
// GLOBAL: LEGOBATMAN 0x00b10560
i32 g_unk00b10560;

// NuPostFilterGen's inline members (saga NuPostFilterGen.h), emitted in this
// TU in class order.
struct NuPostFilterGen {
  NuPostFilterGen() : enabled(false) {}
  virtual ~NuPostFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(int width, int height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
  int program;  // 0x08
};

#include "../../numath/numtx.h"
#include "../../numath/numtx_api.h"

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e4320
static void PCSpecialTransposeMatrix(NUMTX *out, NUMTX *matrix) {
  f32 saved;
  out->m00 = matrix->m00;
  saved = matrix->m01;
  out->m01 = matrix->m10;
  out->m10 = saved;
  saved = matrix->m02;
  out->m02 = matrix->m20;
  out->m20 = saved;
  saved = matrix->m03;
  out->m03 = matrix->m30;
  out->m30 = saved;
  out->m11 = matrix->m11;
  saved = matrix->m12;
  out->m12 = matrix->m21;
  out->m21 = saved;
  saved = matrix->m13;
  out->m13 = matrix->m31;
  out->m31 = saved;
  out->m22 = matrix->m22;
  saved = matrix->m23;
  out->m23 = matrix->m32;
  out->m32 = saved;
  out->m33 = matrix->m33;
}

// Keeps PCSpecialTransposeMatrix alive, emitted out-of-line with the original's
// convention (out->ecx, matrix->eax). Its real caller (0x6f1720) is matched in
// unk_006f3b70.cpp against a second static copy; this stand-in goes when the
// two files become the one translation unit they were.
void Unk_InlineUser_006e4320(NUMTX *out, NUMTX *matrix) {
  PCSpecialTransposeMatrix(out, matrix);
}

// FUNCTION: LEGOBATMAN 0x006e43b0
static void FUN_006e43b0(NUVEC *out, const NUVEC *in, const NUMTX *matrix) {
  f32 x = in->x * matrix->m00 + in->y * matrix->m10 + in->z * matrix->m20;
  f32 y = in->x * matrix->m01 + in->y * matrix->m11 + in->z * matrix->m21;
  f32 z = in->x * matrix->m02 + in->y * matrix->m12 + in->z * matrix->m22;
  out->z = z;
  out->x = x;
  out->y = y;
}

// Keeps FUN_006e43b0 alive and static until its callers are in this file.
void Unk_InlineUser_006e43b0(NUVEC *a, NUVEC *b, NUMTX *m) {
  FUN_006e43b0(a, b, m);
  FUN_006e43b0(b, a, m + 1);
}

struct Unk_006e4410_s {
  Unk_006e4410_s *Get();
};

// FUNCTION: LEGOBATMAN 0x006e4410
Unk_006e4410_s *Unk_006e4410_s::Get() { return this; }

struct Unk_006e4420_s {
  u8 unk_00[0x473];
  u8 unk_473;
  u8 unk_474;
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e4420
i32 Unk_006e4420_s::Get() {
  if (unk_474 && unk_473) {
    return 1;
  }
  return 0;
}

struct Unk_006e4440_s {
  u8 unk_00[0x620];
  i32 value; // 0x620
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e4440
i32 Unk_006e4440_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x006e4450
i32 CD3DCore::GetMultisampleQuality() { return quality[multisample_index_638]; }

struct Unk_006e4460_s {
  u8 unk_00[0x6ec];
  i32 value[1]; // 0x6ec
  i32 Get(u16 index);
};

// FUNCTION: LEGOBATMAN 0x006e4460
i32 Unk_006e4460_s::Get(u16 index) { return value[index]; }

struct Unk_006e4470_s {
  u8 unk_00[0x728];
  i32 value; // 0x728
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e4470
i32 Unk_006e4470_s::Get() { return value; }

struct Unk_006e4480_s {
  u8 unk_00[0x4c];
  u32 flags; // 0x4c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e4480
i32 Unk_006e4480_s::Get() {
  if ((flags & 2) || (flags & 0x100)) {
    return 0;
  }
  return 1;
}

struct Unk_006e44a0_s {
  u8 unk_00[0x744];
  i32 value; // 0x744
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e44a0
i32 Unk_006e44a0_s::Get() { return value; }

struct Unk_006e44b0_s {
  u8 unk_00[0x748];
  i32 value; // 0x748
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e44b0
i32 Unk_006e44b0_s::Get() { return value; }

struct Unk_006e44c0_s {
  u8 unk_00[0x74c];
  i32 value; // 0x74c
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006e44c0
i32 Unk_006e44c0_s::Get() { return value; }

struct Unk_006e44d0_s {
  u8 unk_00[0x750];
  u8 value; // 0x750
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006e44d0
u8 Unk_006e44d0_s::Get() { return value; }

struct Unk_006e44e0_s {
  u8 unk_00[0x751];
  u8 value; // 0x751
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x006e44e0
u8 Unk_006e44e0_s::Get() { return value; }

extern "C" void PCDeviceSetVertexDeclaration(IDirect3DVertexDeclaration9 *decl);

// FUNCTION: LEGOBATMAN 0x006e44f0
void CD3DCore::FUN_006e44f0() {
  PCDeviceSetVertexDeclaration(screen_uv_declaration);
}

struct Unk_006e4500_s {
  char *name;
  i32 value;
};

// GLOBAL: LEGOBATMAN 0x012449d0
char g_unk012449d0[24309152];

// FUNCTION: LEGOBATMAN 0x006e4500
static __declspec(noinline) void FUN_006e4500(Unk_006e4500_s *tuple) {
  tuple->value = 0;
  tuple->name = g_unk012449d0;
}

// Keeps FUN_006e4500 alive and static: its callers are not known.
void Unk_InlineUser_006e4500(Unk_006e4500_s *tuple) { FUN_006e4500(tuple); }

struct Unk_006e4510_s {
  i32 a;
  i32 b;
};

// FUNCTION: LEGOBATMAN 0x006e4510
static __declspec(noinline) i32 Unk_006e4510(Unk_006e4510_s *lhs,
                                             Unk_006e4510_s *rhs) {
  if (lhs->a == rhs->a && lhs->b == rhs->b) {
    return 1;
  }
  return 0;
}

// Keeps Unk_006e4510 alive and static: its callers are not known.
i32 Unk_InlineUser_006e4510(Unk_006e4510_s *lhs, Unk_006e4510_s *rhs) {
  return Unk_006e4510(lhs, rhs);
}

// FUNCTION: LEGOBATMAN 0x006e4530
static i32 PCGraphicsFilterMode(i32 mode) {
  switch (mode) {
  case 0:
    return 0;
  case 1:
    return 1;
  case 2:
    return 2;
  case 3:
    return 3;
  default:
    return -1;
  }
}

// FUNCTION: LEGOBATMAN 0x006e4570
static i32 PCGraphicsAddressMode(i32 mode) {
  switch (mode) {
  case 0:
    return 1;
  case 1:
    return 2;
  case 2:
    return 3;
  case 3:
    return 4;
  default:
    return -1;
  }
}

// FUNCTION: LEGOBATMAN 0x006e45b0
static i32 PCGraphicsFormatToD3d(i32 format) {
  switch (format) {
  case 2:
    return 21;
  case 1:
    return 22;
  case 4:
    return 75;
  case 10:
    return 114;
  case 13:
    return g_d3dCoreGrab.f744_744;
  case 14:
    return g_d3dCoreGrab.f748;
  case 15:
    return g_d3dCoreGrab.f74c;
  default:
    return -1;
  }
}

// FUNCTION: LEGOBATMAN 0x006e4630
static __declspec(noinline) i32 Unk_006e4630(i32 format) {
  if (format == g_d3dCoreGrab.f744_744) {
    return 13;
  }
  if (format == g_d3dCoreGrab.f74c) {
    return 15;
  }
  switch (format) {
  case 0x15:
  case 0x16:
    return 2;
  case 0x4b:
    return 4;
  default:
    return 0;
  }
}

// Keeps Unk_006e4630 alive and static: its callers are not known.
i32 Unk_InlineUser_006e4630(i32 format) { return Unk_006e4630(format); }

// FUNCTION: LEGOBATMAN 0x006e4670
static u32 PCGraphicsUsageToD3d(i32 format, i32 usage) {
  u32 d3d_usage = 0;
  if (usage == 1) {
    d3d_usage = format == 4 || format == 5 || format == 6 || format == 7 ||
                        format == 13 || format == 15
                    ? 2
                    : 1;
  }
  return d3d_usage;
}

// FUNCTION: LEGOBATMAN 0x006e46b0
NuPostFilterGen::~NuPostFilterGen() {}

// FUNCTION: LEGOBATMAN 0x006e46c0
void NuPostFilterGen::initTextureResources(int width, int height) {}

// FUNCTION: LEGOBATMAN 0x006e46d0
void NuPostFilterGen::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x006e46e0
void NuPostFilterGen::render() {}

// SYNTHETIC: LEGOBATMAN 0x006e46f0 NuPostFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x006e4710
void NuPostFilterGen::reset() { enabled = false; }

// FUNCTION: LEGOBATMAN 0x006e4720
void NuPostFilterGen::resetAll() {}

// FUNCTION: LEGOBATMAN 0x006e4730
bool NuPostFilterGen::isEnabled() { return enabled; }

// GLOBAL: LEGOBATMAN 0x00b10ad8
nueffecttex_s g_unk00b10ad8[32];
// GLOBAL: LEGOBATMAN 0x0299656c
u8 g_unk0299656c[32];
// GLOBAL: LEGOBATMAN 0x0299658c
u32 g_rndr_299658c;
u32 NuRndrFxColour;
// GLOBAL: LEGOBATMAN 0x02996590
u32 g_unk02996590;
// GLOBAL: LEGOBATMAN 0x02996598
void *g_unk02996598;
// GLOBAL: LEGOBATMAN 0x029dcbb8
i32 g_unk029dcbb8;
// GLOBAL: LEGOBATMAN 0x029dcc08
nueffecttex_s *g_unk029dcc08;
// GLOBAL: LEGOBATMAN 0x029dcc0c
nueffecttex_s *g_unk029dcc0c;
// GLOBAL: LEGOBATMAN 0x029dcc24
i32 g_unk029dcc24;
// GLOBAL: LEGOBATMAN 0x029dcc28
nueffecttex_s *g_unk029dcc28;
// GLOBAL: LEGOBATMAN 0x029dcc2c
nueffecttex_s *g_unk029dcc2c;

// FUNCTION: LEGOBATMAN 0x006e4740
i32 Unk_006e4740(void) { return g_unk029dcc24; }

// FUNCTION: LEGOBATMAN 0x006e4750
nueffecttex_s *Unk_006e4750(void) { return g_d3dCoreGrab.render_textures[0]; }

// FUNCTION: LEGOBATMAN 0x006e4760
nueffecttex_s *Unk_006e4760(void) { return g_d3dCoreGrab.render_textures[1]; }

// FUNCTION: LEGOBATMAN 0x006e4770
nueffecttex_s *Unk_006e4770(void) { return g_d3dCoreGrab.render_textures[2]; }

// FUNCTION: LEGOBATMAN 0x006e4780
nueffecttex_s *Unk_006e4780(void) {
  if (g_d3dCoreGrab.depth_texture) {
    return g_d3dCoreGrab.depth_texture;
  }
  return g_d3dCoreGrab.render_textures[3];
}

// FUNCTION: LEGOBATMAN 0x006e4790
void Unk_006e4790(i32, i32) {}

// FUNCTION: LEGOBATMAN 0x006e47a0
i32 Unk_006e47a0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e47b0
i32 Unk_006e47b0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e47c0
i32 Unk_006e47c0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e47d0
i32 Unk_006e47d0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e47e0
i32 Unk_006e47e0(void) { return 0; }

struct nueffecttex_s;
// FUNCTION: LEGOBATMAN 0x006e47f0
extern "C" void NuEffectTexDestroy(nueffecttex_s *t) {
  if (t == 0) {
    return;
  }
  i32 i;
  for (i = 0; i != 32; i++) {
    if (&g_unk00b10ad8[i] == t) {
      goto found;
    }
  }
  return;
found:
  if (t->texture_id == -1) {
    if (g_unk00b10ad8[i].d3dtex != 0) {
      g_unk00b10ad8[i].d3dtex->Release();
      g_unk00b10ad8[i].d3dtex = 0;
    }
    if (g_unk00b10ad8[i].surface != 0) {
      g_unk00b10ad8[i].surface->Release();
      g_unk00b10ad8[i].surface = 0;
    }
  }
  f32 m = t->mip_count != 1 ? 1.5f : 1.0f;
  i32 sz = -(t->width * t->height) * 4;
  g_unk029dcbb8 += (u32)(sz * m);
  memset(&g_unk00b10ad8[i], 0, sizeof(*t));
  g_unk0299656c[i] = 0;
}

// from saga-pc nu3d_pc_includes.cpp
struct GRAPHICS_RENDER_TEXTURE;
// FUNCTION: LEGOBATMAN 0x006e4900
i32 PCGraphicsEffectTextureWidth(nueffecttex_s *texture) {
  return texture->width;
}

// FUNCTION: LEGOBATMAN 0x006e4910
i32 PCGraphicsEffectTextureHeight(nueffecttex_s *texture) {
  return texture->height;
}

// FUNCTION: LEGOBATMAN 0x006e4950
extern "C" i32 NuEffectTexGetLevels(nueffecttex_s *texture) {
  return texture->mip_count;
}

// FUNCTION: LEGOBATMAN 0x006e4960
i32 Unk_006e4960(nueffecttex_s *p) { return p->f10; }

// FUNCTION: LEGOBATMAN 0x006e4970
i32 Unk_006e4970(nueffecttex_s *p) { return p->format; }

// FUNCTION: LEGOBATMAN 0x006e4980
void PCGraphicsEffectTextureSetLowNibbles(nueffecttex_s *texture, u32 low,
                                          u32 high) {
  texture->flags =
      (texture->flags & 0xffffff00) | ((high & 0xf) << 4) | (low & 0xf);
}

// from saga-pc nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e49b0
void PCGraphicsEffectTextureSetSamplerExtra(nueffecttex_s *texture, i32 value) {
  texture->sampler_extra = (u32)value;
}

// FUNCTION: LEGOBATMAN 0x006e49c0
void PCGraphicsEffectTextureSetFilterFields(nueffecttex_s *texture, i32 first,
                                            i32 second, i32 third) {
  texture->min_filter = PCGraphicsFilterMode(first);
  texture->mag_filter = PCGraphicsFilterMode(second);
  texture->mip_filter = PCGraphicsFilterMode(third);
}

// FUNCTION: LEGOBATMAN 0x006e4af0
void PCGraphicsTextureSetAddressU(nueffecttex_s *texture, i32 mode) {
  texture->address_u = PCGraphicsAddressMode(mode);
}

// FUNCTION: LEGOBATMAN 0x006e4b90
void PCGraphicsEffectTextureSetWrapFields(nueffecttex_s *texture, i32 first,
                                          i32 second) {
  texture->address_u = PCGraphicsAddressMode(first);
  texture->address_v = PCGraphicsAddressMode(second);
}

// FUNCTION: LEGOBATMAN 0x006e4c70
void PCGraphicsTextureSetAddressModes(nueffecttex_s *texture, i32 u, i32 v,
                                      i32 w) {
  texture->address_u = PCGraphicsAddressMode(u);
  texture->address_v = PCGraphicsAddressMode(v);
  texture->address_w = PCGraphicsAddressMode(w);
}

// FUNCTION: LEGOBATMAN 0x006e4da0
nueffecttex_s *Unk_006e4da0(void) {
  i32 i;
  for (i = 0; i != 32; ++i) {
    if (!g_unk0299656c[i]) {
      g_unk0299656c[i] = 1;
      return &g_unk00b10ad8[i];
    }
  }
  return 0;
}

extern char g_unk012449d0[];

static inline void SafeRelease_006e4dd0(IDirect3DSurface9 **p) {
  if (*p != 0) {
    (*p)->Release();
    *p = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006e4dd0
void FUN_006e4dd0(nueffecttex_s *t) {
  f32 m = t->mip_count != 1 ? 1.5f : 1.0f;
  i32 sz = -(t->width * t->height) * 4;
  g_unk029dcbb8 += (u32)(sz * m);
  if (t->texture_id == -1 && t->d3dtex != 0) {
    t->d3dtex->Release();
    t->d3dtex = 0;
  }
  t->width = 0;
  t->height = 0;
  t->depth = 0;
  t->mip_count = 0;
  t->requested_levels = 0;
  t->f10 = 1;
  t->format = 0;
  t->usage = 0;
  t->pool = 0;
  t->d3dtex = 0;
  t->texture_id = -1;
  t->f30 = 0;
  t->f34 = 0;
  t->sampler_extra = 0;
  t->sampler_default = g_unk012449d0;
  SafeRelease_006e4dd0(&t->surface);
}

extern i32 g_menuMultisampleMode;
extern i32 g_menuMultisampleLevels[5];
extern "C" void PCDeviceCreateDepthSurface(u32 width, u32 height, i32 format,
                                           i32 multisample, u32 quality,
                                           BOOL discard, void **surface,
                                           HANDLE *shared_handle);

static inline void SamplerReset_006e5060(void **tuple) {
  *(i32 *)(tuple + 1) = 0;
  *tuple = g_unk012449d0;
}

// FUNCTION: LEGOBATMAN 0x006e4ea0
void Unk_006e4ea0(void) {}

// FUNCTION: LEGOBATMAN 0x006e4eb0
void FUN_006e4eb0(nueffecttex_s *t, i32 w, i32 h, i32 levels, i32 usage,
                  i32 pool, i32 format) {
  u32 d3d_usage;
  i32 memory_delta;
  f32 multiplier;
  t->width = (u16)w;
  t->height = (u16)h;
  t->mip_count = (u16)levels;
  t->requested_levels = (u16)levels;
  t->depth = 0;
  t->f10 = 1;
  t->format = format;
  t->usage = usage;
  t->pool = pool;
  t->texture_id = -1;
  t->surface = NULL;
  t->f30 = 0;
  t->f34 = 0;
  SamplerReset_006e5060(&t->sampler_default);
  if (PCGraphicsFormatToD3d(format) == D3DFMT_D24S8) {
    t->pool = 0;
    t->mip_count = 1;
    PCDeviceCreateDepthSurface(t->width, t->height,
                               PCGraphicsFormatToD3d(format),
                               g_d3dCoreGrab.GetMultisampleType(),
                               g_d3dCoreGrab.GetMultisampleQuality(), TRUE,
                               (void **)&t->surface, NULL);
    g_unk029dcbb8 += (i32)((u32)t->width * t->height * 4u);
    return;
  }
  d3d_usage = PCGraphicsUsageToD3d(format, t->usage);
  PCDeviceCreateTexture(t->width, t->height, t->mip_count, d3d_usage,
                        PCGraphicsFormatToD3d(format), t->pool,
                        (void **)&t->d3dtex);
  t->mip_count = (u16)t->d3dtex->GetLevelCount();
  multiplier = t->mip_count != 1 ? 1.5f : 1.0f;
  memory_delta = (i32)((u32)t->width * t->height * 4u);
  g_unk029dcbb8 += (u32)(memory_delta * multiplier);
}

// FUNCTION: LEGOBATMAN 0x006e5040
void Unk_006e5040(void) {}

// FUNCTION: LEGOBATMAN 0x006e5050
void Unk_006e5050(void) {}

// FUNCTION: LEGOBATMAN 0x006e5060
void FUN_006e5060(nueffecttex_s *out, i32 tex_id) {
  IDirect3DTexture9 *tex = NuTextureGetDimensions(tex_id)->d3dtex;
  out->d3dtex = tex;
  if (tex == 0) {
    memset(out, 0, sizeof(*out));
    return;
  }
  D3DSURFACE_DESC desc;
  tex->GetLevelDesc(0, &desc);
  out->width = (u16)desc.Width;
  out->height = (u16)desc.Height;
  out->depth = 0;
  out->mip_count = (u16)out->d3dtex->GetLevelCount();
  out->requested_levels = out->mip_count;
  out->f10 = 1;
  i32 fmt = desc.Format;
  i32 r;
  if (fmt == g_d3dCoreGrab.f744_744) {
    r = 13;
  } else if (fmt == g_d3dCoreGrab.f74c) {
    r = 15;
  } else {
    switch (fmt) {
    case 0x15:
    case 0x16:
      r = 2;
      break;
    case 0x4b:
      r = 4;
      break;
    default:
      r = 0;
      break;
    }
  }
  out->format = r;
  out->texture_id = tex_id;
  out->f30 = 0;
  out->f34 = 0;
  out->usage = desc.Usage & 1;
  out->pool = desc.Pool;
  SamplerReset_006e5060(&out->sampler_default);
}

// FUNCTION: LEGOBATMAN 0x006e5150
i32 Unk_006e5150(nueffecttex_s *p) { return p->texture_id; }

// FUNCTION: LEGOBATMAN 0x006e5160
u32 *PCGraphicsEffectTextureSampler(nueffecttex_s *texture) {
  return &texture->flags;
}

extern "C" void PCDeviceSetTexture(u32 stage, void *texture);

extern i32 g_unkadf68c;

// FUNCTION: LEGOBATMAN 0x006e5170
i32 Unk_006e5170(nueffecttex_s *p) { return p->f30; }

// FUNCTION: LEGOBATMAN 0x006e5180
i32 Unk_006e5180(nueffecttex_s *p) { return p->f34; }

// FUNCTION: LEGOBATMAN 0x006e5190
void PCGraphicsResizeEffectTexture(nueffecttex_s *texture, i32 width,
                                   i32 height, i32 levels) {
  if (texture == NULL) {
    return;
  }
  f32 m = texture->mip_count != 1 ? 1.5f : 1.0f;
  i32 sz = (i32)((0u - (u32)texture->width * texture->height) * 4u);
  g_unk029dcbb8 += (u32)(sz * m);
  if (texture->texture_id == -1 && texture->d3dtex != NULL) {
    texture->d3dtex->Release();
    texture->d3dtex = NULL;
  }
  if (texture->surface != NULL) {
    texture->surface->Release();
    texture->surface = NULL;
  }
  FUN_006e4eb0(texture, width > 0 ? width : texture->width,
               height > 0 ? height : texture->height,
               levels > 0 ? levels : texture->requested_levels, texture->usage,
               texture->pool, texture->format);
}

// FUNCTION: LEGOBATMAN 0x006e5270
void SetUnk6e5270Value(nueffecttex_s *p) {
  if (p != NULL) {
    p->f30 = g_unkadf68c;
  }
}

// FUNCTION: LEGOBATMAN 0x006e5290
void SetUnk6e5290Value(nueffecttex_s *p) {
  if (p != NULL) {
    p->f34 = g_unkadf68c;
  }
}

// FUNCTION: LEGOBATMAN 0x006e52b0
void PCGraphicsBindEffectTexture(nueffecttex_s *texture, u32 stage) {
  if (texture != NULL) {
    PCDeviceSetTexture(stage, texture->resource);
  } else {
    PCDeviceSetTexture(stage, NULL);
  }
}

// ID3DXEffect, down to the one method used here.
struct PCTexEffect;
struct PCTexEffectVt {
  u8 pad00[0xd0];
  i32(__stdcall *SetTexture)(PCTexEffect *, const char *, void *);
};
struct PCTexEffect {
  PCTexEffectVt *vt;
};

// FUNCTION: LEGOBATMAN 0x006e52e0
void PCGraphicsEffectSetTexture(nueffecttex_s *texture, PCTexEffect *effect,
                                const char *parameter) {
  effect->vt->SetTexture(effect, parameter, texture->resource);
}

extern i32 g_unkb10a48;
extern char g_unk00b10a48[];
extern i32 dat_00b10a4c;
extern i32 dat_00b10a50;
extern i32 dat_00b10a54;
extern char g_unkb10a58[];
extern i32 dat_00b10a5c;
extern i32 dat_00b10a60;
extern i32 dat_00b10a64;
extern char g_unkb10a68[];
extern i32 dat_00b10a6c;
extern i32 dat_00b10a70;
extern i32 dat_00b10a74;

// FUNCTION: LEGOBATMAN 0x006e5300
void FUN_006e5300(void) {
  for (i32 i = 0; i != 32; i++) {
    if (g_unk0299656c[i] != 0 && g_unk00b10ad8[i].texture_id == -1) {
      if (g_unk00b10ad8[i].d3dtex != 0) {
        g_unk00b10ad8[i].d3dtex->Release();
        g_unk00b10ad8[i].d3dtex = 0;
      }
      if (g_unk00b10ad8[i].surface != 0) {
        g_unk00b10ad8[i].surface->Release();
        g_unk00b10ad8[i].surface = 0;
      }
      f32 m = g_unk00b10ad8[i].mip_count != 1 ? 1.5f : 1.0f;
      i32 sz = -(g_unk00b10ad8[i].width * g_unk00b10ad8[i].height) * 4;
      g_unk029dcbb8 += (u32)(sz * m);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e53d0
void FUN_006e53d0(i32) {
  for (i32 i = 0; i != 32; i++) {
    nueffecttex_s *e = &g_unk00b10ad8[i];
    if (g_unk0299656c[i] != 0 && e->f10 - 1 == 0 && e->texture_id == -1 &&
        e->d3dtex == 0 && e->surface == 0) {
      FUN_006e4eb0(e, e->width, e->height, e->mip_count, e->usage, e->pool,
                   e->format);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e5440
static __declspec(noinline) void FUN_006e5440(i32 *value) { value[1]--; }

// Keeps FUN_006e5440 alive and static: its callers are not known.
void Unk_InlineUser_006e5440(i32 *value) { FUN_006e5440(value); }

// FUNCTION: LEGOBATMAN 0x006e5450
static __declspec(noinline) i32 FUN_006e5450(i32 *value) { return *value; }

// Keeps FUN_006e5450 alive and static: its callers are not known.
i32 Unk_InlineUser_006e5450(i32 *value) { return FUN_006e5450(value); }

// FUNCTION: LEGOBATMAN 0x006e5460
static __declspec(noinline) i32 FUN_006e5460(i32 *value) { return *value; }

// Keeps FUN_006e5460 alive and static: its callers are not known.
i32 Unk_InlineUser_006e5460(i32 *value) { return FUN_006e5460(value); }

// FUNCTION: LEGOBATMAN 0x006e5470
static __declspec(noinline) void FUN_006e5470(i32 *value) { value[1]--; }

// Keeps FUN_006e5470 alive and static: its callers are not known.
void Unk_InlineUser_006e5470(i32 *value) { FUN_006e5470(value); }

struct Unk006f6410Obj;
void FUN_006964a0(char *, Unk006f6410Obj *);

// FUNCTION: LEGOBATMAN 0x006e5480
static __declspec(noinline) void FUN_006e5480(char *p, Unk006f6410Obj *o) {
  FUN_006964a0(p, o);
}

// Keeps FUN_006e5480 alive and static: its callers are not known.
void Unk_InlineUser_006e5480(char *p, Unk006f6410Obj *o) { FUN_006e5480(p, o); }

// FUNCTION: LEGOBATMAN 0x006e5490
static __declspec(noinline) i32 FUN_006e5490(i32 *value) { return *value; }

// Keeps FUN_006e5490 alive and static: its callers are not known.
i32 Unk_InlineUser_006e5490(i32 *value) { return FUN_006e5490(value); }

// FUNCTION: LEGOBATMAN 0x006e54a0
static __declspec(noinline) void FUN_006e54a0(i32 *value) { value[1]--; }

// Keeps FUN_006e54a0 alive and static: its callers are not known.
void Unk_InlineUser_006e54a0(i32 *value) { FUN_006e54a0(value); }

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC;

// FUNCTION: LEGOBATMAN 0x006e54b0
i32 Unk_006e54b0(void) { return PCDeviceHardwareVertexProcessingPC; }

// FUNCTION: LEGOBATMAN 0x006e54c0
static __declspec(noinline) void FUN_006e54c0(i32 value) {
  FUN_00692d10(0x11, (void *)value);
}

// Keeps FUN_006e54c0 alive and static: its callers are not known.
void Unk_InlineUser_006e54c0(i32 value) { FUN_006e54c0(value); }

// FUNCTION: LEGOBATMAN 0x006e54d0
static __declspec(noinline) void FUN_006e54d0(i32 value) {
  FUN_00692d70(0x11, 0, 1, value);
}

// Keeps FUN_006e54d0 alive and static: its callers are not known.
void Unk_InlineUser_006e54d0(i32 value) { FUN_006e54d0(value); }

// GLOBAL: LEGOBATMAN 0x00b10a48
extern char g_unk00b10a48[];

// FUNCTION: LEGOBATMAN 0x006e54e0
u8 *Unk_006e54e0(void) { return ((u8 *)&g_unk00b10a48); }

// GLOBAL: LEGOBATMAN 0x00b10a18
extern char g_unk00b10a18[];

// FUNCTION: LEGOBATMAN 0x006e54f0
char *Unk_006e54f0(void) { return g_unk00b10a18; }

// GLOBAL: LEGOBATMAN 0x00b10aa8
u8 g_unk00b10aa8[4];

// FUNCTION: LEGOBATMAN 0x006e5500
u8 *Unk_006e5500(void) { return g_unk00b10aa8; }

// GLOBAL: LEGOBATMAN 0x00b10a78
extern u8 g_unk00b10a78[];

// FUNCTION: LEGOBATMAN 0x006e5510
u8 *Unk_006e5510(void) { return g_unk00b10a78; }

// FUNCTION: LEGOBATMAN 0x006e5520
static void FUN_006e5520(i32 *s) {
  (*(i32 *)&g_unk00b10a48) = s[0];
  dat_00b10a4c = s[1];
  dat_00b10a50 = s[2];
  dat_00b10a54 = s[3];
  (*(i32 *)(i32 *)&g_unkb10a58) = s[4];
  dat_00b10a5c = s[5];
  dat_00b10a60 = s[6];
  dat_00b10a64 = s[7];
  (*(i32 *)&g_unkb10a68) = s[8];
  dat_00b10a6c = s[9];
  dat_00b10a70 = s[10];
  dat_00b10a74 = s[11];
}

extern i32 dat_00b10a18;
extern i32 dat_00b10a1c;
extern i32 dat_00b10a20;
extern i32 dat_00b10a24;
extern char g_unkb10a28[];
extern i32 dat_00b10a2c;
extern i32 dat_00b10a30;
extern i32 dat_00b10a34;
extern char g_unkb10a38[];
extern i32 dat_00b10a3c;
extern i32 dat_00b10a40;
extern i32 dat_00b10a44;

// FUNCTION: LEGOBATMAN 0x006e5590
static void FUN_006e5590(i32 *s) {
  dat_00b10a18 = s[0];
  dat_00b10a1c = s[1];
  dat_00b10a20 = s[2];
  dat_00b10a24 = s[3];
  (*(i32 *)&g_unkb10a28) = s[4];
  dat_00b10a2c = s[5];
  dat_00b10a30 = s[6];
  dat_00b10a34 = s[7];
  (*(i32 *)(i32 *)&g_unkb10a38) = s[8];
  dat_00b10a3c = s[9];
  dat_00b10a40 = s[10];
  dat_00b10a44 = s[11];
}

i32 dat_00b10aac;
i32 dat_00b10ab0;
i32 dat_00b10ab4;
i32 dat_00b10ab8;
i32 dat_00b10abc;
i32 dat_00b10ac0;
i32 dat_00b10ac4;
i32 dat_00b10ac8;
i32 dat_00b10acc;
i32 dat_00b10ad0;
i32 dat_00b10ad4;

// FUNCTION: LEGOBATMAN 0x006e5600
static void FUN_006e5600(i32 *s) {
  (*(i32 *)&g_unk00b10aa8) = s[0];
  dat_00b10aac = s[1];
  dat_00b10ab0 = s[2];
  dat_00b10ab4 = s[3];
  dat_00b10ab8 = s[4];
  dat_00b10abc = s[5];
  dat_00b10ac0 = s[6];
  dat_00b10ac4 = s[7];
  dat_00b10ac8 = s[8];
  dat_00b10acc = s[9];
  dat_00b10ad0 = s[10];
  dat_00b10ad4 = s[11];
}

extern i32 dat_00b10a7c;
extern i32 dat_00b10a80;
extern i32 dat_00b10a84;
i32 dat_00b10a88;
i32 dat_00b10a8c;
i32 dat_00b10a90;
i32 dat_00b10a94;
i32 dat_00b10a98;
i32 dat_00b10a9c;
i32 dat_00b10aa0;
i32 dat_00b10aa4;

// FUNCTION: LEGOBATMAN 0x006e5670
static void FUN_006e5670(i32 *s) {
  (*(i32 *)&g_unk00b10a78) = s[0];
  dat_00b10a7c = s[1];
  dat_00b10a80 = s[2];
  dat_00b10a84 = s[3];
  dat_00b10a88 = s[4];
  dat_00b10a8c = s[5];
  dat_00b10a90 = s[6];
  dat_00b10a94 = s[7];
  dat_00b10a98 = s[8];
  dat_00b10a9c = s[9];
  dat_00b10aa0 = s[10];
  dat_00b10aa4 = s[11];
}

// Keeps FUN_006e5520..FUN_006e5670 alive and static until their caller
// (0x006ec540) is in this file.
void Unk_InlineUser_006e5520(f32 *p) {
  FUN_006e5520((i32 *)(p + 0x10));
  FUN_006e5590((i32 *)(p + 4));
  FUN_006e5600((i32 *)(p + 0x28));
  FUN_006e5670((i32 *)(p + 0x1c));
}

struct NuTexMat16 {
  u32 d[16];
};
// GLOBAL: LEGOBATMAN 0x00b109d0
NuTexMat16 g_unk00b109d0;
struct numtx_s;
// GLOBAL: LEGOBATMAN 0x029965b0
numtx_s g_unk029965b0;
struct NuTexMat16;
// GLOBAL: LEGOBATMAN 0x00b08080
extern NuTexMat16 g_unkb08080;
// GLOBAL: LEGOBATMAN 0x0299659c
u32 g_unk0299659c;
// GLOBAL: LEGOBATMAN 0x029965ac
u32 g_unk029965ac;

// FUNCTION: LEGOBATMAN 0x006e56e0
NuTexMat16 *Unk_006e56e0(void) { return &g_unk00b109d0; }

// FUNCTION: LEGOBATMAN 0x006e56f0
NuTexMat16 *Unk_006e56f0(void) { return (NuTexMat16 *)&g_unk029965b0; }

// FUNCTION: LEGOBATMAN 0x006e5700
NuTexMat16 *Unk_006e5700(void) { return &g_unkb08080; }

// FUNCTION: LEGOBATMAN 0x006e5710
u32 *Unk_006e5710(void) { return &g_unk0299659c; }

extern i32 g_unk009a1a7c;

// GLOBAL: LEGOBATMAN 0x00b109c0
extern u8 g_unk00b109c0[];

// FUNCTION: LEGOBATMAN 0x006e5720
static void PcDisplaySetTint(const NUVEC4 *tint) {
  *(NUVEC4 *)g_unk00b109c0 = *tint;
  FUN_00692d10(0x37, (NUVEC4 *)tint);
}

// Keeps PcDisplaySetTint alive and static until its callers are in this file.
void Unk_InlineUser_006e5720(NUVEC4 *tint) {
  PcDisplaySetTint(tint);
  PcDisplaySetTint(tint + 1);
}

// FUNCTION: LEGOBATMAN 0x006e5750
u8 *Unk_006e5750(void) { return g_unk00b109c0; }

struct Unk006f6410Obj;
// GLOBAL: LEGOBATMAN 0x029dcbf4
extern Unk006f6410Obj *g_unk029dcbf4;

// FUNCTION: LEGOBATMAN 0x006e5760
static void FUN_006e5760(i32 mode) {
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 1);
    PCDeviceSetRenderState(D3DRS_ALPHATESTENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ALPHABLENDENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 0);
    break;
  case 2:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 1);
    PCDeviceSetRenderState(D3DRS_ALPHATESTENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ALPHABLENDENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ZFUNC, 4);
    break;
  case 1:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 1);
    PCDeviceSetRenderState(D3DRS_ALPHATESTENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ALPHABLENDENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZFUNC, 8);
    break;
  case 4:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 1);
    PCDeviceSetRenderState(D3DRS_ALPHATESTENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ALPHABLENDENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZFUNC, 4);
    break;
  }
}

// Keeps FUN_006e5760 alive and static: its callers are not known.
void Unk_InlineUser_006e5760(i32 mode) {
  FUN_006e5760(mode);
  FUN_006e5760(mode + 1);
}

// FUNCTION: LEGOBATMAN 0x006e5860
static void FUN_006e5860(u32 mode) {
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 0);
    break;
  case 1:
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 1);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 8);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILFUNC, 8);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 8);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILZFAIL, 7);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 1);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILPASS, 1);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 0xff);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0xff);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0xff);
    break;
  case 2:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 2);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 3);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 1);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 2);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0xff);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0xff);
    break;
  case 3:
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 1);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 6);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILFUNC, 6);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 6);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILZFAIL, 6);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 1);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILPASS, 1);
    PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
    PCDeviceSetRenderState(D3DRS_CCW_STENCILFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0);
    break;
  case 4:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 2);
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 6);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 6);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 1);
    PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0);
    break;
  case 5:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 3);
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 6);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 6);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 1);
    PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0);
    break;
  case 6:
    PCDeviceSetRenderState(D3DRS_CULLMODE, 2);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 6);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 3);
    PCDeviceSetRenderState(D3DRS_STENCILFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0);
    break;
  case 7:
    PCDeviceSetRenderState(D3DRS_STENCILENABLE, 1);
    PCDeviceSetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
    PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
    PCDeviceSetRenderState(D3DRS_STENCILFUNC, 3);
    PCDeviceSetRenderState(D3DRS_STENCILZFAIL, 1);
    PCDeviceSetRenderState(D3DRS_STENCILPASS, 2);
    PCDeviceSetRenderState(D3DRS_STENCILFAIL, 2);
    PCDeviceSetRenderState(D3DRS_STENCILREF, 0);
    PCDeviceSetRenderState(D3DRS_STENCILMASK, 0xff);
    PCDeviceSetRenderState(D3DRS_STENCILWRITEMASK, 0xff);
    break;
  }
}

// Keeps FUN_006e5860 alive and static: its callers are not known.
void Unk_InlineUser_006e5860(u32 mode) {
  FUN_006e5860(mode);
  FUN_006e5860(mode + 1);
}

// FUNCTION: LEGOBATMAN 0x006e5b00
static __declspec(noinline) void PcDisplaySetHandlerMaterial(i32 material) {
  (*(i32 *)&g_unk029dcbf4) = material;
}

// Keeps PcDisplaySetHandlerMaterial alive and static: its callers are not
// known.
void Unk_InlineUser_006e5b00(i32 material) {
  PcDisplaySetHandlerMaterial(material);
}

// FUNCTION: LEGOBATMAN 0x006e5b10
i32 Unk_006e5b10(void) { return ((i32)g_unk029dcbf4); }

// FUNCTION: LEGOBATMAN 0x006e5b20
static void SetDepthMode(i32 mode) {
  g_unk009a1a7c = mode;
  switch (mode) {
  case 0:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 1:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    break;
  case 2:
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 8);
    break;
  case 3:
    PCDeviceSetRenderState(7, 0);
    break;
  }
}

// Keeps SetDepthMode alive and static until its callers (numtl_unk.cpp,
// nurndrstat_android_unk.cpp) are in this file.
void Unk_InlineUser_006e5b20(u32 attribs) { SetDepthMode((attribs >> 14) & 3); }

// GLOBAL: LEGOBATMAN 0x0094e324
extern u8 PCDeviceStateCacheEnabled;
// GLOBAL: LEGOBATMAN 0x009d6b64
extern i32 g_unk009d6b64;

// FUNCTION: LEGOBATMAN 0x006e5bb0
static void FUN_006e5bb0(i32 mode, u32 arg) {
  if (PCDeviceStateCacheEnabled != 0 && g_unk009d6b64 == mode && mode != 10) {
    return;
  }
  PCDeviceSetRenderState(0xce, 0);
  switch (mode) {
  case 0:
  case 15:
    PCDeviceSetRenderState(0x1b, 0);
    break;
  case 1:
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 6);
    break;
  case 2:
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 2);
    break;
  case 3:
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 3);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 2);
    break;
  case 10:
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, arg);
    PCDeviceSetRenderState(0x19, 7);
    break;
  }
  g_unk009d6b64 = mode;
}

// Keeps the register-convention helper above alive until its callers are
// matched.
void Unk_UserOf_006e5bb0(i32 mode, u32 arg) { FUN_006e5bb0(mode, arg); }

struct Unk6e5cf0 {
  i32 enabled;
  i32 color;
  f32 f8, fc, f10, f14;
};

// FUNCTION: LEGOBATMAN 0x006e5cd0
void Unk_006e5cd0(void) {}

// FUNCTION: LEGOBATMAN 0x006e5ce0
void Unk_006e5ce0(void) {}

// FUNCTION: LEGOBATMAN 0x006e5cf0
static void FUN_006e5cf0(Unk6e5cf0 *t, i32 zero) {
  if (t->enabled != 0) {
    i32 packed = (i32)t->color;
    NUVEC4 colour;
    NUVEC4 params;
    colour.x = (f32)((f32)(packed & 255) / 255.0);
    colour.y = (f32)((f32)((packed >> 8) & 255) / 255.0);
    colour.z = (f32)((f32)((packed >> 16) & 255) / 255.0);
    colour.w = (f32)((f32)((packed >> 24) & 255) / 255.0);
    params.x = t->f8;
    params.y = t->fc;
    params.z = t->f14;
    params.w = t->f10;
    NUVEC4 black = {0.0f, 0.0f, 0.0f, 1.0f};
    FUN_00692d10(0x43, (zero != 0 ? &black.x : &colour.x));
    FUN_00692d10(0x44, &params.x);
  } else {
    NUVEC4 params = {0.0f, 0.0f, 0.0f, 0.0f};
    FUN_00692d10(0x44, &params.x);
  }
}

struct Unk006e5de0State {
  Unk6e5cf0 tex;
  i32 f18;
};
// GLOBAL: LEGOBATMAN 0x009a18c8
i32 g_unk009a18c8 = 1;
// GLOBAL: LEGOBATMAN 0x009a18cc
extern Unk006e5de0State g_unk009a18cc;

// FUNCTION: LEGOBATMAN 0x006e5de0
static __declspec(noinline) void Unk_006e5de0(const Unk006e5de0State *src) {
  g_unk009a18cc = *src;
  if (g_unk009a18c8 == 0) {
    FUN_006e5cf0(&g_unk009a18cc.tex, 0);
  }
}

// Keeps Unk_006e5de0 alive and static: its callers are not known.
void Unk_InlineUser_006e5de0(const Unk006e5de0State *src) { Unk_006e5de0(src); }

// FUNCTION: LEGOBATMAN 0x006e5e10
static __declspec(noinline) void Unk_006e5e10(i32 value) {
  if (g_unk009a18c8 != value) {
    g_unk009a18c8 = value;
    FUN_006e5cf0(&g_unk009a18cc.tex, value);
  }
}

// Keeps Unk_006e5e10 alive and static: its callers are not known.
void Unk_InlineUser_006e5e10(i32 value) { Unk_006e5e10(value); }

// Keeps FUN_006e5cf0 alive and static until its caller (0x006f5e60 cache
// object) is in this file.
void Unk_InlineUser_006e5cf0(Unk6e5cf0 *t, i32 two) { FUN_006e5cf0(t, two); }

// FUNCTION: LEGOBATMAN 0x006e5e30
void Unk_006e5e30(void) {}

// FUNCTION: LEGOBATMAN 0x006e5e40
void Unk_006e5e40(void) {}

// FUNCTION: LEGOBATMAN 0x006e5e50
i32 Unk_006e5e50(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5e60
void Unk_006e5e60(void) {}

// FUNCTION: LEGOBATMAN 0x006e5e70
i32 Unk_006e5e70(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5e80
i32 Unk_006e5e80(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5e90
i32 Unk_006e5e90(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ea0
i32 Unk_006e5ea0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5eb0
i32 Unk_006e5eb0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ec0
i32 Unk_006e5ec0(void *) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ed0
i32 Unk_006e5ed0(void *) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ee0
i32 Unk_006e5ee0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e5ef0
void Unk_006e5ef0(void *, i32, i32 *) {}

// FUNCTION: LEGOBATMAN 0x006e5f00
void Unk_006e5f00(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f10
void Unk_006e5f10(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f20
void Unk_006e5f20(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f30
void Unk_006e5f30(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f40
void Unk_006e5f40(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f50
void Unk_006e5f50(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f60
void Unk_006e5f60(i32, u8) {}

// FUNCTION: LEGOBATMAN 0x006e5f70
void Unk_006e5f70(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f80
void Unk_006e5f80(void) {}

// FUNCTION: LEGOBATMAN 0x006e5f90
i32 Unk_006e5f90(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x006e5fa0
void Unk_006e5fa0(void) {}

// FUNCTION: LEGOBATMAN 0x006e5fb0
void Unk_006e5fb0(void) {}

// FUNCTION: LEGOBATMAN 0x006e5fc0
void Unk_006e5fc0(void *) {}

void Unk_006e40e0(void);

// FUNCTION: LEGOBATMAN 0x006e5fd0
void Unk_006e5fd0(void) {}

// FUNCTION: LEGOBATMAN 0x006e5fe0
void Unk_006e5fe0(void) {}

struct Unk_006e5ff0_Target {
  u8 unk_00[0x1c];
};

struct Unk_006e5ff0_Frame {
  Unk_006e5ff0_Target targets[5];
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e5ff0
Unk_006e5ff0_Target *PCGraphicsFramebufferTarget(Unk_006e5ff0_Frame *frame,
                                                 i32 index) {
  return &frame->targets[index];
}

// FUNCTION: LEGOBATMAN 0x006e6010
void Unk_006e6010(void) {}

// FUNCTION: LEGOBATMAN 0x006e6020
void Unk_006e6020(void) {}

// FUNCTION: LEGOBATMAN 0x006e6030
void Unk_006e6030(void) {}

// FUNCTION: LEGOBATMAN 0x006e6040
void Unk_006e6040(void) {}

// FUNCTION: LEGOBATMAN 0x006e6050
void Unk_006e6050(void) {}

// FUNCTION: LEGOBATMAN 0x006e6060
extern "C" i32 NuTexRead(char *path, variptr_u *cursor, variptr_u end) {
  char buf[0x400];
  if (*path == 0) {
    return 0;
  }
  if (NuStrFixExt(buf, path, "dds", 0x400) == 0) {
    Unk_006e40e0();
    return 0;
  }
  int file = NuFileOpen(buf, 0);
  if (file == 0) {
    return 0;
  }
  int size = (int)NuFileOpenSize(file);
  void *data = NuMemAllocFn(size, __FILE__, 0x45);
  NuFileRead(file, data, size);
  NuFileClose(file);
  NUNATIVETEX *tex = (NUNATIVETEX *)cursor->void_ptr;
  cursor->void_ptr = tex + 1;
  memset(tex, 0, sizeof(*tex));
  tex->image_data = data;
  tex->size = size;
  int id = NuTexCreateNative((nunativetex_s *)tex);
  NuMemFreeFn(data, __FILE__, 0x5c);
  return id;
}

// FUNCTION: LEGOBATMAN 0x006e6170
extern "C" void NuTexCreatePS(NUNATIVETEX *tex) {
  D3DSURFACE_DESC desc;
  if (tex && tex->image_data && tex->size) {
    NudxFw_D3DBeginCriticalSection();
    d3dxCreateTextureFromFileInMemory(tex->image_data, tex->size, &tex->d3dtex);
    tex->d3dtex->GetLevelDesc(0, &desc);
    NudxFw_D3DEndCriticalSection();
    tex->width = desc.Width;
    tex->height = desc.Height;
  }
}

// FUNCTION: LEGOBATMAN 0x006e61d0
void Unk_006e61d0(void) {}

// FUNCTION: LEGOBATMAN 0x006e61e0
extern "C" void NuTexDestroyPS(NUNATIVETEX *tex) {
  if (tex && tex->image_data && tex->size) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture((IDirect3DBaseTexture9 **)&tex->d3dtex);
    NudxFw_D3DEndCriticalSection();
  }
}

// FUNCTION: LEGOBATMAN 0x006e6210
i32 Unk_006e6210(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e6220
int NuTexUnk006e6220(i32, i32) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e6230
extern "C" int NuTexUnk006e6230(i32) { return -1; }

// FUNCTION: LEGOBATMAN 0x006e6240
void NuTexUnk006e6240(i32) {}

// GLOBAL: LEGOBATMAN 0x029dcbbc
IDirect3DCubeTexture9 *g_LegoEnvTexture;
// GLOBAL: LEGOBATMAN 0x029dcbc0
IDirect3DCubeTexture9 *g_PhongEnvTexture;
// GLOBAL: LEGOBATMAN 0x00b0988c
IDirect3DTexture9 *g_permTexture2d;
// GLOBAL: LEGOBATMAN 0x02996568
IDirect3DTexture9 *g_permGradTexture;

// FUNCTION: LEGOBATMAN 0x006e6250
void Unk_006e6250(void) {}

// FUNCTION: LEGOBATMAN 0x006e6260
void _NuTexSetTextureWithStagePS(NUNATIVETEX *tex, u32 stage) {
  PCDeviceSetTexture(stage, tex->d3dtex);
}

// FUNCTION: LEGOBATMAN 0x006e6280
i32 Unk_006e6280(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e6290
extern "C" void NuTexInitExPS(variptr_u *) {
  PCDeviceLoadFileUnk("pc\\stuff\\LegoCubeMap.dds", &g_LegoEnvTexture);
  PCDeviceLoadFileUnk("pc\\stuff\\PhongMap.dds", &g_PhongEnvTexture);
  PCDeviceLoadFileLockedUnk("c:\\cutviewer\\permTexture2d.dds",
                            &g_permTexture2d);
  if (g_permTexture2d == 0) {
    PCDeviceLoadFileLockedUnk("c:\\_PC GSCs\\permTexture2d.dds",
                              &g_permTexture2d);
  }
  PCDeviceLoadFileLockedUnk("c:\\cutviewer\\permGradTexture.dds",
                            &g_permGradTexture);
  if (g_permGradTexture == 0) {
    PCDeviceLoadFileLockedUnk("c:\\_PC GSCs\\permGradTexture.dds",
                              &g_permGradTexture);
  }
}

// FUNCTION: LEGOBATMAN 0x006e6310
void NuTexUnk006e6310(void *, void *, f32, f32, f32, f32, f32) {}

// FUNCTION: LEGOBATMAN 0x006e6320
void Unk_006e6320(void) {}

// FUNCTION: LEGOBATMAN 0x006e6330
void NuTexUnk006e6330() {}

// GLOBAL: LEGOBATMAN 0x009a2190
extern int g_nutex_unresolved_tid; // initialised to -1
// GLOBAL: LEGOBATMAN 0x0099f830
unsigned char g_nutex_unresolved_bits[8328] = {
    68,  68,  83,  32,  124, 0,   0,   0,   7,   16,  8,   0,   128, 0,   0,
    0,   128, 0,   0,   0,   0,   32,  0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   32,  0,   0,   0,   4,   0,   0,   0,   68,  88,  84,  49,  0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   16,  0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   33,  248, 157, 255, 0,   0,   80,
    80,  65,  248, 190, 255, 0,   0,   85,  85,  65,  248, 190, 255, 0,   0,
    85,  85,  65,  248, 190, 255, 0,   0,   85,  85,  65,  248, 190, 255, 0,
    0,   85,  85,  65,  248, 190, 255, 0,   0,   85,  85,  65,  248, 190, 255,
    0,   0,   85,  85,  65,  248, 190, 255, 0,   0,   85,  85,  65,  248, 190,
    255, 0,   0,   85,  85,  65,  248, 190, 255, 0,   0,   85,  85,  65,  248,
    190, 255, 0,   0,   85,  85,  65,  248, 190, 255, 0,   0,   85,  85,  65,
    248, 190, 255, 0,   0,   85,  85,  65,  248, 190, 255, 0,   0,   85,  85,
    65,  248, 190, 255, 0,   0,   85,  85,  65,  248, 190, 255, 0,   0,   85,
    85,  65,  248, 190, 255, 0,   0,   85,  85,  65,  248, 190, 255, 0,   0,
    85,  85,  65,  248, 190, 255, 0,   0,   85,  85,  65,  248, 190, 255, 0,
    0,   85,  85,  65,  248, 190, 255, 0,   0,   85,  85,  65,  248, 190, 255,
    0,   0,   85,  85,  65,  248, 190, 255, 0,   0,   85,  85,  65,  248, 190,
    255, 0,   0,   85,  85,  65,  248, 190, 255, 0,   0,   85,  85,  65,  248,
    190, 255, 0,   0,   85,  85,  65,  248, 190, 255, 0,   0,   85,  85,  65,
    248, 190, 255, 0,   0,   85,  85,  65,  248, 190, 255, 0,   0,   85,  85,
    65,  248, 190, 255, 0,   0,   85,  85,  65,  248, 190, 255, 0,   0,   85,
    85,  33,  248, 157, 255, 0,   0,   5,   5,   65,  248, 190, 255, 80,  80,
    80,  80,  255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   65,  248, 190, 255, 5,   5,   5,   5,   65,  248, 190, 255, 80,
    80,  80,  80,  255, 255, 0,   0,   0,   0,   0,   0,   255, 8,   191, 247,
    85,  5,   5,   5,   191, 8,   159, 239, 85,  0,   0,   0,   191, 8,   159,
    239, 85,  0,   0,   0,   191, 8,   159, 239, 85,  0,   0,   0,   191, 8,
    159, 239, 85,  0,   0,   0,   191, 8,   159, 239, 85,  0,   0,   0,   191,
    8,   159, 239, 85,  0,   0,   0,   191, 8,   159, 239, 85,  0,   0,   0,
    191, 8,   159, 239, 85,  0,   0,   0,   191, 8,   159, 239, 85,  0,   0,
    0,   191, 8,   159, 239, 85,  0,   0,   0,   191, 8,   159, 239, 85,  0,
    0,   0,   191, 8,   159, 239, 85,  0,   0,   0,   191, 8,   159, 239, 85,
    0,   0,   0,   191, 8,   159, 239, 85,  0,   0,   0,   191, 8,   159, 239,
    85,  0,   0,   0,   191, 8,   159, 239, 85,  0,   0,   0,   191, 8,   159,
    239, 85,  0,   0,   0,   191, 8,   159, 239, 85,  0,   0,   0,   191, 8,
    159, 239, 85,  0,   0,   0,   191, 8,   159, 239, 85,  0,   0,   0,   191,
    8,   159, 239, 85,  0,   0,   0,   191, 8,   159, 239, 85,  0,   0,   0,
    191, 8,   159, 239, 85,  0,   0,   0,   191, 8,   159, 239, 85,  0,   0,
    0,   191, 8,   159, 239, 85,  0,   0,   0,   191, 8,   159, 239, 85,  0,
    0,   0,   95,  8,   255, 255, 85,  88,  88,  88,  255, 255, 0,   0,   0,
    0,   0,   0,   65,  248, 190, 255, 5,   5,   5,   5,   65,  248, 190, 255,
    80,  80,  80,  80,  255, 255, 0,   0,   0,   0,   0,   0,   223, 8,   191,
    247, 5,   5,   5,   5,   159, 0,   191, 0,   170, 170, 170, 170, 159, 0,
    191, 0,   170, 170, 170, 170, 159, 0,   191, 0,   170, 170, 170, 170, 159,
    0,   191, 0,   170, 170, 170, 170, 159, 0,   191, 0,   170, 170, 170, 170,
    159, 0,   191, 0,   170, 170, 170, 170, 159, 0,   191, 0,   170, 170, 170,
    170, 159, 0,   191, 0,   170, 170, 170, 170, 159, 0,   191, 0,   170, 170,
    170, 170, 159, 0,   191, 0,   170, 170, 170, 170, 159, 0,   191, 0,   170,
    170, 170, 170, 159, 0,   191, 0,   170, 170, 170, 170, 159, 0,   191, 0,
    170, 170, 170, 170, 159, 0,   191, 0,   170, 170, 170, 170, 159, 0,   191,
    0,   170, 170, 170, 170, 159, 0,   191, 0,   170, 170, 170, 170, 159, 0,
    191, 0,   170, 170, 170, 170, 159, 0,   191, 0,   170, 170, 170, 170, 159,
    0,   191, 0,   170, 170, 170, 170, 159, 0,   191, 0,   170, 170, 170, 170,
    159, 0,   191, 0,   170, 170, 170, 170, 159, 0,   191, 0,   170, 170, 170,
    170, 159, 0,   191, 0,   170, 170, 170, 170, 159, 0,   191, 0,   170, 170,
    170, 170, 159, 0,   191, 0,   170, 170, 170, 170, 159, 0,   191, 0,   170,
    170, 170, 170, 63,  0,   255, 255, 88,  88,  88,  88,  255, 255, 0,   0,
    0,   0,   0,   0,   65,  248, 190, 255, 5,   5,   5,   5,   65,  248, 190,
    255, 80,  80,  80,  80,  255, 255, 0,   0,   0,   0,   0,   0,   255, 16,
    223, 247, 5,   5,   85,  85,  223, 8,   191, 247, 0,   0,   85,  85,  223,
    8,   191, 247, 0,   0,   85,  85,  223, 8,   191, 247, 0,   0,   85,  85,
    223, 8,   191, 247, 0,   0,   85,  85,  223, 8,   191, 247, 0,   0,   85,
    85,  223, 8,   191, 247, 0,   0,   85,  85,  223, 8,   191, 247, 0,   0,
    85,  85,  223, 8,   191, 247, 0,   0,   85,  85,  223, 8,   191, 247, 0,
    0,   85,  85,  223, 8,   191, 247, 0,   0,   85,  85,  223, 8,   191, 247,
    0,   0,   85,  85,  223, 8,   191, 247, 0,   0,   85,  85,  223, 8,   191,
    247, 0,   0,   85,  85,  223, 8,   191, 247, 0,   0,   85,  85,  223, 8,
    191, 247, 0,   0,   85,  85,  223, 8,   191, 247, 0,   0,   85,  85,  223,
    8,   191, 247, 0,   0,   85,  85,  223, 8,   191, 247, 0,   0,   85,  85,
    223, 8,   191, 247, 0,   0,   85,  85,  223, 8,   191, 247, 0,   0,   85,
    85,  223, 8,   191, 247, 0,   0,   85,  85,  223, 8,   191, 247, 0,   0,
    85,  85,  223, 8,   191, 247, 0,   0,   85,  85,  223, 8,   191, 247, 0,
    0,   85,  85,  223, 8,   191, 247, 0,   0,   85,  85,  223, 8,   191, 247,
    0,   0,   85,  85,  127, 8,   255, 255, 88,  88,  85,  85,  255, 255, 0,
    0,   0,   0,   0,   0,   65,  248, 190, 255, 5,   5,   5,   5,   65,  248,
    190, 255, 80,  80,  80,  80,  255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   65,  248, 190, 255, 5,   5,   5,   5,   65,
    248, 190, 255, 80,  80,  80,  80,  255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   65,  248, 190, 255, 5,   5,   5,   5,
    65,  248, 190, 255, 80,  80,  80,  80,  255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 97,  248, 0,   0,   160, 80,  222, 255, 0,   248, 0,   0,
    10,  53,  255, 255, 32,  248, 0,   0,   170, 85,  255, 255, 203, 250, 0,
    0,   2,   1,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 163, 248, 0,   160, 86,  124, 255, 255, 97,  248, 0,
    2,   9,   9,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 162, 248, 0,   128, 88,  112, 255, 255, 163, 248, 0,   2,   1,   1,
    255, 255, 0,   0,   0,   0,   0,   0,   65,  248, 190, 255, 5,   5,   5,
    5,   65,  248, 190, 255, 80,  80,  80,  80,  255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 8,   250, 96,  64,  64,  64,  33,  248, 222, 255, 88,
    84,  84,  84,  255, 255, 162, 248, 222, 216, 216, 216, 190, 255, 0,   248,
    0,   248, 88,  96,  93,  255, 0,   248, 0,   94,  245, 3,   190, 255, 0,
    248, 0,   3,   13,  7,   222, 255, 0,   248, 0,   248, 88,  192, 158, 255,
    97,  248, 0,   115, 85,  37,  163, 248, 158, 255, 85,  88,  80,  153, 190,
    255, 0,   248, 0,   120, 215, 13,  190, 255, 0,   248, 0,   45,  151, 112,
    223, 255, 36,  249, 0,   0,   192, 64,  157, 255, 97,  248, 0,   86,  245,
    9,   255, 255, 98,  248, 0,   47,  53,  54,  255, 255, 0,   248, 0,   128,
    112, 216, 190, 255, 0,   248, 0,   215, 125, 128, 223, 255, 97,  248, 0,
    2,   9,   5,   0,   248, 255, 255, 149, 149, 149, 149, 255, 255, 65,  248,
    9,   9,   9,   9,   255, 255, 65,  248, 0,   224, 112, 128, 190, 255, 0,
    248, 0,   47,  53,  13,  158, 255, 32,  248, 0,   255, 87,  20,  190, 255,
    0,   248, 0,   130, 114, 216, 157, 255, 0,   248, 0,   215, 125, 0,   222,
    255, 0,   248, 0,   2,   9,   7,   157, 255, 33,  248, 0,   96,  92,  54,
    190, 255, 65,  248, 192, 245, 87,  112, 97,  248, 222, 255, 84,  84,  84,
    84,  255, 255, 0,   0,   0,   0,   0,   0,   65,  248, 190, 255, 5,   5,
    5,   5,   65,  248, 190, 255, 80,  80,  80,  80,  255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 170, 250, 64,  64,  64,  128, 223, 255, 97,  248,
    1,   1,   9,   245, 255, 255, 65,  248, 216, 216, 156, 55,  223, 255, 65,
    248, 96,  96,  96,  88,  166, 249, 255, 255, 86,  86,  86,  152, 60,  255,
    65,  248, 7,   7,   7,   53,  223, 255, 0,   248, 192, 192, 192, 124, 223,
    255, 0,   248, 9,   1,   1,   253, 255, 255, 134, 249, 64,  64,  192, 131,
    158, 255, 33,  248, 253, 85,  9,   181, 158, 255, 97,  248, 127, 85,  128,
    95,  157, 255, 0,   248, 130, 2,   192, 98,  255, 255, 130, 248, 85,  126,
    2,   253, 125, 255, 0,   248, 11,  37,  20,  55,  158, 255, 97,  248, 28,
    28,  220, 80,  223, 255, 134, 249, 0,   0,   0,   125, 255, 255, 0,   248,
    38,  54,  39,  13,  255, 255, 231, 249, 192, 192, 192, 87,  255, 255, 0,
    248, 9,   9,   9,   253, 255, 255, 0,   248, 0,   0,   0,   2,   255, 255,
    33,  248, 39,  54,  220, 88,  97,  248, 190, 255, 98,  80,  88,  84,  158,
    255, 130, 248, 212, 84,  156, 80,  255, 255, 98,  248, 255, 85,  0,   255,
    125, 255, 33,  248, 39,  37,  8,   37,  223, 255, 162, 248, 5,   5,   39,
    214, 255, 255, 130, 248, 64,  192, 96,  95,  223, 255, 33,  248, 1,   1,
    1,   45,  255, 255, 0,   0,   0,   0,   0,   0,   65,  248, 190, 255, 5,
    5,   5,   5,   65,  248, 190, 255, 80,  80,  80,  80,  255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    248, 94,  160, 0,   0,   222, 255, 0,   248, 13,  0,   0,   0,   98,  248,
    223, 255, 9,   85,  85,  85,  223, 255, 0,   248, 201, 0,   0,   0,   223,
    255, 130, 248, 149, 0,   0,   0,   130, 248, 222, 255, 1,   85,  85,  85,
    65,  248, 222, 255, 0,   85,  85,  85,  138, 250, 255, 255, 84,  85,  85,
    85,  255, 255, 0,   248, 94,  128, 0,   0,   223, 255, 65,  248, 213, 2,
    0,   0,   255, 255, 199, 249, 98,  0,   0,   0,   255, 255, 98,  248, 85,
    168, 0,   0,   222, 255, 0,   248, 13,  0,   0,   0,   255, 255, 236, 250,
    96,  0,   0,   0,   223, 255, 65,  248, 85,  40,  0,   0,   255, 255, 199,
    249, 3,   0,   0,   0,   222, 255, 33,  248, 87,  0,   0,   0,   65,  248,
    222, 255, 0,   85,  85,  85,  163, 248, 255, 255, 86,  85,  85,  85,  223,
    255, 32,  248, 112, 0,   0,   0,   255, 255, 162, 248, 3,   0,   0,   0,
    255, 255, 73,  250, 96,  0,   0,   0,   222, 255, 32,  248, 85,  40,  0,
    0,   255, 255, 195, 248, 45,  0,   0,   0,   255, 255, 4,   249, 88,  128,
    0,   0,   255, 255, 0,   248, 245, 10,  0,   0,   223, 255, 97,  248, 37,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   65,  248, 190, 255,
    5,   5,   5,   5,   65,  248, 190, 255, 80,  80,  80,  80,  255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   65,  248, 190,
    255, 5,   5,   5,   5,   65,  248, 190, 255, 80,  80,  80,  80,  255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   190, 255, 255, 255, 85,  85,  85,
    149, 255, 255, 92,  255, 0,   0,   0,   170, 255, 255, 92,  255, 0,   0,
    0,   170, 255, 255, 190, 255, 0,   0,   0,   2,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 60,  255, 0,   0,   0,   112, 255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   65,  248,
    190, 255, 5,   5,   5,   5,   65,  248, 190, 255, 80,  80,  80,  80,  255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 8,   250, 192, 64,
    64,  64,  163, 248, 157, 255, 0,   0,   20,  20,  254, 255, 163, 248, 85,
    85,  99,  99,  255, 255, 142, 251, 3,   1,   1,   65,  255, 255, 33,  248,
    0,   0,   186, 85,  130, 248, 255, 255, 85,  85,  85,  88,  255, 255, 65,
    248, 0,   0,   168, 86,  255, 255, 195, 248, 0,   0,   160, 83,  255, 255,
    163, 248, 0,   0,   10,  5,   255, 255, 98,  248, 112, 112, 88,  87,  255,
    255, 0,   248, 0,   0,   170, 85,  255, 255, 65,  248, 0,   0,   160, 90,
    255, 255, 101, 249, 0,   0,   130, 65,  255, 255, 97,  248, 0,   0,   42,
    53,  255, 255, 65,  248, 0,   0,   160, 80,  255, 255, 0,   248, 0,   0,
    130, 125, 255, 255, 130, 248, 0,   0,   11,  53,  255, 255, 98,  248, 0,
    0,   128, 88,  255, 255, 0,   248, 0,   0,   43,  213, 255, 255, 52,  253,
    0,   0,   0,   2,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   65,
    248, 190, 255, 5,   5,   5,   5,   65,  248, 190, 255, 80,  80,  80,  80,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   33,  248, 255, 255, 149,
    85,  85,  85,  222, 255, 32,  248, 67,  64,  64,  64,  255, 255, 73,  250,
    97,  1,   1,   1,   255, 255, 0,   248, 114, 216, 88,  216, 186, 254, 0,
    248, 139, 0,   85,  170, 125, 255, 0,   248, 39,  54,  21,  42,  255, 255,
    4,   249, 92,  96,  128, 96,  251, 254, 33,  248, 115, 213, 21,  221, 166,
    249, 223, 255, 88,  85,  85,  85,  255, 255, 65,  248, 94,  112, 112, 112,
    239, 251, 255, 255, 0,   85,  85,  85,  4,   249, 190, 255, 37,  21,  21,
    21,  223, 255, 36,  249, 129, 1,   1,   1,   125, 255, 65,  248, 55,  52,
    52,  52,  255, 255, 203, 250, 112, 128, 128, 128, 32,  248, 255, 255, 128,
    96,  88,  88,  255, 255, 69,  249, 54,  0,   0,   0,   89,  254, 32,  248,
    148, 39,  87,  167, 89,  254, 0,   248, 96,  192, 85,  170, 255, 255, 0,
    248, 3,   9,   13,  10,  255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    65,  248, 190, 255, 5,   5,   5,   5,   65,  248, 190, 255, 80,  80,  80,
    80,  255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   125, 255, 0,   248, 104, 86,  168, 0,   255, 255, 195,
    248, 41,  149, 47,  0,   223, 255, 4,   249, 80,  96,  0,   0,   190, 255,
    0,   248, 2,   85,  254, 0,   255, 255, 195, 248, 62,  21,  11,  0,   32,
    248, 190, 255, 9,   2,   169, 85,  223, 255, 98,  248, 114, 83,  226, 0,
    255, 255, 227, 248, 9,   37,  15,  0,   255, 255, 0,   248, 112, 96,  128,
    0,   190, 255, 0,   248, 130, 85,  191, 0,   4,   249, 222, 255, 24,  152,
    85,  85,  125, 255, 0,   248, 129, 85,  190, 0,   158, 255, 0,   248, 55,
    213, 170, 0,   32,  248, 158, 255, 149, 9,   165, 85,  255, 255, 130, 248,
    173, 85,  255, 0,   223, 255, 0,   248, 2,   9,   2,   0,   255, 255, 65,
    248, 182, 92,  224, 0,   158, 255, 0,   248, 128, 85,  191, 0,   255, 255,
    98,  248, 11,  9,   2,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   65,  248, 190, 255, 5,   5,   5,   5,   65,  248, 190, 255, 80,  80,
    80,  80,  255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   65,  248, 190, 255, 5,   5,   5,   5,   65,  248, 190, 255, 80,
    80,  80,  80,  255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   65,  248, 190, 255, 5,   5,   5,   5,   65,  248, 190, 255,
    80,  80,  80,  80,  255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   186, 254, 255, 255, 85,  85,  21,  21,  4,   249,
    223, 255, 85,  85,  0,   0,   223, 255, 195, 248, 0,   0,   181, 85,  243,
    252, 255, 255, 85,  85,  85,  84,  255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   190, 255, 65,  248, 0,   224, 86,  39,  255, 255, 130, 248, 0,   47,
    149, 58,  255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   65,  248, 190, 255, 5,   5,   5,   5,   65,  248, 190,
    255, 80,  80,  80,  80,  255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   190,
    255, 0,   248, 28,  28,  156, 92,  255, 255, 97,  248, 96,  64,  122, 213,
    223, 255, 130, 248, 1,   1,   131, 192, 27,  255, 65,  248, 160, 86,  37,
    9,   125, 255, 32,  248, 10,  53,  222, 112, 223, 255, 36,  249, 128, 80,
    224, 2,   255, 255, 130, 248, 165, 85,  245, 7,   223, 255, 195, 248, 2,
    5,   11,  0,   222, 255, 32,  248, 128, 112, 220, 54,  251, 254, 0,   248,
    42,  85,  226, 128, 255, 255, 0,   248, 0,   2,   9,   13,  255, 255, 130,
    248, 168, 87,  94,  112, 125, 255, 97,  248, 160, 87,  229, 3,   190, 255,
    130, 248, 0,   129, 97,  112, 154, 254, 97,  248, 168, 85,  9,   2,   190,
    255, 0,   248, 2,   13,  55,  156, 223, 255, 130, 248, 168, 84,  88,  80,
    92,  255, 65,  248, 168, 85,  233, 0,   222, 255, 0,   248, 0,   3,   9,
    13,  190, 255, 0,   248, 128, 112, 220, 54,  125, 255, 0,   248, 42,  85,
    106, 128, 255, 255, 65,  248, 2,   9,   201, 105, 219, 254, 32,  248, 160,
    87,  45,  3,   157, 255, 0,   248, 2,   37,  158, 216, 190, 255, 255, 255,
    85,  85,  85,  86,  255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   65,  248, 190, 255, 5,   5,   5,   5,   65,  248,
    190, 255, 80,  80,  80,  80,  255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   146, 252, 255, 255, 85,  85,  85,  149,
    255, 255, 0,   248, 220, 28,  158, 85,  157, 255, 4,   249, 215, 80,  64,
    129, 162, 248, 223, 255, 21,  22,  152, 96,  0,   248, 92,  255, 0,   168,
    88,  2,   219, 254, 0,   248, 85,  170, 224, 85,  255, 255, 163, 248, 3,
    2,   162, 82,  190, 255, 0,   248, 7,   7,   167, 85,  223, 255, 0,   248,
    0,   0,   2,   13,  158, 255, 65,  248, 86,  182, 148, 88,  33,  248, 255,
    255, 0,   170, 149, 0,   97,  248, 190, 255, 80,  90,  90,  80,  255, 255,
    0,   248, 112, 112, 122, 85,  255, 255, 0,   248, 0,   0,   42,  213, 223,
    255, 65,  248, 80,  112, 96,  192, 0,   248, 125, 255, 0,   170, 86,  0,
    121, 254, 32,  248, 149, 42,  56,  149, 255, 255, 195, 248, 80,  80,  88,
    84,  190, 255, 97,  248, 0,   0,   130, 97,  190, 255, 0,   248, 13,  13,
    13,  53,  158, 255, 65,  248, 39,  38,  148, 88,  190, 255, 0,   248, 0,
    0,   128, 85,  222, 255, 130, 248, 98,  96,  77,  137, 60,  255, 32,  248,
    85,  171, 9,   85,  56,  254, 0,   248, 85,  170, 160, 213, 255, 255, 125,
    255, 1,   2,   2,   2,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   65,  248, 190, 255, 5,   5,   5,   5,   65,
    248, 190, 255, 80,  80,  80,  80,  255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   60,  255, 255, 255, 149, 85,  85,
    85,  65,  248, 255, 255, 170, 85,  85,  85,  255, 255, 227, 248, 2,   0,
    0,   0,   255, 255, 207, 251, 39,  0,   0,   0,   255, 255, 199, 249, 120,
    0,   0,   0,   255, 255, 171, 250, 181, 0,   0,   0,   255, 255, 174, 251,
    112, 0,   0,   0,   0,   248, 255, 255, 170, 85,  85,  85,  255, 255, 16,
    252, 13,  0,   0,   0,   255, 255, 81,  252, 96,  0,   0,   0,   255, 255,
    73,  250, 213, 0,   0,   0,   255, 255, 117, 253, 9,   0,   0,   0,   255,
    255, 239, 251, 87,  0,   0,   0,   239, 251, 255, 255, 128, 85,  85,  85,
    255, 255, 223, 255, 2,   0,   0,   0,   255, 255, 231, 249, 94,  0,   0,
    0,   255, 255, 12,  251, 45,  0,   0,   0,   255, 255, 239, 251, 92,  0,
    0,   0,   255, 255, 146, 252, 97,  0,   0,   0,   255, 255, 16,  252, 53,
    0,   0,   0,   255, 255, 174, 251, 96,  0,   0,   0,   255, 255, 41,  250,
    213, 0,   0,   0,   113, 252, 255, 255, 86,  85,  85,  85,  255, 255, 73,
    250, 92,  0,   0,   0,   12,  251, 255, 255, 96,  85,  85,  85,  255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   65,  248, 190, 255, 5,   5,   5,   5,
    65,  248, 190, 255, 80,  80,  80,  80,  255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   65,  248, 190, 255, 5,   5,   5,
    5,   65,  248, 190, 255, 80,  80,  80,  80,  255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   65,  248, 190, 255, 5,   5,
    5,   5,   65,  248, 190, 255, 80,  80,  80,  80,  255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   65,  248, 190, 255, 5,
    5,   5,   5,   65,  248, 190, 255, 80,  80,  80,  80,  255, 255, 0,   0,
    0,   0,   0,   0,   225, 39,  255, 255, 85,  37,  37,  37,  225, 55,  253,
    239, 85,  0,   0,   0,   225, 55,  253, 239, 85,  0,   0,   0,   225, 55,
    253, 239, 85,  0,   0,   0,   225, 55,  253, 239, 85,  0,   0,   0,   225,
    55,  253, 239, 85,  0,   0,   0,   225, 55,  253, 239, 85,  0,   0,   0,
    225, 55,  253, 239, 85,  0,   0,   0,   225, 55,  253, 239, 85,  0,   0,
    0,   225, 55,  253, 239, 85,  0,   0,   0,   225, 55,  253, 239, 85,  0,
    0,   0,   225, 55,  253, 239, 85,  0,   0,   0,   225, 55,  253, 239, 85,
    0,   0,   0,   225, 55,  253, 239, 85,  0,   0,   0,   225, 55,  253, 239,
    85,  0,   0,   0,   225, 55,  253, 239, 85,  0,   0,   0,   225, 55,  253,
    239, 85,  0,   0,   0,   225, 55,  253, 239, 85,  0,   0,   0,   225, 55,
    253, 239, 85,  0,   0,   0,   225, 55,  253, 239, 85,  0,   0,   0,   225,
    55,  253, 239, 85,  0,   0,   0,   225, 55,  253, 239, 85,  0,   0,   0,
    225, 55,  253, 239, 85,  0,   0,   0,   225, 55,  253, 239, 85,  0,   0,
    0,   225, 55,  253, 239, 85,  0,   0,   0,   225, 55,  253, 239, 85,  0,
    0,   0,   225, 55,  253, 239, 85,  0,   0,   0,   225, 39,  255, 255, 85,
    88,  88,  88,  255, 255, 0,   0,   0,   0,   0,   0,   65,  248, 190, 255,
    5,   5,   5,   5,   65,  248, 190, 255, 80,  80,  80,  80,  255, 255, 0,
    0,   0,   0,   0,   0,   224, 39,  255, 255, 37,  37,  37,  37,  224, 63,
    224, 23,  170, 170, 170, 170, 224, 63,  224, 23,  170, 170, 170, 170, 224,
    63,  224, 23,  170, 170, 170, 170, 224, 63,  224, 23,  170, 170, 170, 170,
    224, 63,  224, 23,  170, 170, 170, 170, 224, 63,  224, 23,  170, 170, 170,
    170, 224, 63,  224, 23,  170, 170, 170, 170, 224, 63,  224, 23,  170, 170,
    170, 170, 224, 63,  224, 23,  170, 170, 170, 170, 224, 63,  224, 23,  170,
    170, 170, 170, 224, 63,  224, 23,  170, 170, 170, 170, 224, 63,  224, 23,
    170, 170, 170, 170, 224, 63,  224, 23,  170, 170, 170, 170, 224, 63,  224,
    23,  170, 170, 170, 170, 224, 63,  224, 23,  170, 170, 170, 170, 224, 63,
    224, 23,  170, 170, 170, 170, 224, 63,  224, 23,  170, 170, 170, 170, 224,
    63,  224, 23,  170, 170, 170, 170, 224, 63,  224, 23,  170, 170, 170, 170,
    224, 63,  224, 23,  170, 170, 170, 170, 224, 63,  224, 23,  170, 170, 170,
    170, 224, 63,  224, 23,  170, 170, 170, 170, 224, 63,  224, 23,  170, 170,
    170, 170, 224, 63,  224, 23,  170, 170, 170, 170, 224, 63,  224, 23,  170,
    170, 170, 170, 224, 63,  224, 23,  170, 170, 170, 170, 224, 39,  255, 255,
    88,  88,  88,  88,  255, 255, 0,   0,   0,   0,   0,   0,   65,  248, 190,
    255, 5,   5,   5,   5,   65,  248, 190, 255, 80,  80,  80,  80,  255, 255,
    0,   0,   0,   0,   0,   0,   225, 39,  255, 255, 37,  37,  37,  85,  225,
    55,  253, 239, 0,   0,   0,   85,  225, 55,  253, 239, 0,   0,   0,   85,
    225, 55,  253, 239, 0,   0,   0,   85,  225, 55,  253, 239, 0,   0,   0,
    85,  225, 55,  253, 239, 0,   0,   0,   85,  225, 55,  253, 239, 0,   0,
    0,   85,  225, 55,  253, 239, 0,   0,   0,   85,  225, 55,  253, 239, 0,
    0,   0,   85,  225, 55,  253, 239, 0,   0,   0,   85,  225, 55,  253, 239,
    0,   0,   0,   85,  225, 55,  253, 239, 0,   0,   0,   85,  225, 55,  253,
    239, 0,   0,   0,   85,  225, 55,  253, 239, 0,   0,   0,   85,  225, 55,
    253, 239, 0,   0,   0,   85,  225, 55,  253, 239, 0,   0,   0,   85,  225,
    55,  253, 239, 0,   0,   0,   85,  225, 55,  253, 239, 0,   0,   0,   85,
    225, 55,  253, 239, 0,   0,   0,   85,  225, 55,  253, 239, 0,   0,   0,
    85,  225, 55,  253, 239, 0,   0,   0,   85,  225, 55,  253, 239, 0,   0,
    0,   85,  225, 55,  253, 239, 0,   0,   0,   85,  225, 55,  253, 239, 0,
    0,   0,   85,  225, 55,  253, 239, 0,   0,   0,   85,  225, 55,  253, 239,
    0,   0,   0,   85,  225, 55,  253, 239, 0,   0,   0,   85,  225, 39,  255,
    255, 88,  88,  88,  85,  255, 255, 0,   0,   0,   0,   0,   0,   65,  248,
    190, 255, 5,   5,   5,   5,   65,  248, 190, 255, 80,  80,  80,  80,  255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   65,
    248, 190, 255, 5,   5,   5,   5,   65,  248, 190, 255, 80,  80,  80,  80,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    65,  248, 190, 255, 5,   5,   5,   5,   65,  248, 190, 255, 80,  80,  80,
    80,  255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,
    0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,
    0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,
    0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,
    0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255, 255,
    0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,   255,
    255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,   0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0,   0,   0,   0,   0,
    0,   65,  248, 190, 255, 5,   5,   5,   5,   33,  248, 157, 255, 80,  80,
    0,   0,   65,  248, 190, 255, 85,  85,  0,   0,   65,  248, 190, 255, 85,
    85,  0,   0,   65,  248, 190, 255, 85,  85,  0,   0,   65,  248, 190, 255,
    85,  85,  0,   0,   65,  248, 190, 255, 85,  85,  0,   0,   65,  248, 190,
    255, 85,  85,  0,   0,   65,  248, 190, 255, 85,  85,  0,   0,   65,  248,
    190, 255, 85,  85,  0,   0,   65,  248, 190, 255, 85,  85,  0,   0,   65,
    248, 190, 255, 85,  85,  0,   0,   65,  248, 190, 255, 85,  85,  0,   0,
    65,  248, 190, 255, 85,  85,  0,   0,   65,  248, 190, 255, 85,  85,  0,
    0,   65,  248, 190, 255, 85,  85,  0,   0,   65,  248, 190, 255, 85,  85,
    0,   0,   65,  248, 190, 255, 85,  85,  0,   0,   65,  248, 190, 255, 85,
    85,  0,   0,   65,  248, 190, 255, 85,  85,  0,   0,   65,  248, 190, 255,
    85,  85,  0,   0,   65,  248, 190, 255, 85,  85,  0,   0,   65,  248, 190,
    255, 85,  85,  0,   0,   65,  248, 190, 255, 85,  85,  0,   0,   65,  248,
    190, 255, 85,  85,  0,   0,   65,  248, 190, 255, 85,  85,  0,   0,   65,
    248, 190, 255, 85,  85,  0,   0,   65,  248, 190, 255, 85,  85,  0,   0,
    65,  248, 190, 255, 85,  85,  0,   0,   65,  248, 190, 255, 85,  85,  0,
    0,   65,  248, 190, 255, 85,  85,  0,   0,   65,  248, 190, 255, 85,  85,
    0,   0,   33,  248, 157, 255, 5,   5,   0,   0,   0,   0,   128, 63,  0,
    0,   128, 63};

// FUNCTION: LEGOBATMAN 0x006e6340
int NuTexGetUnresolvedTextureTIDPS() {
  if (g_nutex_unresolved_tid == -1) {
    NUNATIVETEX *tex =
        (NUNATIVETEX *)NuMemAllocFn(sizeof(*tex), __FILE__, 0x107);
    memset(tex, 0, sizeof(*tex));
    tex->image_data = g_nutex_unresolved_bits;
    tex->size = 0x2080;
    g_nutex_unresolved_tid = NuTexCreateNative(tex);
  }
  return g_nutex_unresolved_tid;
}

// Bits per pixel by texture format; case bodies are in source order, the
// jump table is by case value.
// FUNCTION: LEGOBATMAN 0x006e6390
int NuTexFormatBpp(int format) {
  switch (format) {
  case 0:
  case 1:
    return 16;
  case 2:
    return 24;
  case 3:
    return 32;
  case 5:
  case 20:
    return 8;
  case 4:
    return 4;
  default:
    return 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e6400
i32 NuTexImageSize(i32 type, i32 width, i32 height) {
  return NuTexFormatBpp(type) * width * height / 8;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e6430
i32 NuTexImageSizeMips(i32 type, i32 width, i32 height, i32 mips) {
  i32 bits = NuTexFormatBpp(type);
  i32 size = (bits * width * height) >> 3;
  i32 level;

  for (level = 0; level < mips;) {
    level++;
    size += ((width >> level) * (height >> level) * bits) >> 3;
  }
  return size;
}

static void PCGraphicsError(...);

struct NuTexBmpColour {
  u8 blue, green, red, reserved;
};
struct NuTexBmpFileHeader { // 2 + the 14 file bytes
  u16 pad;
  u16 type;
  u32 size;
  u16 reserved1;
  u16 reserved2;
  u32 data_offset;
};
struct NuTexBmpInfoHeader { // 40
  u32 size;
  i32 width;
  i32 height;
  u16 planes;
  u16 bit_count;
  u32 compression;
  u32 image_size;
  i32 x_pels;
  i32 y_pels;
  u32 colours_used;
  u32 colours_important;
};
struct NuTexBmp { // 0x24
  i32 type;
  i32 width;
  i32 height;
  i32 mips;
  u8 *data;    // 0x10
  u8 *palette; // 0x14
  i32 unk18[3];
};

// GLOBAL: LEGOBATMAN 0x029dddf0
char g_unk029dddf0[128];
// GLOBAL: LEGOBATMAN 0x029dde70
NuTexBmpColour g_unk029dde70[256];

// FUNCTION: LEGOBATMAN 0x006e6490
i32 _NuTexReadBitmapMM2(char *path, i32 mips, NuTexBmp *bitmap) {
  i32 file;
  NuTexBmpFileHeader file_header;
  NuTexBmpInfoHeader info_header;
  i32 palette_size;
  i32 width;
  i32 height;
  i32 levels;
  i32 row_size;
  i32 size;
  u8 *row;
  u8 *top;
  u8 *bottom;
  NuTexBmpColour swapped;
  u8 blue;
  i32 i;

  file = NuFileOpen(path, 0);
  if (file != 0) {
    if (bitmap != NULL) {
      memset(bitmap, 0, sizeof(*bitmap));
      NuFilePos(file);
      NuFileRead(file, &file_header.type, 14);
      NuFileRead(file, &info_header, sizeof(info_header));
      switch (info_header.bit_count) {
      case 32:
        bitmap->type = 3;
        palette_size = 0;
        break;
      case 24:
        bitmap->type = 2;
        palette_size = 0;
        break;
      case 4:
        bitmap->type = 4;
        palette_size = 0x40;
        NuFileRead(file, g_unk029dde70, 0x40);
        for (i = 0; i < 0x10; i++) {
          swapped = g_unk029dde70[i];
          blue = swapped.blue;
          swapped.blue = swapped.red;
          swapped.red = blue;
          g_unk029dde70[i] = swapped;
        }
        break;
      case 8:
        bitmap->type = 5;
        palette_size = 0x400;
        NuFileRead(file, g_unk029dde70, 0x400);
        for (i = 0; i < 0x100; i++) {
          swapped = g_unk029dde70[i];
          blue = swapped.blue;
          swapped.blue = swapped.red;
          swapped.red = blue;
          g_unk029dde70[i] = swapped;
        }
        break;
      default:
        PCGraphicsError(info_header.bit_count, path);
        break;
      }
      bitmap->width = info_header.width;
      bitmap->height = info_header.height;
      bitmap->mips = mips;
      row_size = (NuTexFormatBpp(bitmap->type) * info_header.width + 7) / 8;
      width = info_header.width;
      height = info_header.height;
      levels = mips + 1;
      size = 0;
      do {
        i32 level_size = NuTexFormatBpp(bitmap->type) * height * width / 8;
        width >>= 1;
        height >>= 1;
        levels--;
        size += level_size;
      } while (levels != 0);
      bitmap->data = (u8 *)NuMemAllocFn(
          size,
          "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\pc\\"
          "nutex_pc.cpp",
          0x1c3);
      if (palette_size != 0) {
        bitmap->palette = (u8 *)NuMemAllocFn(
            palette_size,
            "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\pc\\"
            "nutex_pc.cpp",
            0x1c6);
      } else {
        bitmap->palette = NULL;
      }
      _flushall();
      NuFileSeek(file, file_header.data_offset, 0);
      NuFileRead(file, bitmap->data,
                 NuTexFormatBpp(bitmap->type) * bitmap->height * bitmap->width /
                     8);
      row = (u8 *)NuMemAllocFn(
          row_size,
          "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\pc\\"
          "nutex_pc.cpp",
          0x1ce);
      top = bitmap->data;
      bottom =
          top +
          NuTexFormatBpp(bitmap->type) * bitmap->height * bitmap->width / 8 -
          row_size;
      while (bottom > top) {
        memcpy(row, top, row_size);
        memcpy(top, bottom, row_size);
        memcpy(bottom, row, row_size);
        top += row_size;
        bottom -= row_size;
      }
      NuMemFreeFn(row,
                  "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\pc\\"
                  "nutex_pc.cpp",
                  0x1dd);
      if (palette_size != 0) {
        memcpy(bitmap->palette, g_unk029dde70, palette_size);
      }
    }
    NuFileClose(file);
    return 1;
  }
  sprintf(g_unk029dddf0, "Cannot open file: %s", path);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006e6830
NuTexBmp *FUN_006e6830(char *path) {
  NuTexBmp *bitmap =
      (NuTexBmp *)NuMemAllocFn(sizeof(NuTexBmp),
                               "c:\\tt\\legobatman1_clean\\batman_"
                               "resub2\\nu2api\\nu3d\\pc\\nutex_pc.cpp",
                               0x20f);
  if (!_NuTexReadBitmapMM2(path, 0, bitmap)) {
    NuMemFreeFn(bitmap,
                "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\pc\\"
                "nutex_pc.cpp",
                0x213);
    return NULL;
  }
  return bitmap;
}

static inline void *Alloc(u32 *p, i32 size) {
  void *r = (void *)((*p + 0x7f) & ~0x7f);
  *p = ((*p + 0x7f) & ~0x7f) + size;
  return r;
}

// FUNCTION: LEGOBATMAN 0x006e6880
u32 NuTexUnk006e6880(u32 *offset, i32 unused, i32 tex_id, i32 w, i32 h,
                     i32 mode) {
  u32 ret = 0;
  IDirect3DTexture9 *tex = NuTextureGetDimensions(tex_id)->d3dtex;
  D3DLOCKED_RECT lr;
  tex->LockRect(0, &lr, 0, 0x10);
  switch (mode) {
  case 0: {
    void *dst = Alloc(offset, w * h * 4);
    memcpy(dst, lr.pBits, w * h * 4);
    ret = (u32)dst;
    break;
  }
  case 1: {
    void *dst = Alloc(offset, w * h * 16);
    memcpy(dst, lr.pBits, w * h * 16);
    ret = (u32)dst;
    break;
  }
  }
  tex->UnlockRect(0);
  return ret;
}

struct Unk6e6920Info {
  i32 w; // 0x00
  i32 h; // 0x04
  char pad8[0x38 - 8];
  i32 fmt; // 0x38
};
struct Unk6e6920Tex {
  char pad0[0xc];
  u32 w; // 0x0c
  u32 h; // 0x10
  char pad14[0x1c - 0x14];
  u32 mips; // 0x1c
  char pad20[0x80 - 0x20];
  char data[1]; // 0x80
};
u8 PcGetFlag009d58f8(void);
int bgProcIsBgThread(void);
extern i32 g_unk0094c074;

// FUNCTION: LEGOBATMAN 0x006e6920
void FUN_006e6920(Unk6e6920Info *info, Unk6e6920Tex *tex, u32 size,
                  IDirect3DTexture9 **out) {
  *out = 0;
  i32 format = 0;
  u32 skip = 0;
  i32 type = info->fmt;
  if ((type == 1 || type == 2 || type == 6) && info->w > 16 && info->h > 16) {
    if (g_unk0094c074 == 0) {
      skip = 1;
    }
    const char *data = tex->data;
    u32 levels = tex->mips < 1 ? 1 : tex->mips;
    switch (type) {
    case 1:
    case 2:
      format = 0x31545844;
      break;
    case 6:
      format = 0x35545844;
      break;
    default:
      Unk_006e40d0();
      break;
    }
    if (skip >= levels) {
      skip = 0;
    }
    NudxFw_D3DBeginCriticalSection();
    u32 w = tex->w >> skip < 1 ? 1 : tex->w >> skip;
    u32 h = tex->h >> skip < 1 ? 1 : tex->h >> skip;
    PCDeviceCreateTexture(h, w, levels - skip, 0, format, 1, (void **)out);
    NudxFw_D3DEndCriticalSection();
    if (bgProcIsBgThread() != 0 && PcGetFlag009d58f8() != 0) {
      Sleep(10);
    }
    const char *src = data;
    u32 hh = tex->h;
    u32 ww = tex->w;
    for (u32 i = 0; i != levels; i++) {
      u32 bh = hh >> 2 < 1 ? 1 : hh >> 2;
      u32 bw = ww >> 2 < 1 ? 1 : ww >> 2;
      u32 row = bh * (format == 0x31545844 ? 8 : 16);
      if (i < skip) {
        src += row * bw;
      } else {
        D3DLOCKED_RECT lr;
        NudxFw_D3DBeginCriticalSection();
        HRESULT hr = (*out)->LockRect(i - skip, &lr, 0, 0);
        NudxFw_D3DEndCriticalSection();
        if (hr >= 0) {
          char *dst = (char *)lr.pBits;
          for (u32 n = 0; n != bw; n++) {
            memcpy(dst, src, row);
            src += row;
            dst += lr.Pitch;
          }
          NudxFw_D3DBeginCriticalSection();
          (*out)->UnlockRect(i - skip);
          NudxFw_D3DEndCriticalSection();
        }
      }
      hh = hh >> 1 >= 1 ? hh >> 1 : 1;
      ww = ww >> 1 >= 1 ? ww >> 1 : 1;
    }
  } else {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceCreateTextureFromMemoryEx(tex, size, -3, -3, -1, 0, 0, 1, -1, -1, 0,
                                      0, 0, (void **)out);
    NudxFw_D3DEndCriticalSection();
  }
}

// GLOBAL: LEGOBATMAN 0x029dcbd8
extern i32 g_unk029dcbd8;

// FUNCTION: LEGOBATMAN 0x006e6b90
void Unk_006e6b90(void) {
  g_unk029dcbd8 = 0;
  g_nutex_029dcbdc = 0;
}

// FUNCTION: LEGOBATMAN 0x006e6ba0
void NuTexUnk006e6ba0() {
  g_nutex_029dcbd4 = 1;
  g_nutex_029dcbdc = 0;
}

// The fields of NUMTL the water table update reads.
struct WaterMaterial {
  u8 pad00[0x60];
  f32 transform_scale; // 0x60
  u8 pad64[0x6c - 0x64];
  f32 amplitude; // 0x6c
};

// GLOBAL: LEGOBATMAN 0x029dcbe0
WaterMaterial *g_nutex_029dcbe0;
// GLOBAL: LEGOBATMAN 0x029dcbe4
extern i32 g_nutex_029dcbe4;
// GLOBAL: LEGOBATMAN 0x00ad31b8
i32 g_unk00ad31b8;
// GLOBAL: LEGOBATMAN 0x009a18bc
f32 g_unk009a18bc = 0.26666668f;
// GLOBAL: LEGOBATMAN 0x009a18c0
f32 g_unk009a18c0 = 0.7f;
// GLOBAL: LEGOBATMAN 0x029be638
NUVEC4 g_unk029be638[32];
// GLOBAL: LEGOBATMAN 0x029f3d20
extern "C" NUMTX CameraMtx;

// FUNCTION: LEGOBATMAN 0x006e6bc0
void FUN_006e6bc0(f32 time, i32 unused, WaterMaterial *material) {
  NUMTX matrix;
  NUVEC scale;
  u32 seed;
  f32 radius;
  i32 i;
  scale.x = 0.5f;
  scale.y = 0.5f;
  scale.z = 0.5f;
  if (g_nutex_029dcbe0 == NULL) {
    g_nutex_029dcbe0 = material;
  }
  if (g_nutex_029dcbe4 != g_unk00ad31b8) {
    g_unk009a18c0 += material->transform_scale * g_unk009a18bc;
  }
  if (g_nutex_029dcbe0 == material && g_nutex_029dcbe4 == g_unk00ad31b8) {
    return;
  }
  g_nutex_029dcbe4 = g_unk00ad31b8;
  g_nutex_029dcbe0 = material;
  NuMtxInvR(&matrix, &CameraMtx);
  NuMtxScale(&matrix, &scale);
  matrix.m03 = matrix.m13 = matrix.m23 = 0.0f;
  seed = 0x11;
  radius = material->amplitude * time;
  NuRandFloatSeeded(&seed);
  for (i = 0; i < 32; ++i) {
    NUVEC point;
    NUVEC transformed;
    f64 speed =
        (NuRandFloatSeeded(&seed) * (f64)0.4f + (f64)0.8f) * g_unk009a18c0;
    point.x = NuRandFloatSeeded(&seed) * (f64)6.283f + speed;
    point.x = NuSinApprox((i32)(point.x * (f64)10430.378f)) * radius;
    point.y = 0.0f;
    speed = (NuRandFloatSeeded(&seed) * (f64)0.4f + (f64)0.7f) * g_unk009a18c0;
    point.z = NuRandFloatSeeded(&seed) * (f64)6.283f + speed;
    point.z = NuSinApprox((i32)(point.z * (f64)10430.378f)) * radius;
    NuVecMtxTransformH(&transformed, &point, &matrix);
    g_unk029be638[i].x = transformed.x;
    g_unk029be638[i].y = transformed.y;
    g_unk029be638[i].z = 1.0f;
    g_unk029be638[i].w = point.x;
  }
}

// FUNCTION: LEGOBATMAN 0x006e6d80
void NuTexUnk006e6d80() {
  if (g_nutex_029dcbe8) {
    g_nutex_029dcbe8->Release();
    g_nutex_029dcbe8 = 0;
  }
}

// ID3DXEffect, down to the one method used here.
struct WaterEffect;
struct WaterEffectVt {
  u8 pad00[0x90];
  i32(__stdcall *SetVectorArray)(WaterEffect *, const char *, const void *,
                                 u32);
};
struct WaterEffect {
  WaterEffectVt *vt;
};
struct WaterSurface {
  u8 pad00[0x3c];
  i32 first_vertex; // 0x3c
};
struct WaterGeom {
  u8 pad00[0x10];
  i32 vertex_count; // 0x10
  u8 pad14[0x2c - 0x14];
  WaterSurface *surface; // 0x2c
  u8 pad30[0x48 - 0x30];
  void *vertex_buffer; // 0x48
  u8 pad4c[0x6c - 0x4c];
  i32 stream_format; // 0x6c
};
struct WaterVertex { // 0x24
  NUVEC position;
  u8 pad0c[0x24 - 0xc];
};
struct Unk_VtObj2;
struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride);

// FUNCTION: LEGOBATMAN 0x006e6da0
void _NuWaterPrepareVertexData(i32 unused, WaterGeom *geom,
                               WaterEffect *effect) {
  u32 seed;
  WaterVertex *vertices;
  f32 *indices;
  f32 *index;
  WaterVertex *vertex;
  i32 i;
  effect->vt->SetVectorArray(effect, "mtxWaterTable", g_unk029be638, 32);
  if (g_nutex_029dcbe8 == NULL) {
    PCDeviceCreateVertexBuffer(0x17700, 0x208, 0, 0,
                               (void **)&g_nutex_029dcbe8);
  }
  NudxFw_D3DBeginCriticalSection();
  FUN_005314f0(geom->surface->first_vertex * 0x24, geom->vertex_count * 0x24,
               (i32)&vertices, 0, (Unk_VtObj2 *)geom->vertex_buffer);
  FUN_005314f0(0, 0, (i32)&indices, 0x2000, (Unk_VtObj2 *)g_nutex_029dcbe8);
  index = indices;
  vertex = vertices;
  for (i = 0; i < geom->vertex_count; ++i) {
    f32 x = vertex[i].position.x;
    f32 z = vertex[i].position.z;
    u32 cell_x = (u32)x;
    u32 cell_z = (u32)z;

    seed = (((cell_z << 2) ^ cell_x) << 3) ^ (cell_z * cell_x);
    index[i] = (f32)(((i32)(NuRandFloatSeeded(&seed) * 1.5 + z) +
                      (i32)(NuRandFloatSeeded(&seed) * 1.5 + x)) &
                     0x1f);
  }
  FUN_00531520((Unk_VtObj *)geom->vertex_buffer);
  FUN_00531520((Unk_VtObj *)g_nutex_029dcbe8);
  if (geom->stream_format == 0x400 || geom->stream_format == 0x480) {
    PCDeviceSetStreamSource(2, g_nutex_029dcbe8, 0, 4);
  } else {
    PCDeviceSetStreamSource(1, g_nutex_029dcbe8, 0, 4);
  }
  NudxFw_D3DEndCriticalSection();
}

// FUNCTION: LEGOBATMAN 0x006e6f90
void Unk_006e6f90(void) { Unk_006e40e0(); }

// FUNCTION: LEGOBATMAN 0x006e6fa0
void NuTexUnk006e6fa0(float f) { NuShaderObjectBaseSetWaterSpeed(f); }

// FUNCTION: LEGOBATMAN 0x006e6fb0
void Unk_006e6fb0(void) {}

// FUNCTION: LEGOBATMAN 0x006e6fc0
void FUN_006e6fc0(void) { Unk_006e40e0(); }

// FUNCTION: LEGOBATMAN 0x006e6fd0
void Unk_006e6fd0(void) { Unk_006e40e0(); }

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

// FUNCTION: LEGOBATMAN 0x006e6fe0
static __declspec(noinline) void Unk_006e6fe0(u32 reg, i32 floats,
                                              const f32 *data) {
  PCDeviceSetVertexShaderConstantsF(reg, data, (floats + 3) / 4);
}

// Keeps Unk_006e6fe0 alive and static until its caller is in this file.
void Unk_InlineUser_006e6fe0(u32 reg, i32 floats, const f32 *data) {
  Unk_006e6fe0(reg, floats, data);
}

// FUNCTION: LEGOBATMAN 0x006e7000
static __declspec(noinline) void Unk_006e7000(u32 reg, i32 floats,
                                              const f32 *data) {
  PCDeviceSetPixelShaderConstantsF(reg, data, (floats + 3) / 4);
}

// Keeps Unk_006e7000 alive and static until its caller is in this file.
void Unk_InlineUser_006e7000(u32 reg, i32 floats, const f32 *data) {
  Unk_006e7000(reg, floats, data);
}

// FUNCTION: LEGOBATMAN 0x006e7020
static void FUN_006e7020(void **pair) {
  if (pair) {
    if (g_nutex_029dcbec != pair[0]) {
      PCDeviceSetVertexShader((IDirect3DVertexShader9 *)pair[0]);
      g_nutex_029dcbec = pair[0];
    }
    if (g_nutex_029dcbf0 != pair[1]) {
      PCDeviceSetPixelShader((IDirect3DPixelShader9 *)pair[1]);
      g_nutex_029dcbf0 = pair[1];
    }
  } else {
    PCDeviceSetVertexShader((IDirect3DVertexShader9 *)0);
    PCDeviceSetPixelShader((IDirect3DPixelShader9 *)0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
}

// Keeps FUN_006e7020 alive and static until its callers (0x006f3d80,
// 0x006f8a70, ...) are in this file.
void Unk_InlineUser_006e7020(void **a, void **b, void **c) {
  FUN_006e7020(a);
  FUN_006e7020(b);
  FUN_006e7020(c);
  FUN_006e7020(0);
}

NuTexMat16 g_unk029965f8;
NuTexMat16 g_unk02996118;
extern u32 g_unk00ad3b80;
extern u32 g_unk00ad3b84;
extern u32 g_unk00ad3b88;
extern u32 g_unk00ad3b8c;
extern u32 g_unk0299659c;
u32 g_unk029965a0;
u32 g_unk029965a4;
u32 g_unk029965a8;
u8 g_unk02993f74;
// GLOBAL: LEGOBATMAN 0x00b09808
u32 PCDeviceSamplerInvalidation[16][2];
// GLOBAL: LEGOBATMAN 0x00b09888
void *g_unk00b09888;
extern char g_unk012449d0[];

// FUNCTION: LEGOBATMAN 0x006e7090
void Unk_006e7090(void) {
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
}

// FUNCTION: LEGOBATMAN 0x006e70a0
void __stdcall Unk_006e70a0(u32 reg, const f32 *data, i32 floats) {
  PCDeviceSetVertexShaderConstantsF(reg, data, (floats + 3) / 4);
}

// FUNCTION: LEGOBATMAN 0x006e70d0
void __stdcall Unk_006e70d0(u32 reg, const f32 *data, i32 floats) {
  PCDeviceSetPixelShaderConstantsF(reg, data, (floats + 3) / 4);
}

// FUNCTION: LEGOBATMAN 0x006e7100
void Unk_006e7100(void **pair) { FUN_006e7020(pair); }

// FUNCTION: LEGOBATMAN 0x006e7110
void Unk_006e7110(void) {
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
}

// FUNCTION: LEGOBATMAN 0x006e7120
void NuTexResetState(void) {
  g_unk00b109d0 = *(NuTexMat16 *)&numtx_identity;
  (*(NuTexMat16 *)&g_unk029965b0) = *(NuTexMat16 *)&numtx_identity;
  g_unkb08080 = *(NuTexMat16 *)&numtx_identity;
  g_unk029965f8 = *(NuTexMat16 *)&numtx_identity;
  g_unk02996118 = *(NuTexMat16 *)&numtx_identity;
  g_unk0299659c = g_unk00ad3b80;
  g_unk029965a0 = g_unk00ad3b84;
  g_unk029965a4 = g_unk00ad3b88;
  g_unk029965a8 = g_unk00ad3b8c;
  for (i32 i = 0; i != 16; i++) {
    PCDeviceSamplerInvalidation[i][1] = 0;
    PCDeviceSamplerInvalidation[i][0] = (u32)g_unk012449d0;
  }
  memset(PCDeviceSamplerInvalidation, 0xff,
         sizeof(PCDeviceSamplerInvalidation));
  memset(g_unk00b10a18, 0, 0xc0);
  g_unk02993f74 = 0;
}

// The six dwords at 0x00b0ba90 are a D3DVIEWPORT9 (MinZ 0, MaxZ 1).
// FUNCTION: LEGOBATMAN 0x006e7200
void NuTexSetViewport(int x, int y, int w, int h) {
  g_nutex_viewport.X = x;
  g_nutex_viewport.Y = y;
  g_nutex_viewport.Width = w;
  g_nutex_viewport.Height = h;
  g_nutex_viewport.MinZ = 0.0f;
  g_nutex_viewport.MaxZ = 1.0f;
  NuVpSubmit(&g_nutex_viewport);
}

// FUNCTION: LEGOBATMAN 0x006e7250
void FUN_006e7250(i32 *x, i32 *y, i32 *width, i32 *height) {
  *x = g_nutex_viewport.X;
  *y = g_nutex_viewport.Y;
  *width = g_nutex_viewport.Width;
  *height = g_nutex_viewport.Height;
}

// GLOBAL: LEGOBATMAN 0x009a18e4
extern f32 g_unk009a18e4;
// GLOBAL: LEGOBATMAN 0x009a1a18
extern f32 g_unk009a1a18;
// GLOBAL: LEGOBATMAN 0x009a1a1c
extern f32 g_unk009a1a1c;
// GLOBAL: LEGOBATMAN 0x009a1a20
extern f32 g_unk009a1a20;
// GLOBAL: LEGOBATMAN 0x009a1a24
extern f32 g_unk009a1a24;
// GLOBAL: LEGOBATMAN 0x029de270
extern NUMTX g_unk029de270;
// GLOBAL: LEGOBATMAN 0x029de2b0
extern NUMTX g_unk029de2b0;
// GLOBAL: LEGOBATMAN 0x029de2f0
extern NUMTX g_unk029de2f0;

// FUNCTION: LEGOBATMAN 0x006e7280
void FUN_006e7280(NUMTX *view, NUMTX *projection) {
  NUVEC scale;
  NUVEC translation;
  scale.z = 1.0f;
  translation.z = translation.y = translation.x = 0.0f;
  scale.x = g_unk009a1a18;
  scale.y = g_unk009a1a1c;
  NuMtxSetScale(&g_unk029de2f0, &scale);
  translation.x = g_unk009a1a20;
  translation.y = g_unk009a1a24;
  NuMtxSetTranslation(&g_unk029de2b0, &translation);
  NuMtxMulH(&g_unk029de270, projection, &g_unk029de2f0);
  NuMtxMulH(&g_unk029de270, &g_unk029de270, &g_unk029de2b0);
  *(NUMTX *)&g_unk00b109d0 = *view;
  *(NUMTX *)(NuTexMat16 *)&g_unk029965b0 = g_unk029de270;
  NUMTX view_inverse;
  NuMtxInvH(&view_inverse, (NUMTX *)&g_unk00b109d0);
  NUVEC4 *origin = (NUVEC4 *)&g_unk0299659c;
  origin->x = view_inverse.m30 / view_inverse.m33;
  origin->y = view_inverse.m31 / view_inverse.m33;
  origin->z = view_inverse.m32 / view_inverse.m33;
  origin->w = g_unk009a18e4;
  FUN_00692d10(0x59, &g_unk0299659c);
  NuMtxMulH((NUMTX *)&g_unkb08080, (NUMTX *)&g_unk00b109d0,
            (NUMTX *)(NuTexMat16 *)&g_unk029965b0);
  NuMtxInvH((NUMTX *)&g_unk029965f8, (NUMTX *)&g_unkb08080);
  FUN_00692d10(0x12, &g_unk00b109d0);
  FUN_00692d10(0x13, &g_unkb08080);
  f32 fovy;
  f32 aspect;
  f32 z_near;
  f32 z_far;
  NuMtxGetPerspectiveD3D((NUMTX *)(NuTexMat16 *)&g_unk029965b0, &fovy, &aspect,
                         &z_near, &z_far);
  NUVEC4 depth = {z_near, z_far, z_far - z_near,
                  1.0f / ((NUMTX *)(NuTexMat16 *)&g_unk029965b0)->m22};
  FUN_00692d10(0x45, &depth);
  NUVEC4 frustum;
  NuMtxGetFrustumD3D((NUMTX *)(NuTexMat16 *)&g_unk029965b0, &frustum.x,
                     &frustum.y, &frustum.z, &frustum.w, &z_near, &z_far);
  frustum.y -= frustum.x;
  frustum.w -= frustum.z;
  FUN_00692d10(0x46, &frustum);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_nutex_pc(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
  NuVecScaleInline(v + 8, v, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_nutex_pc(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
}

// Keeps the vector add/sub copies above alive.
void Unk_InlineUser_AddSub_006e41f0(f32 *v) {
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
}

// Keeps the vector dot/magnitude copies above alive.
void Unk_InlineUser_Dot_006e4280(f32 *v) { v[13] = NuVecMagSqrInline(v); }

// Keeps the vector wrapper copies above alive.
void Unk_InlineUser_VecWrap_006e4250(f32 *v) {
  NuVec4NormInline(v, v + 4);
  NuVecCrossInline(v, v + 4, v + 8);
  NuVecMtxTransformInline(v, v + 4, v + 8);
}

extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);

// FUNCTION: LEGOBATMAN 0x006e7480
i32 Unk_006e7480(i32 a) { return a; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7490
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple) {
  union {
    f32 value;
    u32 bits;
  } bias;

  PCDeviceSetSamplerState(stage, D3DSAMP_MAXMIPLEVEL, tuple[0] & 15);
  if ((((tuple[0] >> 4) ^ tuple[0]) & 15) == 0) {
    bias.value = -10.0f;
    PCDeviceSetSamplerState(stage, D3DSAMP_MIPMAPLODBIAS, bias.bits);
  } else {
    bias.value = 0.0f;
    PCDeviceSetSamplerState(stage, D3DSAMP_MIPMAPLODBIAS, bias.bits);
  }
  PCDeviceSetSamplerState(stage, D3DSAMP_ADDRESSU, (tuple[0] >> 8) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_ADDRESSV, (tuple[0] >> 11) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_ADDRESSW, (tuple[0] >> 14) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_MAGFILTER, (tuple[0] >> 17) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_MINFILTER, (tuple[0] >> 20) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_MIPFILTER, (tuple[0] >> 23) & 7);
  PCDeviceSetSamplerState(stage, D3DSAMP_BORDERCOLOR, tuple[1]);
  PCDeviceSamplerInvalidation[stage][0] = tuple[0];
  PCDeviceSamplerInvalidation[stage][1] = tuple[1];
}

#define NUMTL_ZMODE_OFF 3 /* no z buffer */

#define NUMTL_ZMODE_ALWAYS 2 /* z write without a z test */

#define NUMTL_ZMODE_READ_ONLY 1 /* z test, no z write */

#define NUMTL_ZMODE_NORMAL 0 /* z test (less or equal) and z write */

extern i32 NuDisplayHandlerZMode;

static void PCDisplayHandlerSetZMode(i32 mode) {
  NuDisplayHandlerZMode = mode;
  switch (mode) {
  case NUMTL_ZMODE_NORMAL:
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZFUNC, 4);
    break;
  case NUMTL_ZMODE_READ_ONLY:
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 0);
    PCDeviceSetRenderState(D3DRS_ZFUNC, 4);
    break;
  case NUMTL_ZMODE_ALWAYS:
    PCDeviceSetRenderState(D3DRS_ZENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZWRITEENABLE, 1);
    PCDeviceSetRenderState(D3DRS_ZFUNC, 8);
    break;
  case NUMTL_ZMODE_OFF:
    PCDeviceSetRenderState(D3DRS_ZENABLE, 0);
    break;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7570
extern "C" void PCDisplayHandlerSetZModeHook(i32 mode) {
  PCDisplayHandlerSetZMode(mode);
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
typedef struct nutexbmp_s { // size 0x24
  i32 type;                 // 0x00
  i32 width;                // 0x04
  i32 height;               // 0x08
  i32 mips;                 // 0x0c
  u8 *data;                 // 0x10
  u8 *palette;              // 0x14
  u32 unknown_18[3];        // 0x18
} NUTEXBMP;

i32 NuQFntScanY;

extern i32 NuQFntScanX;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// FUNCTION: LEGOBATMAN 0x006e7580
void Unk_006e7580(i32 mode, u32 arg) { FUN_006e5bb0(mode, arg); }

// FUNCTION: LEGOBATMAN 0x006e75a0
void Unk_006e75a0(void) { Unk_006e40d0(); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e75b0
void NuQFntAsciiToQCode(VUFNT *font, u16 *encoded, const char *text) {
  while (*text != '\0') {
    *encoded = UnicodeToIndexFast(font->unicode_map, font->unicode_count,
                                  (u16)(i16)*text);
    text++;
    encoded++;
  }
  *encoded = 0;
}

// FUNCTION: LEGOBATMAN 0x006e7600
static i32 NuQFntColumnDiffers8(NUTEXBMP *bitmap, i32 x, i32 y, i32 count,
                                i32 value) {
  i32 width = bitmap->width;
  u8 *texel = bitmap->data + width * y + x;
  i32 i;

  for (i = 0; i < count; i++) {
    if (*texel != value) {
      return 1;
    }
    texel += width;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006e7640
static i32 NuQFntColumnOpaque32(NUTEXBMP *bitmap, i32 x, i32 y, i32 count) {
  i32 width = bitmap->width;
  u8 *alpha = bitmap->data + (width * y + x) * 4 + 3;
  i32 i;

  for (i = 0; i < count && y + i < bitmap->height; i++) {
    if (*alpha != 0) {
      return 1;
    }
    alpha += width * 4;
  }
  return 0;
}

static i32 NuQFntFindGlyphEnd8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y,
                               i32 value) {
  while (1) {
    if (!NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
      return 1;
    }
    (*x)++;
    if (*x >= bitmap->width) {
      *x = 0;
      *y += count;
      if (*y + count >= bitmap->height) {
        return 0;
      }
    }
  }
}

static i32 NuQFntFindGlyphStart8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y,
                                 i32 value) {
  while (1) {
    if (NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
      return 1;
    }
    (*x)++;
    if (*x >= bitmap->width) {
      *x = 0;
      *y += count;
      if (*y + count >= bitmap->height) {
        return 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e7690
// does not compile yet: C2084: function 'i32 NuQFntFindGlyphStart8(NUTEXBMP
// *,i32,i32 *,i32 *,i32)' already has a body
#if 0
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuQFntFindGlyphStart8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y, i32 value) {
        while (1) {
            if (NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
                return 1;
            }
            (*x)++;
            if (*x >= bitmap->width) {
                *x = 0;
                *y += count;
                if (*y + count >= bitmap->height) {
                    return 0;
                }
            }
        }
    }
#endif

// FUNCTION: LEGOBATMAN 0x006e7700
// does not compile yet: C2084: function 'i32 NuQFntFindGlyphEnd8(NUTEXBMP
// *,i32,i32 *,i32 *,i32)' already has a body
#if 0
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuQFntFindGlyphEnd8(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y, i32 value) {
        while (1) {
            if (!NuQFntColumnDiffers8(bitmap, *x, *y, count, value)) {
                return 1;
            }
            (*x)++;
            if (*x >= bitmap->width) {
                *x = 0;
                *y += count;
                if (*y + count >= bitmap->height) {
                    return 0;
                }
            }
        }
    }
#endif

// FUNCTION: LEGOBATMAN 0x006e7770
// does not compile yet: C3861: 'NuQFntColumnOpaque32': identifier not found
#if 0
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuQFntFindGlyphStart32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
        while (1) {
            if (NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
                return 1;
            }
            (*x)++;
            if (*x >= bitmap->width) {
                *x = 0;
                *y += count;
                if (*y + count >= bitmap->height) {
                    return 0;
                }
            }
        }
    }
#endif

// FUNCTION: LEGOBATMAN 0x006e77f0
// does not compile yet: C3861: 'NuQFntColumnOpaque32': identifier not found
#if 0
// from saga-pc nu2api/nu3d_pc_includes.cpp
i32 NuQFntFindGlyphEnd32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
        while (1) {
            if (!NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
                return 1;
            }
            (*x)++;
            if (*x >= bitmap->width) {
                *x = 0;
                *y += count;
                if (*y + count >= bitmap->height) {
                    return 0;
                }
            }
        }
    }
#endif

// GLOBAL: LEGOBATMAN 0x00b1ba78
i32 g_unk00b1ba78;
// GLOBAL: LEGOBATMAN 0x00b1ba7c
void *g_unkb1ba7c;
// GLOBAL: LEGOBATMAN 0x00b1bf68
VARIPTR g_stream_b1bf68;
// GLOBAL: LEGOBATMAN 0x00b1bf6c
f32 g_unk00b1bf6c;
// GLOBAL: LEGOBATMAN 0x02993f78
u32 g_stream_used_2993f78;
// GLOBAL: LEGOBATMAN 0x02995e00
NUMTX clip_test_mtx;
// GLOBAL: LEGOBATMAN 0x02995e4c
f32 g_unk02995e4c;
// GLOBAL: LEGOBATMAN 0x029960d0
NUMTX RndrStateTransform;
// GLOBAL: LEGOBATMAN 0x02996110
i32 g_unk02996110;
// GLOBAL: LEGOBATMAN 0x029d1070
extern i32 g_unk029d1070;

// FUNCTION: LEGOBATMAN 0x006e7880
void Unk_006e7880(void) {
  NuQFntScanY = 0;
  NuQFntScanX = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7890
i32 NuQFntNextGlyph8(NUTEXBMP *bitmap, i32 count, i32 value, f32 *x, f32 *y,
                     f32 *width) {
  i32 exhausted = 0;
  i32 start;

  if (!NuQFntFindGlyphStart8(bitmap, count, &NuQFntScanX, &NuQFntScanY,
                             value)) {
    exhausted = 1;
    NuQFntScanX = 0;
    NuQFntScanY = 0;
  }
  *x = (f32)NuQFntScanX;
  *y = (f32)NuQFntScanY;
  start = NuQFntScanX;
  if (!NuQFntFindGlyphEnd8(bitmap, count, &NuQFntScanX, &NuQFntScanY, value)) {
    exhausted = 1;
    NuQFntScanX = bitmap->width;
    NuQFntScanY = bitmap->height;
  }
  *width = (f32)(NuQFntScanX - start);
  return exhausted;
}

static i32 NuQFntFindGlyphEnd32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
  while (1) {
    if (!NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
      return 1;
    }
    (*x)++;
    if (*x >= bitmap->width) {
      *x = 0;
      *y += count;
      if (*y + count >= bitmap->height) {
        return 0;
      }
    }
  }
}

static i32 NuQFntFindGlyphStart32(NUTEXBMP *bitmap, i32 count, i32 *x, i32 *y) {
  while (1) {
    if (NuQFntColumnOpaque32(bitmap, *x, *y, count)) {
      return 1;
    }
    (*x)++;
    if (*x >= bitmap->width) {
      *x = 0;
      *y += count;
      if (*y + count >= bitmap->height) {
        return 0;
      }
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7950
i32 NuQFntNextGlyph32(NUTEXBMP *bitmap, i32 count, f32 *x, f32 *y, f32 *width) {
  i32 exhausted = 0;
  i32 start;

  if (!NuQFntFindGlyphStart32(bitmap, count, &NuQFntScanX, &NuQFntScanY)) {
    exhausted = 1;
    NuQFntScanY = 0;
    NuQFntScanX = 0;
  }
  *x = (f32)NuQFntScanX;
  *y = (f32)NuQFntScanY;
  start = NuQFntScanX;
  if (!NuQFntFindGlyphEnd32(bitmap, count, &NuQFntScanX, &NuQFntScanY)) {
    exhausted = 1;
    NuQFntScanX = bitmap->width;
    NuQFntScanY = bitmap->height;
  }
  *width = (f32)(NuQFntScanX - start);
  return exhausted;
}

// saga-pc nu3d_pc_includes.cpp: the print is compiled out; the store through
// a pointer to its own local emits nothing but keeps the call, and lets the
// compiler see the callee clobbers no registers.
static void PCGraphicsError(...) {
  i32 length;
  i32 *out = &length;
  *out = 0;
}

// The copies of NuQFntMapLookup inlined into NuQFntCreateBitmap. Calling it
// from the lookup itself widens the u16 returns, so the body is repeated.
static __forceinline u16 NuQFntMapFind(VUCHARIDX *map, i32 count, u16 unicode) {
  for (u16 i = 0; i < count; i++) {
    if (map[i].unicode == unicode) {
      return map[i].index;
    }
  }
  return 0xffff;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7a00
static __declspec(noinline) u16 NuQFntMapLookup(VUCHARIDX *map, i32 count,
                                                u16 unicode) {
  for (u16 i = 0; i < count; i++) {
    if (map[i].unicode == unicode) {
      return map[i].index;
    }
  }
  return 0xffff;
}

// Keeps NuQFntMapLookup alive and static until its caller is in this file.
u16 Unk_InlineUser_006e7a00(VUCHARIDX *map, i32 count, u16 unicode) {
  return NuQFntMapLookup(map, count, unicode);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7a30
static i32 NuQFntMapAdd(VUCHARIDX *map, i32 slot, u16 unicode, u16 index) {
  if (slot > 808 || slot < 0) {
    PCGraphicsError();
  }
  map[slot].unicode = unicode;
  map[slot].index = index;
  return slot + 1;
}

// The fields of NUMTL the font material set-up writes.
#include "../numtl.h"

i32 NuTexGetWidth(i32 tex_id);
i32 NuTexGetHeight(i32 tex_id);

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7a60
static i32 NuQFntAtlasReadPS(VUFNT *font, i32 texture_id, i32 flags, i32 plane,
                             VARIPTR *buffer, VARIPTR end) {
  struct nuqfnt_render_data_s *platform;
  struct numtl_s *material;

  NuTexGetWidth(texture_id);
  NuTexGetHeight(texture_id);
  buffer->addr = (buffer->addr + 15) & ~15U;
  font->platform_data = (struct nuqfnt_render_data_s *)buffer->void_ptr;
  buffer->addr += sizeof(struct nuqfnt_render_data_s);
  platform = font->platform_data;
  font->x_scale = &platform->x_scale;
  font->y_scale = &platform->y_scale;
  font->color_abgr = &platform->colour;
  font->material = NuMtlCreateEx(1, plane);
  if (font->material != NULL) {
    font->material->diffuse_r = 1.0f;
    font->material->diffuse_g = 1.0f;
    font->material->diffuse_b = 1.0f;
    font->material->attribs.word =
        (font->material->attribs.word & ~0x1000U) | 0x2000U;
    font->material->attribs.word |= 0xc000U;
    font->material->opacity = 1.0f;
    font->material->attribs.word = (font->material->attribs.word & ~14U) | 1U;
    font->material->attribs.word |= 0x40000U;
    font->material->tex_id = (i16)texture_id;
    material = font->material;
    if (flags & 8) {
      material->attribs.word2 &= ~4U;
    } else {
      material->attribs.word2 |= 4U;
    }
    font->material->attribs.word =
        (font->material->attribs.word & ~0x10000U) | 0x20000U;
    if (flags & 2) {
      font->material->attribs.word &= ~15U;
    } else {
      font->material->attribs.word = (font->material->attribs.word & ~14U) | 1U;
    }
    if (flags & 0x40) {
      font->material->attribs.word &= ~0xc000U;
    } else if (flags & 0x20) {
      font->material->attribs.word =
          (font->material->attribs.word & ~0x8000U) | 0x4000U;
    } else {
      font->material->attribs.word |= 0xc000U;
    }
    if (flags & 4) {
      font->material->attribs.word =
          (font->material->attribs.word & ~0x20U) | 0x10U;
    } else if (flags & 0x10) {
      font->material->attribs.word =
          (font->material->attribs.word & ~0x10U) | 0x20U;
    } else {
      font->material->attribs.word &= ~0x30U;
    }
    NuMtlUpdate(font->material);
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7bc0
int NuQFntMapCompare(const void *a, const void *b) {
  u16 left = ((const VUCHARIDX *)a)->unicode;
  u16 right = ((const VUCHARIDX *)b)->unicode;

  if (left < right) {
    return -1;
  }
  return left != right;
}

int NuStrLenW(const unsigned short *s);
unsigned char NuToUpper(unsigned char c);
extern "C" void qsort(void *base, size_t count, size_t size,
                      int (*compare)(const void *, const void *));

static inline NuTexBmp *NuTexCreateBmp(char *path) {
  NuTexBmp *bitmap =
      (NuTexBmp *)NuMemAllocFn(sizeof(NuTexBmp), __FILE__, 0x20f);
  if (!_NuTexReadBitmapMM2(path, 0, bitmap)) {
    NuMemFreeFn(bitmap, __FILE__, 0x213);
    return NULL;
  }
  return bitmap;
}

static inline void NuQFntScanReset(void) {
  NuQFntScanY = 0;
  NuQFntScanX = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e7bf0
VUFNT *NuQFntCreateBitmap(char *path, i32 cell_height, i32 baseline,
                          i32 key_colour, u16 *text, i32 flags, i32 plane,
                          VARIPTR *buffer, VARIPTR end) {
  f32 width;
  f32 y;
  f32 x;
  i32 max_count;
  i32 count;
  NUTEXBMP *bitmap;
  VUCHARIDX map[808];
  VUFNTCHAR glyphs[750];
  NUNATIVETEX *texture;
  VUFNT *font;
  i32 index;
  i32 next;
  i32 c;
  i32 size;
  u16 glyph;
  i32 texture_id;
  u16 *str;

  font = NULL;
  NuStrLenW(text);
  memset(glyphs, 0, sizeof(glyphs));
  memset(map, 0xff, sizeof(map));
  bitmap = (NUTEXBMP *)NuTexCreateBmp(path);
  if (bitmap != NULL) {
    if (bitmap->type != 5) {
      if (bitmap->type != 3) {
        PCGraphicsError();
      }
    } else {
      for (c = 0; c < 256; c++) {
        if (c == key_colour) {
          bitmap->palette[c * 4 + 3] = 0;
        } else {
          ((u32 *)bitmap->palette)[c] |= 0x7f000000;
        }
      }
    }

    index = 1;
    NuQFntScanReset();
    max_count = 0;
    for (str = text; *str != 0; str++) {
      // Skip the slots that characters with their own fixed slot occupy.
      if (index == ' ') {
        index = '!';
      }
      if (index == '!') {
        index = '"';
      }
      if (index == '%') {
        index = '&';
      }
      if (index == '?') {
        index = '@';
      }
      if (index == '.') {
        index = '/';
      }
      if (index == ',') {
        index = '-';
      }
      if (index == '0') {
        index = ':';
      }
      if (index == 'A') {
        index = '[';
      }
      if (index == 'a') {
        index = '{';
      }
      if (index == '[') {
        index = '\\';
      }
      if (index == ']') {
        index = '^';
      }
      if (*str == ' ') {
        continue;
      }
      if ((*str >= 'a' && *str <= 'z') || (*str >= 'A' && *str <= 'Z') ||
          (*str >= '0' && *str <= '9') || *str == '!' || *str == '?' ||
          *str == '.' || *str == ',' || *str == '%' || *str == '[' ||
          *str == ']') {
        if (bitmap->type == 5) {
          NuQFntNextGlyph8(bitmap, cell_height, key_colour, &x, &y, &width);
        } else {
          NuQFntNextGlyph32(bitmap, cell_height, &x, &y, &width);
        }
        glyphs[*str].x = x;
        glyphs[*str].y = y;
        glyphs[*str].width = width;
        next = NuQFntMapAdd(map, *str, *str, *str);
        if (max_count <= next) {
          max_count = next;
        }
      } else {
        if (bitmap->type == 5) {
          NuQFntNextGlyph8(bitmap, cell_height, key_colour, &x, &y, &width);
        } else {
          NuQFntNextGlyph32(bitmap, cell_height, &x, &y, &width);
        }
        glyphs[index].x = x;
        glyphs[index].y = y;
        glyphs[index].width = width;
        index = NuQFntMapAdd(map, index, *str, (u16)index);
        next = index + 1;
        if (max_count <= next) {
          max_count = next;
        }
      }
    }

    glyphs[' '].x = 0.0f;
    glyphs[' '].y = 0.0f;
    glyphs[' '].width = (f32)(cell_height >> 2);
    count = max_count;
    map[' '].unicode = ' ';
    map[' '].index = ' ';

    // Lower case letters without a cell borrow the upper case glyph.
    for (c = 'a'; c <= 'z'; c++) {
      if (map[c].unicode == 0xffff) {
        glyph = NuQFntMapFind(map, count, NuToUpper((u8)c));
        if (glyph != 0xffff) {
          NuQFntMapAdd(map, c, (u16)c, glyph);
          if (max_count <= c) {
            max_count = c;
          }
        }
      }
    }
    // Accented lower case letters fall back to their upper case forms.
    for (c = 0xe0; c <= 0xff; c++) {
      if (NuQFntMapFind(map, index, (u16)c) == 0xffff) {
        glyph = NuQFntMapFind(map, count, NuToUpper((u8)c));
        if (glyph != 0xffff) {
          index = NuQFntMapAdd(map, index, (u16)c, glyph);
        }
      }
    }
    // Curly quotes reuse the apostrophe.
    if (NuQFntMapFind(map, index, 0x91) == 0xffff) {
      glyph = NuQFntMapFind(map, count, '\'');
      if (glyph != 0xffff) {
        index = NuQFntMapAdd(map, index, 0x91, glyph);
      }
    }
    if (NuQFntMapFind(map, index, 0x92) == 0xffff) {
      glyph = NuQFntMapFind(map, count, '\'');
      if (glyph != 0xffff) {
        index = NuQFntMapAdd(map, index, 0x92, glyph);
      }
    }
    if (index <= 'z') {
      index = '{';
    }
    qsort(map, index, sizeof(VUCHARIDX), NuQFntMapCompare);

    texture = (NUNATIVETEX *)buffer->void_ptr;
    buffer->addr += sizeof(*texture);
    memset(texture, 0, sizeof(*texture));
    texture->width = bitmap->width;
    texture->height = bitmap->height;
    PCDeviceCreateTexture(bitmap->width, bitmap->height, bitmap->mips, 0, 0x15,
                          1, (void **)&texture->d3dtex);
    texture_id = NuTexCreateNative((nunativetex_s *)texture);
    if (texture_id == 0) {
      PCGraphicsError();
    }
    {
      D3DLOCKED_RECT locked;
      IDirect3DTexture9 *resource = NuTextureGetDimensions(texture_id)->d3dtex;
      if (resource->LockRect(0, &locked, NULL, 0) >= 0) {
        u8 *source = bitmap->data;
        i32 row_size = bitmap->width * 4;
        u8 *destination = (u8 *)locked.pBits;
        for (i32 row = 0; row < bitmap->height; row++) {
          memcpy(destination, source, row_size);
          destination += locked.Pitch;
          source += row_size;
        }
        resource = NuTextureGetDimensions(texture_id)->d3dtex;
        resource->UnlockRect(0);
      }
    }
    NuMemFreeFn(bitmap->data,
                "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\pc\\"
                "nuqfnt_PC.cpp",
                0x264);
    NuMemFreeFn(bitmap,
                "c:\\tt\\legobatman1_clean\\batman_resub2\\nu2api\\nu3d\\pc\\"
                "nuqfnt_PC.cpp",
                0x265);
    NuTexGetWidth(texture_id);
    NuTexGetHeight(texture_id);

    font = (VUFNT *)((buffer->addr + 15) & ~15U);
    buffer->addr = ((buffer->addr + 15) & ~15U) + sizeof(VUFNT);
    memset(font, 0, sizeof(VUFNT));
    font->glyph_count = count;
    font->height = (f32)cell_height;
    font->unicode_count = index;
    font->legacy_font = NULL;
    font->baseline = (f32)baseline;
    font->ic_gap = 0.0f;
    font->space_width = glyphs[' '].width;

    buffer->addr = (buffer->addr + 15) & ~15U;
    font->glyphs = (VUFNTCHAR *)buffer->void_ptr;
    buffer->addr += font->glyph_count * sizeof(VUFNTCHAR);
    memcpy(font->glyphs, glyphs, font->glyph_count * sizeof(VUFNTCHAR));
    for (size = font->glyph_count * sizeof(VUFNTCHAR); size & 15; size += 4) {
      *(u32 *)buffer->void_ptr = 0;
      buffer->addr += 4;
    }

    buffer->addr = (buffer->addr + 15) & ~15U;
    font->unicode_map = (VUCHARIDX *)buffer->void_ptr;
    buffer->addr += font->unicode_count * sizeof(VUCHARIDX);
    memcpy(font->unicode_map, map, font->unicode_count * sizeof(VUCHARIDX));
    buffer->addr = (buffer->addr + 15) & ~15U;
    font->size = buffer->addr - (u32)font;
    NuQFntAtlasReadPS(font, texture_id, flags, plane, buffer, end);
  }
  return font;
}

// FUNCTION: LEGOBATMAN 0x006e4920
extern "C" void PCGraphicsEffectTextureDimensions(nueffecttex_s *info,
                                                  u16 shift, i32 *width,
                                                  i32 *height) {
  *width = (info->width >> shift) & ~1;
  *height = (info->height >> shift) & ~1;
}
