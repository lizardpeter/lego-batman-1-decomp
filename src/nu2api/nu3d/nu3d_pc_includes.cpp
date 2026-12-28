// nu2api/nu3d/nu3d_includes.cpp: placed by tools/new.py; file name unproven.

#include "../../batman/cnuconsole_unk_api.h"
#include "../../batman/cnuconsole_unk_vars.h"
#include "../../batman/pc/d3dCore.h"
#include "../../batman/pcsettings.h"
#include "../gamelib/listman_gen_api.h"
#include "../nucore/common.h"
#include "../nucore/numem_unk_api.h"
#include "../nucore/nuthread.h"
#include "../nucore/pc/nufile_pc_api.h"
#include "../numath/nufloat.h"
#include "../numath/numath_includes_api.h"
#include "../numath/nutrig.h"
#include "../numath/nutrig_unk.h"
#include "../numath/nuvec.h"
#include "../numath/nuvec4_state.h"
#include "../numath/nuvec4_unk_api.h"
#include "../nustreamprocess/nustreamprocess.h"
#include "../nuwin32/d3dCalls_unk_api.h"
#include "nu3d_includes_api.h"
#include "nu3d_includes_vars.h"
#include "nu3d_pc_includes_api.h"
#include "nu3d_pc_includes_vars.h"
#include "nu3d_types.h"
#include "numtl.h"
#include "nurndrstat.h"
#include "nutex.h"
#include "unk_00528e10_api.h"
#include <string.h>
// nu2api/nu3d: NuMainFilterGen (RTTI vtable 0x8982bc; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nu3d_includes.cpp anchor at 0x701e80; unproven.

#include "../../gameapi/unk_0058b6d0_vars.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx.h"
#include "../numath/numtx_api.h"
#include "../numath/numtx_identity.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nuvec4.h"
#include "../nuwin32/pcdevicestatecache.h"
#include "nupostfilter.h"
#include <math.h>
// nu2api/nu3d_includes.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api_types.h"
#include "../nucore/nuapi_unk.h"
#include "../nucore/numem.h"
#include "../nucore/nupad_gen_api.h"
#include "../nucore/nustring.h"
#include "../nucore/nutime_unk_api.h"
#include "../numath/nuplane.h"
#include "nucamera.h"
#include "nurndr_dbg.h"
#include <stddef.h>
// nu2api/nu3d: NuEdgeAAFilterGen (RTTI vtable 0x897d7c; saga
// nupostfilter_generic.cpp), after the nu3d_includes.cpp anchor
// at 0x701e80. File boundary unproven.

// nu2api/nu3d: NuSSAOFilterGen (RTTI vtable 0x897dc4; saga
// nupostfilter_generic.cpp). File boundary unproven.

#include "../numath/numath_includes_vars.h"
#include <stdlib.h>
// nu2api/nu3d/nu3d_includes.cpp is named by the allocations in
// NuMovieGrabBegin. The Mac symbols place NuFileWriteBlockHeader,
// NuFileEndBlock and WriteAVIIndexEntry immediately before the public
// NuMovieGrab functions.

#include "numoviegrab.h"
#include <stdio.h>
// nu2api/nu3d/nu3d_includes.cpp (leaked __FILE__ in Destroy).

#include "../../batman/job_occlusion_api.h"
#include "../../batman/move_unk_api.h"
#include "../../batman/unk_005be5b0_api.h"
#include "../../gameapi/ai/aisys_unk.h"
#include "../../gameapi/gameobject_unk.h"
#include "../nucore/nufile.h"
#include "../nucore/virtualstackallocator.h"
#include "../nufile/nufpar.h"
#include "../nufile/nufpar_com_unk_api.h"
#include "../numath/nufloat_unk_api.h"
#include "../numath/numath_types.h"
#include "../numath/nuvec_api.h"
#include "nugscn_unk.h"
#include "nuhgobj_unk.h"
#include "nuhspecial.h"
#include "nuqfnt.h"
#include "nuspecial.h"
#include "nuwind.h"
#include "pc/effectsurface.h"
#include "pc/pc_types.h"
#include "shader_uniforms.h"
#include "unk_00694a00_api.h"
#include "unk_0069c950_api.h"
#include <d3d9.h>
#include <d3dx9math.h>
#include <float.h>
#include <stdarg.h>
#include <windows.h>
#include <xmemory>
#include <xmmintrin.h>
// nu2api/nu3d, file unknown (between nugscn_dlist.cpp and numtl_dlist.cpp,
// after NuPostFilter::copy/blur7x7): NuDeferredFilter (RTTI vtable 0x89835c),
// the PC NuDeferredFilterGen.

#include "../../batman/unk_0051e910_api.h"
#include <stdexcept>
#include <vector>
#include <xutility>

// GLOBAL: LEGOBATMAN 0x029e3dc0
Unk_029f2b30_s g_unk029e3dc0[16];

struct Unk00693010Shader;
void NuShaderManagerReleaseShader(Unk00693010Shader *shader);
extern "C" void *NuShaderManagerRetrieveShader(const void *desc,
                                               const void *material);
extern "C" void *NuShaderManagerRetrieveShaderVariant(const void *desc,
                                                      const void *material,
                                                      i32 variant);
char *Unk_006930b0(u32 index);
i32 FUN_007a46d0(i32 a, i32 b);

// Debug reports, empty in this build. VC8 drops the format string of a call of
// such a static function, but keeps the call and its other arguments, once a
// pointer was among those in an earlier call. The texts are not known. Names
// made up.
// FUNCTION: LEGOBATMAN 0x006e40c0
static void NuErrorUnk006e40c0(const char *format, ...) {}

// FUNCTION: LEGOBATMAN 0x006e40d0
static void NuErrorUnk006e40d0(const char *format, ...) {}

// FUNCTION: LEGOBATMAN 0x006e40e0
static void NuErrorUnk006e40e0(const char *format, ...) {}

// FUNCTION: LEGOBATMAN 0x006e40f0
static void NuErrorUnk006e40f0(const char *format, ...) {}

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
// GLOBAL: LEGOBATMAN 0x029dcbd4
static int g_nutex_029dcbd4;
// GLOBAL: LEGOBATMAN 0x029dcbdc
static int g_nutex_029dcbdc;
// GLOBAL: LEGOBATMAN 0x029dcbe8
static IUnknown *g_nutex_029dcbe8;
// GLOBAL: LEGOBATMAN 0x029dcbec
nushaderprogram_s g_curShaders;
// GLOBAL: LEGOBATMAN 0x00b0ba90
static D3DVIEWPORT9 g_nutex_viewport;
// GLOBAL: LEGOBATMAN 0x00b0bab0
static f32 g_unk00b0bab0;
// GLOBAL: LEGOBATMAN 0x00b0baf8
static f32 g_unk00b0baf8;
struct numtx_s;
typedef numtx_s NUMTX;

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
// nu3d_pc_includes.cpp against a second static copy; this stand-in goes when
// the two files become the one translation unit they were.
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

// FUNCTION: LEGOBATMAN 0x006e44f0
void CD3DCore::FUN_006e44f0() {
  PCDeviceSetVertexDeclaration(screen_uv_declaration);
}

struct Unk_006e4500_s {
  char *name;
  i32 value;
};

// GLOBAL: LEGOBATMAN 0x012449d0
static char g_unk012449d0[24309152];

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
    return d3dCore.f744_744;
  case 14:
    return d3dCore.f748;
  case 15:
    return d3dCore.f74c;
  default:
    return -1;
  }
}

// FUNCTION: LEGOBATMAN 0x006e4630
static __declspec(noinline) i32 Unk_006e4630(i32 format) {
  if (format == d3dCore.f744_744) {
    return 13;
  }
  if (format == d3dCore.f74c) {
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
inline NuPostFilterGen::~NuPostFilterGen() {}

// FUNCTION: LEGOBATMAN 0x006e46c0
void NuPostFilterGen::initTextureResources(i32 width, i32 height) {}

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

struct nueffecttex_s;
// GLOBAL: LEGOBATMAN 0x00b10ad8
nueffecttex_s g_unk00b10ad8[32];
// GLOBAL: LEGOBATMAN 0x0299656c
u8 g_unk0299656c[32];
// GLOBAL: LEGOBATMAN 0x0299658c
static u32 g_rndr_299658c;
u32 NuRndrFxColour;
// GLOBAL: LEGOBATMAN 0x02996598
static void *g_unk02996598;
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
nueffecttex_s *Unk_006e4750(void) { return d3dCore.render_textures[0]; }

// FUNCTION: LEGOBATMAN 0x006e4760
nueffecttex_s *Unk_006e4760(void) { return d3dCore.render_textures[1]; }

// FUNCTION: LEGOBATMAN 0x006e4770
nueffecttex_s *Unk_006e4770(void) { return d3dCore.render_textures[2]; }

// FUNCTION: LEGOBATMAN 0x006e4780
nueffecttex_s *Unk_006e4780(void) {
  if (d3dCore.depth_texture) {
    return d3dCore.depth_texture;
  }
  return d3dCore.render_textures[3];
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

extern "C" void *memset(void *p, int v, u32 n);
extern "C" void *memset(void *, int, unsigned int);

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
    PCDeviceCreateDepthSurface(
        t->width, t->height, PCGraphicsFormatToD3d(format),
        d3dCore.GetMultisampleType(), d3dCore.GetMultisampleQuality(), TRUE,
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

struct IDirect3DTexture9;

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
  if (fmt == d3dCore.f744_744) {
    r = 13;
  } else if (fmt == d3dCore.f74c) {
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
    p->f30 = nuapi.frame_count;
  }
}

// FUNCTION: LEGOBATMAN 0x006e5290
void SetUnk6e5290Value(nueffecttex_s *p) {
  if (p != NULL) {
    p->f34 = nuapi.frame_count;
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

struct PCTexEffect;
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
// GLOBAL: LEGOBATMAN 0x00b10a18
Unk_00b10a18_s g_unk00b10a18;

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
struct Unk006f6410Obj;
void FUN_006964a0(char *, Unk006f6410Obj *);

struct Unk006f6410Obj {
  char pad0[0x3c];
  i32 f3c;
  u32 f40;
  char pad44[0x1f0 - 0x44];
  u32 f1f0;
  i16 f1f4;
  i16 f1f6;
  char pad1f8[0x270 - 0x1f8];
  u32 f270;
  char pad274[0x2bc - 0x274];
  i32 f2bc;
};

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

// FUNCTION: LEGOBATMAN 0x006e54e0
u8 *Unk_006e54e0(void) { return ((u8 *)&g_unk00b10a18.f_30); }

// FUNCTION: LEGOBATMAN 0x006e54f0
char *Unk_006e54f0(void) { return g_unk00b10a18.f_0; }

// FUNCTION: LEGOBATMAN 0x006e5500
u8 *Unk_006e5500(void) { return (u8 *)g_unk00b10a18.f_90; }

// FUNCTION: LEGOBATMAN 0x006e5510
u8 *Unk_006e5510(void) { return g_unk00b10a18.f_60; }

// FUNCTION: LEGOBATMAN 0x006e5520
static void FUN_006e5520(i32 *s) {
  (*(i32 *)&g_unk00b10a18.f_30) = s[0];
  g_unk00b10a18.f_34 = s[1];
  g_unk00b10a18.f_38 = s[2];
  g_unk00b10a18.f_3c = s[3];
  (*(i32 *)(i32 *)&g_unk00b10a18.f_40) = s[4];
  g_unk00b10a18.f_44 = s[5];
  g_unk00b10a18.f_48 = s[6];
  g_unk00b10a18.f_4c = s[7];
  (*(i32 *)&g_unk00b10a18.f_50) = s[8];
  g_unk00b10a18.f_54 = s[9];
  g_unk00b10a18.f_58 = s[10];
  g_unk00b10a18.f_5c = s[11];
}

// FUNCTION: LEGOBATMAN 0x006e5590
static void FUN_006e5590(i32 *s) {
  g_unk00b10a18.f_0_2 = s[0];
  g_unk00b10a18.f_4 = s[1];
  g_unk00b10a18.f_8 = s[2];
  g_unk00b10a18.f_c = s[3];
  (*(i32 *)&g_unk00b10a18.f_10) = s[4];
  g_unk00b10a18.f_14 = s[5];
  g_unk00b10a18.f_18 = s[6];
  g_unk00b10a18.f_1c = s[7];
  (*(i32 *)(i32 *)&g_unk00b10a18.f_20) = s[8];
  g_unk00b10a18.f_24 = s[9];
  g_unk00b10a18.f_28 = s[10];
  g_unk00b10a18.f_2c = s[11];
}

// FUNCTION: LEGOBATMAN 0x006e5600
static void FUN_006e5600(i32 *s) {
  g_unk00b10a18.f_90[0] = s[0];
  g_unk00b10a18.f_90[1] = s[1];
  g_unk00b10a18.f_90[2] = s[2];
  g_unk00b10a18.f_90[3] = s[3];
  g_unk00b10a18.f_90[4] = s[4];
  g_unk00b10a18.f_90[5] = s[5];
  g_unk00b10a18.f_90[6] = s[6];
  g_unk00b10a18.f_90[7] = s[7];
  g_unk00b10a18.f_90[8] = s[8];
  g_unk00b10a18.f_90[9] = s[9];
  g_unk00b10a18.f_90[10] = s[10];
  g_unk00b10a18.f_90[11] = s[11];
}

// FUNCTION: LEGOBATMAN 0x006e5670
static void FUN_006e5670(i32 *s) {
  (*(i32 *)&g_unk00b10a18.f_60) = s[0];
  g_unk00b10a18.f_64 = s[1];
  g_unk00b10a18.f_68 = s[2];
  g_unk00b10a18.f_6c = s[3];
  g_unk00b10a18.f_70[0] = s[4];
  g_unk00b10a18.f_70[1] = s[5];
  g_unk00b10a18.f_70[2] = s[6];
  g_unk00b10a18.f_70[3] = s[7];
  g_unk00b10a18.f_70[4] = s[8];
  g_unk00b10a18.f_70[5] = s[9];
  g_unk00b10a18.f_70[6] = s[10];
  g_unk00b10a18.f_70[7] = s[11];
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
// GLOBAL: LEGOBATMAN 0x029965b0
numtx_s g_unk029965b0;
struct NuTexMat16;
// GLOBAL: LEGOBATMAN 0x00b08080
Unk_00b08080_s g_unk00b08080;
// GLOBAL: LEGOBATMAN 0x0299659c
PcGeometryDistanceOrigin_vars PcGeometryDistanceOrigin;
// GLOBAL: LEGOBATMAN 0x029965ac
static u32 g_unk029965ac;

// FUNCTION: LEGOBATMAN 0x006e56e0
NuTexMat16 *Unk_006e56e0(void) { return &g_unk00b109d0; }

// FUNCTION: LEGOBATMAN 0x006e56f0
NuTexMat16 *Unk_006e56f0(void) { return (NuTexMat16 *)&g_unk029965b0; }

// FUNCTION: LEGOBATMAN 0x006e5700
NuTexMat16 *Unk_006e5700(void) { return &(*(NuTexMat16 *)&g_unk00b08080); }

// FUNCTION: LEGOBATMAN 0x006e5710
u32 *Unk_006e5710(void) { return &PcGeometryDistanceOrigin.f_0; }

i32 g_unk009a1a7c = -1;
extern i32 g_unk009a1a7c;
// GLOBAL: LEGOBATMAN 0x00b109c0
Unk_00b109c0_s g_unk00b109c0;
struct nuvec4_s;
typedef nuvec4_s NUVEC4;

// FUNCTION: LEGOBATMAN 0x006e5720
static void PcDisplaySetTint(const NUVEC4 *tint) {
  *(NUVEC4 *)g_unk00b109c0.f_0 = *tint;
  FUN_00692d10(0x37, (NUVEC4 *)tint);
}

// Keeps PcDisplaySetTint alive and static until its callers are in this file.
void Unk_InlineUser_006e5720(NUVEC4 *tint) {
  PcDisplaySetTint(tint);
  PcDisplaySetTint(tint + 1);
}

// FUNCTION: LEGOBATMAN 0x006e5750
u8 *Unk_006e5750(void) { return g_unk00b109c0.f_0; }

Unk006f6410Obj *g_unk029dcbf4;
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

// Keeps SetDepthMode alive and static until its callers (nu3d_includes.cpp,
// nu3d_pc_includes.cpp) are in this file.
void Unk_InlineUser_006e5b20(u32 attribs) { SetDepthMode((attribs >> 14) & 3); }

// FUNCTION: LEGOBATMAN 0x006e5bb0
static void FUN_006e5bb0(i32 mode, u32 arg) {
  if (PCDeviceStateCacheEnabled != 0 && g_unk009d6978.state_key == mode &&
      mode != 10) {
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
  g_unk009d6978.state_key = mode;
}

// Keeps the register-convention helper above alive until its callers are
// matched.
void Unk_UserOf_006e5bb0(i32 mode, u32 arg) { FUN_006e5bb0(mode, arg); }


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
static i32 g_unk009a18c8 = 1;
// GLOBAL: LEGOBATMAN 0x009a18cc
Unk_009a18cc_s g_unk009a18cc = {{0}, 1.0f};

// FUNCTION: LEGOBATMAN 0x006e5de0
static __declspec(noinline) void Unk_006e5de0(const Unk006e5de0State *src) {
  (*(Unk006e5de0State *)&g_unk009a18cc) = *src;
  if (g_unk009a18c8 == 0) {
    FUN_006e5cf0(&(*(Unk006e5de0State *)&g_unk009a18cc).tex, 0);
  }
}

// Keeps Unk_006e5de0 alive and static: its callers are not known.
void Unk_InlineUser_006e5de0(const Unk006e5de0State *src) { Unk_006e5de0(src); }

// FUNCTION: LEGOBATMAN 0x006e5e10
static __declspec(noinline) void Unk_006e5e10(i32 value) {
  if (g_unk009a18c8 != value) {
    g_unk009a18c8 = value;
    FUN_006e5cf0(&(*(Unk006e5de0State *)&g_unk009a18cc).tex, value);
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

// Something in the unit before the hooks' first visible calls made VC8 keep all
// their calls: a call that has a pointer among its arguments and that VC8 could
// leave out itself. Where it was isn't known.
// FUNCTION: LEGOBATMAN 0x006e6050
void Unk_006e6050(void) {
  NuErrorUnk006e40d0("", "");
  NuErrorUnk006e40e0("", "");
  NuErrorUnk006e40f0("", "");
}

union variptr_u;

// FUNCTION: LEGOBATMAN 0x006e6060
extern "C" i32 NuTexRead(char *path, variptr_u *cursor, variptr_u end) {
  char buf[0x400];
  if (*path == 0) {
    return 0;
  }
  if (NuStrFixExt(buf, path, "dds", 0x400) == 0) {
    NuErrorUnk006e40e0("");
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
static int g_nutex_unresolved_tid = -1;
// GLOBAL: LEGOBATMAN 0x009a2190
extern int g_nutex_unresolved_tid; // initialised to -1
// GLOBAL: LEGOBATMAN 0x0099f830
static unsigned char g_nutex_unresolved_bits[8328] = {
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
static char g_unk029dddf0[128];
// GLOBAL: LEGOBATMAN 0x029dde70
static NuTexBmpColour g_unk029dde70[256];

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

// FUNCTION: LEGOBATMAN 0x006e6920
void FUN_006e6920(Unk6e6920Info *info, Unk6e6920Tex *tex, u32 size,
                  IDirect3DTexture9 **out) {
  *out = 0;
  i32 format = 0;
  u32 skip = 0;
  i32 type = info->fmt;
  if ((type == 1 || type == 2 || type == 6) && info->w > 16 && info->h > 16) {
    if (g_PCSettings.texture_quality == 0) {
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
      NuErrorUnk006e40d0("");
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
static i32 g_unk029dcbd8;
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
static WaterMaterial *g_nutex_029dcbe0;
// GLOBAL: LEGOBATMAN 0x029dcbe4
static i32 g_nutex_029dcbe4;
// GLOBAL: LEGOBATMAN 0x029dcbe4
extern i32 g_nutex_029dcbe4;
// GLOBAL: LEGOBATMAN 0x00ad31b8
static i32 g_unk00ad31b8;
// GLOBAL: LEGOBATMAN 0x009a18bc
static f32 g_unk009a18bc = 0.26666668f;
// GLOBAL: LEGOBATMAN 0x009a18c0
static f32 g_unk009a18c0 = 0.7f;
// GLOBAL: LEGOBATMAN 0x029be638
static NUVEC4 g_unk029be638[32];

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
  NuMtxInvR(&matrix, &global_camera.mtx);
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

struct WaterEffect;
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
void Unk_006e6f90(void) { NuErrorUnk006e40e0(""); }

// FUNCTION: LEGOBATMAN 0x006e6fa0
void NuTexUnk006e6fa0(float f) { NuShaderObjectBaseSetWaterSpeed(f); }

// FUNCTION: LEGOBATMAN 0x006e6fb0
void Unk_006e6fb0(void) {}

// FUNCTION: LEGOBATMAN 0x006e6fc0
void FUN_006e6fc0(void) { NuErrorUnk006e40e0(""); }

// FUNCTION: LEGOBATMAN 0x006e6fd0
void Unk_006e6fd0(void) { NuErrorUnk006e40e0(""); }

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
static void FUN_006e7020(nushaderprogram_s *shaders) {
  if (shaders) {
    if (g_curShaders.vertex != shaders->vertex) {
      PCDeviceSetVertexShader((IDirect3DVertexShader9 *)shaders->vertex);
      g_curShaders.vertex = shaders->vertex;
    }
    if (g_curShaders.pixel != shaders->pixel) {
      PCDeviceSetPixelShader((IDirect3DPixelShader9 *)shaders->pixel);
      g_curShaders.pixel = shaders->pixel;
    }
  } else {
    PCDeviceSetVertexShader((IDirect3DVertexShader9 *)0);
    PCDeviceSetPixelShader((IDirect3DPixelShader9 *)0);
    g_curShaders.vertex = 0;
    g_curShaders.pixel = 0;
  }
}

// Keeps FUN_006e7020 alive and static until its callers (0x006f3d80,
// 0x006f8a70, ...) are in this file.
void Unk_InlineUser_006e7020(nushaderprogram_s *a, nushaderprogram_s *b,
                             nushaderprogram_s *c) {
  FUN_006e7020(a);
  FUN_006e7020(b);
  FUN_006e7020(c);
  FUN_006e7020(0);
}

NuTexMat16 g_unk029965f8;
NuTexMat16 g_unk02996118;
// GLOBAL: LEGOBATMAN 0x00ad3b80
Unk_00ad3b80_s g_unk00ad3b80;
u8 g_unk02993f74;
// GLOBAL: LEGOBATMAN 0x00b09808
u32 PCDeviceSamplerInvalidation[16][2];
// GLOBAL: LEGOBATMAN 0x00b09888
static void *g_unk00b09888;

// FUNCTION: LEGOBATMAN 0x006e7090
void Unk_006e7090(void) {
  g_curShaders.vertex = 0;
  g_curShaders.pixel = 0;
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
void Unk_006e7100(nushaderprogram_s *shaders) { FUN_006e7020(shaders); }

// FUNCTION: LEGOBATMAN 0x006e7110
void Unk_006e7110(void) {
  g_curShaders.vertex = 0;
  g_curShaders.pixel = 0;
}

// GLOBAL: LEGOBATMAN 0x009696f0
extern numtx_s numtx_identity;
extern NUMTX numtx_identity;

// FUNCTION: LEGOBATMAN 0x006e7120
void NuTexResetState(void) {
  g_unk00b109d0 = *(NuTexMat16 *)&numtx_identity;
  (*(NuTexMat16 *)&g_unk029965b0) = *(NuTexMat16 *)&numtx_identity;
  (*(NuTexMat16 *)&g_unk00b08080) = *(NuTexMat16 *)&numtx_identity;
  g_unk029965f8 = *(NuTexMat16 *)&numtx_identity;
  g_unk02996118 = *(NuTexMat16 *)&numtx_identity;
  PcGeometryDistanceOrigin.f_0 = g_unk00ad3b80.f_0;
  PcGeometryDistanceOrigin.f_4 = g_unk00ad3b80.f_4;
  PcGeometryDistanceOrigin.f_8 = g_unk00ad3b80.f_8;
  PcGeometryDistanceOrigin.f_c = g_unk00ad3b80.f_c;
  for (i32 i = 0; i != 16; i++) {
    PCDeviceSamplerInvalidation[i][1] = 0;
    PCDeviceSamplerInvalidation[i][0] = (u32)g_unk012449d0;
  }
  memset(PCDeviceSamplerInvalidation, 0xff,
         sizeof(PCDeviceSamplerInvalidation));
  memset(&g_unk00b10a18, 0, sizeof(g_unk00b10a18));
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

// GLOBAL: LEGOBATMAN 0x029de270
static NUMTX g_unk029de270;
// GLOBAL: LEGOBATMAN 0x029de270
extern NUMTX g_unk029de270;
// GLOBAL: LEGOBATMAN 0x029de2b0
static NUMTX g_unk029de2b0;
// GLOBAL: LEGOBATMAN 0x029de2b0
extern NUMTX g_unk029de2b0;
// GLOBAL: LEGOBATMAN 0x029de2f0
static NUMTX g_unk029de2f0;
// GLOBAL: LEGOBATMAN 0x029de2f0
extern NUMTX g_unk029de2f0;
void NuMtxGetFrustumD3D(NUMTX *matrix, f32 *left, f32 *right, f32 *bottom,
                        f32 *top, f32 *z_near_out, f32 *z_far_out);
void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar);
// GLOBAL: LEGOBATMAN 0x009a19e8
RenderPostViewportPrefix_vars RenderPostViewportPrefix = {
    {0, 0, 0, 0, 0, 0, 0,  0,  0, 0, 32, 68, 0, 0, 96,  67, 0, 0, 0,   0,
     0, 0, 0, 0, 0, 0, 32, 68, 0, 0, 96, 67, 0, 0, 128, 63, 0, 0, 128, 63},
    1.0f,
    1.0f};

// FUNCTION: LEGOBATMAN 0x006e7280
void FUN_006e7280(NUMTX *view, NUMTX *projection) {
  NUVEC scale;
  NUVEC translation;
  scale.z = 1.0f;
  translation.z = translation.y = translation.x = 0.0f;
  scale.x = RenderPostViewportPrefix.f_30;
  scale.y = RenderPostViewportPrefix.f_34;
  NuMtxSetScale(&g_unk029de2f0, &scale);
  translation.x = RenderPostViewportPrefix.f_38;
  translation.y = RenderPostViewportPrefix.f_3c;
  NuMtxSetTranslation(&g_unk029de2b0, &translation);
  NuMtxMulH(&g_unk029de270, projection, &g_unk029de2f0);
  NuMtxMulH(&g_unk029de270, &g_unk029de270, &g_unk029de2b0);
  *(NUMTX *)&g_unk00b109d0 = *view;
  *(NUMTX *)(NuTexMat16 *)&g_unk029965b0 = g_unk029de270;
  NUMTX view_inverse;
  NuMtxInvH(&view_inverse, (NUMTX *)&g_unk00b109d0);
  NUVEC4 *origin = (NUVEC4 *)&PcGeometryDistanceOrigin.f_0;
  origin->x = view_inverse.m30 / view_inverse.m33;
  origin->y = view_inverse.m31 / view_inverse.m33;
  origin->z = view_inverse.m32 / view_inverse.m33;
  origin->w = g_unk009a18cc.f_18;
  FUN_00692d10(0x59, &PcGeometryDistanceOrigin.f_0);
  NuMtxMulH((NUMTX *)&(*(NuTexMat16 *)&g_unk00b08080), (NUMTX *)&g_unk00b109d0,
            (NUMTX *)(NuTexMat16 *)&g_unk029965b0);
  NuMtxInvH((NUMTX *)&g_unk029965f8, (NUMTX *)&(*(NuTexMat16 *)&g_unk00b08080));
  FUN_00692d10(0x12, &g_unk00b109d0);
  FUN_00692d10(0x13, &(*(NuTexMat16 *)&g_unk00b08080));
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

#define NUMTL_ZMODE_OFF 3       /* no z buffer */
#define NUMTL_ZMODE_ALWAYS 2    /* z write without a z test */
#define NUMTL_ZMODE_READ_ONLY 1 /* z test, no z write */
#define NUMTL_ZMODE_NORMAL 0    /* z test (less or equal) and z write */
static i32 NuDisplayHandlerZMode;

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
i32 NuQFntScanX;
extern i32 NuQFntScanX;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// FUNCTION: LEGOBATMAN 0x006e7580
void Unk_006e7580(i32 mode, u32 arg) { FUN_006e5bb0(mode, arg); }

// FUNCTION: LEGOBATMAN 0x006e75a0
void Unk_006e75a0(void) { NuErrorUnk006e40d0(""); }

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
// GLOBAL: LEGOBATMAN 0x00b1bf68
VARIPTR g_stream_b1bf68;
// GLOBAL: LEGOBATMAN 0x00b1bf6c
static f32 g_unk00b1bf6c;
// GLOBAL: LEGOBATMAN 0x02993f78
static u32 g_stream_used_2993f78;
// GLOBAL: LEGOBATMAN 0x02995e00
__declspec(align(16)) NUMTX clip_test_mtx;
// GLOBAL: LEGOBATMAN 0x02995e4c
f32 g_unk02995e4c;
// GLOBAL: LEGOBATMAN 0x029960d0
static NUMTX RndrStateTransform;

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

i32 NuTexGetWidth(i32 tex_id);
i32 NuTexGetHeight(i32 tex_id);
struct numtl_s;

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

i32 g_unk009a18e8 = 512;
i32 g_unk009a18ec = 512;

// FUNCTION: LEGOBATMAN 0x006e83b0
void FUN_006e83b0(u32 width, u32 height) {
  u32 w = width < 0x200 ? width : 0x200;
  (*(u32 *)&g_unk009a18e8) = w;
  u32 h = height < 0x200 ? height : 0x200;
  (*(u32 *)&g_unk009a18ec) = h;
  if (d3dCore.caps_10.TextureCaps & 2 || d3dCore.caps_10.TextureCaps & 0x100) {
    w = 1;
    h = w;
    while (w <= (width < 0x200 ? width : 0x200)) {
      w += w;
    }
    w >>= 1;
    (*(u32 *)&g_unk009a18e8) = w;
    while (h <= (height < 0x200 ? height : 0x200)) {
      h += h;
    }
    h >>= 1;
    (*(u32 *)&g_unk009a18ec) = h;
  }
  PCGraphicsResizeEffectTexture(g_unk029f3e5c, w, h, -1);
  PCGraphicsResizeEffectTexture(g_unk029dcc08, (u32)g_unk009a18e8,
                                ((u32)g_unk009a18ec), -1);
  PCGraphicsResizeEffectTexture(g_unk029dcc0c, width, height, -1);
}

// FUNCTION: LEGOBATMAN 0x006e84a0
void FUN_006e84a0() { d3dCore.FUN_0052b200(); }

// FUNCTION: LEGOBATMAN 0x006e84b0
void FUN_006e84b0() { d3dCore.DrawGrid(); }

// FUNCTION: LEGOBATMAN 0x006e84c0
void FUN_006e84c0(char flag) { d3dCore.FUN_0052b2f0(flag); }

// FUNCTION: LEGOBATMAN 0x006e84d0
void FUN_006e84d0(char flag) { d3dCore.FUN_0052b3f0(flag); }

// FUNCTION: LEGOBATMAN 0x006e84e0
void FUN_006e84e0(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth,
                  char flag) {
  d3dCore.FUN_0052b470(mtx, fov, width, depth, farDepth, flag);
}

// FUNCTION: LEGOBATMAN 0x006e8520
void Unk_006e8520(void) { NuErrorUnk006e40d0(""); }

// FUNCTION: LEGOBATMAN 0x006e8530
void Unk_006e8530(void) { NuErrorUnk006e40d0(""); }

struct Unk006e8540Obj {
  char pad0[0x54];
  u8 flags[1]; // 0x54
  u8 Unk_006e8540(i32 i);
};

// FUNCTION: LEGOBATMAN 0x006e8540
u8 Unk006e8540Obj::Unk_006e8540(i32 i) { return flags[i]; }

// Probably NuMainFilterGen's destructor.
struct Unk_006e8550 : NuPostFilter {
  virtual ~Unk_006e8550();
};

// FUNCTION: LEGOBATMAN 0x006e8550
Unk_006e8550::~Unk_006e8550() {}

// FUNCTION: LEGOBATMAN 0x006e8560
void NuMainFilter::destroyResources() { NuMainFilterGen::destroyResources(); }

// FUNCTION: LEGOBATMAN 0x006e8570
void NuMainFilter::resize(i32 width, i32 height) {}

extern void FUN_006ffb50();

// FUNCTION: LEGOBATMAN 0x006e8480
void FUN_006e8480() {
  FUN_006ffb50();
  NuEffectTexDestroy(g_unk029dcc08);
  NuEffectTexDestroy(g_unk029dcc0c);
}

// FUNCTION: LEGOBATMAN 0x006e8580
void PC_EFFECT_SURFACE::Reset() {
  if (texture != 0 && texture->surface != 0) {
    surface = 0;
  }
  if (surface != 0) {
    surface->Release();
    surface = 0;
  }
  if (texture != 0 && owns_texture) {
    NuEffectTexDestroy(texture);
  }
  texture = 0;
  owns_texture = 0;
  level = 0;
  face = 0;
  height = width = 0;
}

// FUNCTION: LEGOBATMAN 0x006e85e0
void PC_EFFECT_SURFACE::AttachTex2D(nueffecttex_s *tex, u32 lvl, char owns) {
  if (texture == tex && level == lvl)
    return;
  Reset();
  texture = tex;
  owns_texture = owns;
  surface = 0;
  level = lvl;
  face = 0;
  width = 0;
  height = 0;
  if (tex != 0) {
    if (tex->surface != 0) {
      surface = tex->surface;
      width = tex->width;
      height = tex->height;
    } else {
      D3DSURFACE_DESC description;
      tex->d3dtex->GetSurfaceLevel((u16)lvl, &surface);
      texture->d3dtex->GetLevelDesc(level, &description);
      width = (u16)description.Width;
      height = (u16)description.Height;
    }
    if (texture != 0)
      texture->f30 = nuapi.frame_count;
  }
}

// FUNCTION: LEGOBATMAN 0x006e86a0
void PC_EFFECT_SURFACE::CopyFrom(PC_EFFECT_SURFACE *source) {
  bool resize = width != source->width || height != source->height;
  PCDeviceStretchRect(source->surface, 0, surface, 0,
                      resize ? D3DTEXF_LINEAR : D3DTEXF_NONE);
}

// GLOBAL: LEGOBATMAN 0x00b105a8
PC_EFFECT_SURFACE *PcSurfaceRegistry[256];

// FUNCTION: LEGOBATMAN 0x006e86e0
void PC_EFFECT_SURFACE::ReleaseResources() {
  for (u32 index = 0;
       index != sizeof(PcSurfaceRegistry) / sizeof(PcSurfaceRegistry[0]);
       ++index) {
    PC_EFFECT_SURFACE *item = PcSurfaceRegistry[index];
    if (item != 0 && item->surface != 0) {
      if (item->texture->surface == 0) {
        item->surface->Release();
      }
      PcSurfaceRegistry[index]->surface = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006e8720
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PC_EFFECT_SURFACE::RestoreResources() {
  for (u32 index = 0;
       index != sizeof(PcSurfaceRegistry) / sizeof(PcSurfaceRegistry[0]);
       ++index) {
    if (PcSurfaceRegistry[index] != 0) {
      if (PcSurfaceRegistry[index]->texture != 0) {
        if (PcSurfaceRegistry[index]->texture->surface != 0) {
          PcSurfaceRegistry[index]->surface =
              PcSurfaceRegistry[index]->texture->surface;
          PcSurfaceRegistry[index]->width =
              PcSurfaceRegistry[index]->texture->width;
          PcSurfaceRegistry[index]->height =
              PcSurfaceRegistry[index]->texture->height;
        } else {
          D3DSURFACE_DESC description;
          PcSurfaceRegistry[index]->texture->d3dtex->GetSurfaceLevel(
              PcSurfaceRegistry[index]->level,
              &PcSurfaceRegistry[index]->surface);
          PcSurfaceRegistry[index]->texture->d3dtex->GetLevelDesc(
              PcSurfaceRegistry[index]->level, &description);
          PcSurfaceRegistry[index]->width = (u16)description.Width;
          PcSurfaceRegistry[index]->height = (u16)description.Height;
        }
      } else {
        PcSurfaceRegistry[index]->surface = 0;
      }
    }
  }
}

struct nushaderprogram_s;
// GLOBAL: LEGOBATMAN 0x029dcc14
static nushaderprogram_s *g_unk029dcc14;
// GLOBAL: LEGOBATMAN 0x029dcc14
extern nushaderprogram_s *g_unk029dcc14;
// GLOBAL: LEGOBATMAN 0x029dcc18
static nushaderprogram_s *g_unk029dcc18;
// GLOBAL: LEGOBATMAN 0x029dcc18
extern nushaderprogram_s *g_unk029dcc18;
// GLOBAL: LEGOBATMAN 0x029f3e88
extern nushaderprogram_s *g_unk029f3e88;

// FUNCTION: LEGOBATMAN 0x006e87e0
void Unk_006e87e0(bool flag) {
  if (flag)
    g_unk029f3e88 = g_unk029dcc18;
  else
    g_unk029f3e88 = g_unk029dcc14;
}

// GLOBAL: LEGOBATMAN 0x00897c00
i32 g_unk00897c00 = 2;
// GLOBAL: LEGOBATMAN 0x008510f4
extern const f32 g_unk008510f4 = 1.5f;

static __forceinline void Unk6e8810ReleaseTex(nueffecttex_s *t) {
  f32 m = t->mip_count != 1 ? g_unk008510f4 : 1.0f;
  i32 sz = -(t->width * t->height) * 4;
  g_unk029dcbb8 += (u32)(sz * m);
  if (t->texture_id == -1 && t->d3dtex != 0) {
    t->d3dtex->Release();
    t->d3dtex = 0;
  }
  if (t->surface != 0) {
    t->surface->Release();
    t->surface = 0;
  }
  FUN_006e4eb0(t, t->width, t->height, t->requested_levels, t->usage, t->pool,
               t->format);
}

// FUNCTION: LEGOBATMAN 0x006e8800
void NuDeferredFilter::destroyTextureResources() {
  NuDeferredFilterGen::destroyTextureResources();
}

// FUNCTION: LEGOBATMAN 0x006e8810
void NuDeferredFilter::resize(i32 width, i32 height) {
  i32 i;
  if (d3dCore.f750 != 0) {
    for (i = 0; i < g_unk00897c00; i++) {
      if (shadow_color[i] != 0)
        Unk6e8810ReleaseTex(shadow_color[i]);
    }
    if (shadow_depth[0] != 0)
      Unk6e8810ReleaseTex(shadow_depth[0]);
  } else {
    for (i = 0; i < g_unk00897c00; i++) {
      if (shadow_depth[i] != 0)
        Unk6e8810ReleaseTex(shadow_depth[i]);
    }
    if (shadow_color[0] != 0)
      Unk6e8810ReleaseTex(shadow_color[0]);
  }
  if (tex0c != 0 && (void *)tex0c != (void *)g_unk029dcc08)
    Unk6e8810ReleaseTex(tex0c);
  if (tex10 != 0 && (void *)tex10 != (void *)g_unk029dcc08)
    Unk6e8810ReleaseTex(tex10);
}

// FUNCTION: LEGOBATMAN 0x006e8c80
void NuSpeedBlurFilter::initTextureResources(i32 width, i32 height) {}

// FUNCTION: LEGOBATMAN 0x006e8c90
void NuSpeedBlurFilter::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x006e8ca0
void NuSpeedBlurFilter::resize(i32 width, i32 height) {}

// Probably NuProcessColourFilterGen's destructor.
struct Unk_006e8cb0 : NuPostFilter {
  virtual ~Unk_006e8cb0();
};

// FUNCTION: LEGOBATMAN 0x006e8cb0
Unk_006e8cb0::~Unk_006e8cb0() {}

// FUNCTION: LEGOBATMAN 0x006e8cc0
void NuProcessColourFilter::initTextureResources(i32 width, i32 height) {}

// FUNCTION: LEGOBATMAN 0x006e8cd0
void NuProcessColourFilter::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x006e8ce0
void NuProcessColourFilter::resize(i32 width, i32 height) {}

// Probably NuSSAOFilterGen's destructor.
struct Unk_006e8cf0 : NuPostFilter {
  virtual ~Unk_006e8cf0();
};

// FUNCTION: LEGOBATMAN 0x006e8cf0
Unk_006e8cf0::~Unk_006e8cf0() {}

#pragma pack(push, 1)

struct Unk006e8d00Tga {
  u8 id_length;     // 0x0
  u8 colormap_type; // 0x1
  u8 image_type;    // 0x2: 2 = uncompressed true colour
  u16 cmap_first;   // 0x3
  u16 cmap_length;  // 0x5
  u8 cmap_bits;     // 0x7
  u16 x_origin;     // 0x8
  u16 y_origin;     // 0xa
  u16 width;        // 0xc
  u16 height;       // 0xe
  u8 bits;          // 0x10
  u8 descriptor;    // 0x11
  u8 pixels[0x4000];
};

#pragma pack(pop)
// GLOBAL: LEGOBATMAN 0x029dcc1c
IDirect3DTexture9 *g_unk029dcc1c;

// FUNCTION: LEGOBATMAN 0x006e8d00
// Makes a 64x64 BGRA image of random unit vectors (x, y in b, g, noise in r).
void NuSSAOFilter::initTextureResources(i32 width, i32 height) {
  Unk006e8d00Tga tga;
  i32 i;

  tga.id_length = 0;
  tga.colormap_type = 0;
  tga.image_type = 2;
  tga.cmap_first = 0;
  tga.cmap_length = 0;
  tga.cmap_bits = 0;
  tga.x_origin = 0;
  tga.y_origin = 0;
  tga.width = 0x40;
  tga.height = 0x40;
  tga.bits = 0x20;
  tga.descriptor = 0;
  u8 *p = (u8 *)&tga;
  for (i = 0x12; i < 0x4012; i += 4) {
    f32 r = (f32)rand();
    f32 angle = r * (f64)6.2831855f / 32767.0 / sample_count;
    p[i] = (u8)(cosf(angle) * 127.0 + 128.0);
    p[i + 1] = (u8)(sinf(angle) * 127.0 + 128.0);
    i32 rv = rand();
    p[i + 3] = 0;
    f32 q = (f32)rv / 32767.0;
    p[i + 2] = (u8)(q * 255.0);
  }
  d3dxCreateTextureFromFileInMemory(&tga, 0x4012, &g_unk029dcc1c);
}

// FUNCTION: LEGOBATMAN 0x006e8ea0
void NuSSAOFilter::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x006e8eb0
void NuSSAOFilter::resize(i32 width, i32 height) {}

// FUNCTION: LEGOBATMAN 0x006e8ec0
void NuEdgeAAFilter::initTextureResources(i32 width, i32 height) {
  NuEdgeAAFilterGen::initTextureResources(width, height);
  attachment.AttachTex2D(g_unk029dcc08, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x006e8ef0
void NuEdgeAAFilter::destroyTextureResources() {
  NuEdgeAAFilterGen::destroyTextureResources();
  attachment.Reset();
}

// FUNCTION: LEGOBATMAN 0x006e8f10
void NuEdgeAAFilter::resize(i32 width, i32 height) {}

// GLOBAL: LEGOBATMAN 0x029f1b38
nueffecttex_s *g_nuInstSurfGeomUnk029f1b38;
// GLOBAL: LEGOBATMAN 0x029f1b3c
nueffecttex_s *g_nuInstSurfGeomUnk029f1b3c;

// FUNCTION: LEGOBATMAN 0x006e8f20
i32 NuInstSurfGeom::DestroyPS() {
  NuEffectTexDestroy(g_nuInstSurfGeomUnk029f1b38);
  NuEffectTexDestroy(g_nuInstSurfGeomUnk029f1b3c);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x029dcc11
static char g_nuScreenDumpPending;
// GLOBAL: LEGOBATMAN 0x029dcc11
extern char g_nuScreenDumpPending;
// GLOBAL: LEGOBATMAN 0x029d1048
static char *g_nuScreenDumpName;
// GLOBAL: LEGOBATMAN 0x029d104c
static i32 g_nuScreenDumpIndex;
// GLOBAL: LEGOBATMAN 0x029d1050
static i32 g_nuScreenDumpUnk029d1050;
// GLOBAL: LEGOBATMAN 0x029d1054
static i32 g_nuScreenDumpUnk029d1054;
void NudxFw_GrabThumbnailScreenshotAsBMP(i32 a, i32 b);
void NudxFw_ReleaseThumbnailScreenshotData();

struct MovieGrabChunk {
  i32 f0;
  i32 f4;
  i32 f8;
  i32 fc;
};

extern i32 g_unk029f1ab4[];
extern MovieGrabChunk g_unk029f1ac4[];

// The worker thread count, handles and work chunks are one object: writes to
// the chunks reload the count.
struct MovieGrabThreads {
  i32 count;
  HANDLE handles[4];
  MovieGrabChunk chunks[4];
};

i32 FUN_006e8f40(i32 n, HANDLE *handles);
extern "C"
    __declspec(dllimport) unsigned long __stdcall WaitForMultipleObjectsEx(
        unsigned long, void *const *, int, unsigned long, int);
extern "C"
    __declspec(dllimport) int __stdcall GetExitCodeThread(void *,
                                                          unsigned long *);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

// Waits for the worker threads and closes their handles; 0 on failure.
// FUNCTION: LEGOBATMAN 0x006e8f40
i32 FUN_006e8f40(i32 n, HANDLE *handles) {
  if (n > 1) {
    if (WaitForMultipleObjectsEx(n, handles, 1, 0xffffffff, 1)) {
      NuErrorUnk006e40d0("");
      return 0;
    }
    for (i32 i = 0; i < n; i++) {
      i32 code;
      if (GetExitCodeThread(handles[i], (unsigned long *)&code) == 0x103 ||
          !CloseHandle(handles[i])) {
        NuErrorUnk006e40d0("");
        return 0;
      }
    }
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x029f1ab0
g_movieGrabThreads_vars g_movieGrabThreads;

// FUNCTION: LEGOBATMAN 0x006e8fc0
i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz,
                          i32(__stdcall *fn)(void *)) {
  i32 n = (*(MovieGrabThreads *)&g_movieGrabThreads).count;
  i32 chunk = (end - start) / n;
  if (chunk < minsz) {
    chunk = minsz;
  }
  if (chunk > end - start) {
    chunk = end - start;
  }
  i32 count = 0;
  i32 pos = 0;
  for (i32 i = 0; i < (*(MovieGrabThreads *)&g_movieGrabThreads).count; i++) {

    (*(MovieGrabThreads *)&g_movieGrabThreads).chunks[i].fc = -1;
    (*(MovieGrabThreads *)&g_movieGrabThreads).chunks[i].f4 = pos;
    pos = pos += chunk;

    if (pos > end) {
      (*(MovieGrabThreads *)&g_movieGrabThreads).chunks[i].f0 = -1;
      (*(MovieGrabThreads *)&g_movieGrabThreads).chunks[i].f4 = 0;
      (*(MovieGrabThreads *)&g_movieGrabThreads).chunks[i].f8 = 0;
      break;
    }
    (*(MovieGrabThreads *)&g_movieGrabThreads).chunks[i].f0 = i;
    (*(MovieGrabThreads *)&g_movieGrabThreads).chunks[i].f8 = pos;
    count++;
  }
  (*(MovieGrabThreads *)&g_movieGrabThreads).chunks[count - 1].f8 = end;
  for (i32 i = 1; i < count; i++) {
    (*(MovieGrabThreads *)&g_movieGrabThreads).handles[i] = CreateThread(
        NULL, 0, (LPTHREAD_START_ROUTINE)fn,
        &(*(MovieGrabThreads *)&g_movieGrabThreads).chunks[i], 0, NULL);
  }
  fn(&(*(MovieGrabThreads *)&g_movieGrabThreads).chunks[0]);
  return FUN_006e8f40(count - 1,
                      &(*(MovieGrabThreads *)&g_movieGrabThreads).handles[1]) !=
         0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e90a0
i32 PcGeometryBackendAvailable(void) {
  return PCDeviceHardwareVertexProcessingPC >= 4;
}

struct MovieVtx {
  f32 x, y, z, rhw;
  u32 color;
  f32 u, v;
};

struct MovieVB;
struct MovieVB;

struct MovieVBVtbl {
  void *pad0[2];
  u32(__stdcall *Release)(MovieVB *);
  void *pad1[8];
  i32(__stdcall *Lock)(MovieVB *, u32, u32, void **, u32);
  i32(__stdcall *Unlock)(MovieVB *);
};

struct MovieVB {
  MovieVBVtbl *vtbl;
};

struct GeomStripEntry { // size 0x78
  u8 pad0[0x18];
  i32 segments; // 0x18
  u8 pad1c[0x78 - 0x1c];
};

struct GeomStripDesc {
  i32 f0;
  i32 count; // 0x04
  i32 f8;
  GeomStripEntry *entries; // 0x0c
};

struct GeomStrip {
  GeomStripDesc *desc; // 0x00
  u8 pad4[0x18 - 4];
  void *instances; // 0x18
  void *vertices;  // 0x1c
  void *indices;   // 0x20
};

struct GeomStripVtx { // size 0x10
  f32 u, v;
  f32 pad8[2];
};

// Creates the instance, strip vertex and strip index buffers.
// FUNCTION: LEGOBATMAN 0x006e90b0
i32 FUN_006e90b0(GeomStrip *g, i32 count) {
  g->instances = 0;
  PCDeviceCreateVertexBuffer(count * 0x50, 0x208, 0, 0, &g->instances);
  i32 segments = g->desc ? g->desc->entries[g->desc->count - 1].segments : 5;
  i32 nverts = segments * 2 + 2;
  PCDeviceCreateVertexBuffer(nverts * 0x10, 0, 0, 0, &g->vertices);
  GeomStripVtx *verts = 0;
  FUN_005314f0(0, 0, (i32)&verts, 0, (Unk_VtObj2 *)g->vertices);
  for (i32 i = 0; i < nverts; i++) {
    verts[i].u = (f32)(i - 1) / (f32)(nverts - 3);
    if (verts[i].u < 0.0f) {
      verts[i].u = 0.0f;
    }
    if (verts[i].u > 1.0f) {
      verts[i].u = 1.0f;
    }
    verts[i].v = (i & 1) == 0 ? 0.5f : -0.5f;
  }
  FUN_00531520((Unk_VtObj *)g->vertices);
  PCDeviceCreateIndexBuffer(nverts * 2, 0, 0x65, 0, &g->indices, 0);
  u16 *idx;
  MovieVB *ib = (MovieVB *)g->indices;
  ib->vtbl->Lock(ib, 0, 0, (void **)&idx, 0);
  for (i32 j = 0; j < nverts; j++) {
    idx[j] = (u16)j;
  }
  ((MovieVB *)g->indices)->vtbl->Unlock((MovieVB *)g->indices);
  return 1;
}

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
struct VuVec { // size 0x10

  union { // size 0xc

    struct { // size 0xc
      f32 x; // 0x0
      f32 y; // 0x4
      f32 z; // 0x8
    };

    NUVEC xyz;
  }; // 0x0

  f32 w; // 0xc
#ifdef __cplusplus
  f32 Length();
  void SetOrigin();
  void SetUnitX();
  void SetUnitY();
  void SetUnitZ();
  f32 &Component(i32 index);
  VuVec DividedBy(f32 value) const;
  f32 Dot(const VuVec &other) const;
#endif
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef __declspec(align(16)) VuVec PC_GEOMETRY_BASIS_VECTOR;

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_CORNER { // size 0x10
  NUVEC position;                   // 0x0
  f32 w;                            // 0xc
} PC_GEOMETRY_CORNER;

// TCS layout, from saga-pc nu2api/nuinstsurfgeom_gen.h
struct PC_GEOMETRY_SORT_ITEM { // size 0xc
  u32 output_index;            // 0x0
  f32 distance_squared;        // 0x4
  u32 unknown_08;              // 0x8
};

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
typedef struct PC_GEOMETRY_OUTPUT { // size 0x50
  PC_GEOMETRY_CORNER corners[4];    // 0x00
  NUVEC basis_axis;                 // 0x40
  f32 distance_squared;             // 0x4c
} PC_GEOMETRY_OUTPUT;

static f32 Nu3dPcIncludesVuVecLengthSq(const VuVec &v) {
  return v.x * v.x + v.y * v.y + v.z * v.z;
}

static void fun_005f7500(NUVEC &difference, const NUVEC &a, const NUVEC &b) {
  difference.x = a.x - b.x;
  difference.y = a.y - b.y;
  difference.z = a.z - b.z;
}

// FUNCTION: LEGOBATMAN 0x006e9250
i32 FUN_006e9250(char *p, i32 arg) {
  FUN_005314f0(0, 0, arg, 0x2000, *(Unk_VtObj2 **)(p + 0x18));
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e9280
i32 FUN_006e9280(char *p) {
  FUN_00531520(*(Unk_VtObj **)(p + 0x18));
  return 1;
}

struct RelObj {
  virtual void __stdcall v0();
  virtual void __stdcall v1();
  virtual void __stdcall Release();
};

struct RelHolder {
  char pad0[0x18];
  RelObj *a;
  RelObj *b;
  RelObj *c;
};

// FUNCTION: LEGOBATMAN 0x006e92a0
i32 FUN_006e92a0(RelHolder *h) {
  if (h->c)
    h->c->Release();
  if (h->b)
    h->b->Release();
  if (h->a)
    h->a->Release();
  return 1;
}

struct Unk006f3fe0Out;
struct Unk006f3fe0Out;
extern Unk006f3fe0Out *g_unk029f3ecc;

struct Unk006e92e0Geom {
  char pad0[0x10];
  u32 *tris;
};

// GLOBAL: LEGOBATMAN 0x029f1b04
static Unk006e92e0Geom *g_unk029f1b04;
// GLOBAL: LEGOBATMAN 0x029f1b04
extern Unk006e92e0Geom *g_unk029f1b04;
struct nuvec_s;

// Accumulates per-vertex normal and tangent over a range of triangles
// (vertices are 0x40 bytes: normal at +0x10, tangent at +0x20, v at +0x34).
// FUNCTION: LEGOBATMAN 0x006e92e0
i32 __stdcall FUN_006e92e0(Unk006e94b0Arg *a) {
  f32 e1[3], e2[3], n1[3], n2[3], c[3], t[3];
  for (u32 i = a->start; i < a->end; i++) {
    struct Tri {
      u32 a, b, c;
    };
    Tri tri = ((Tri *)g_unk029f1b04->tris)[i];
    char *v0 = ((char *)g_unk029f3ecc) + tri.a * 0x40;
    char *v1 = ((char *)g_unk029f3ecc) + tri.b * 0x40;
    char *v2 = ((char *)g_unk029f3ecc) + tri.c * 0x40;
    NuVecSub((nuvec_s *)e1, (nuvec_s *)v1, (nuvec_s *)v0);
    f32 dv1 = *(f32 *)(v1 + 0x34) - *(f32 *)(v0 + 0x34);
    NuVecSub((nuvec_s *)e2, (nuvec_s *)v2, (nuvec_s *)v1);
    f32 dv2 = *(f32 *)(v2 + 0x34) - *(f32 *)(v1 + 0x34);
    NuVecNorm((nuvec_s *)n1, (nuvec_s *)e1);
    NuVecNorm((nuvec_s *)n2, (nuvec_s *)e2);
    NuVecCross((nuvec_s *)c, (nuvec_s *)n2, (nuvec_s *)n1);
    NuVecNorm((nuvec_s *)c, (nuvec_s *)c);
    t[0] = e1[0] * dv2 - e2[0] * dv1;
    t[1] = e1[1] * dv2 - e2[1] * dv1;
    t[2] = e1[2] * dv2 - e2[2] * dv1;
    NuVecNorm((nuvec_s *)t, (nuvec_s *)t);
    NuVecAdd((nuvec_s *)(v0 + 0x10), (nuvec_s *)(v0 + 0x10), (nuvec_s *)c);
    NuVecAdd((nuvec_s *)(v1 + 0x10), (nuvec_s *)(v1 + 0x10), (nuvec_s *)c);
    NuVecAdd((nuvec_s *)(v2 + 0x10), (nuvec_s *)(v2 + 0x10), (nuvec_s *)c);
    NuVecAdd((nuvec_s *)(v0 + 0x20), (nuvec_s *)(v0 + 0x20), (nuvec_s *)t);
    NuVecAdd((nuvec_s *)(v1 + 0x20), (nuvec_s *)(v1 + 0x20), (nuvec_s *)t);
    NuVecAdd((nuvec_s *)(v2 + 0x20), (nuvec_s *)(v2 + 0x20), (nuvec_s *)t);
  }
  a->done = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e94b0
i32 __stdcall FUN_006e94b0(Unk006e94b0Arg *a) {
  f32 t1[3];
  for (u32 i = a->start; i < a->end; i++) {
    char *p = ((char *)g_unk029f3ecc) + i * 0x40;
    NuVecNorm((nuvec_s *)(p + 0x10), (nuvec_s *)(p + 0x10));
    NuVecNorm((nuvec_s *)(p + 0x20), (nuvec_s *)(p + 0x20));
    NuVecCross((nuvec_s *)t1, (nuvec_s *)(p + 0x10), (nuvec_s *)(p + 0x20));
    NuVecCross((nuvec_s *)(p + 0x20), (nuvec_s *)t1, (nuvec_s *)(p + 0x10));
  }
  a->done = 1;
  return 1;
}

// TCS layout, from saga-pc nu2api/nu3d_pc_includes.cpp
struct PC_GEOMETRY_INPUT {       // size 0x70
  PC_GEOMETRY_CORNER corners[4]; // 0x00
  NUVEC basis_weights;           // 0x40
  u32 pad4c;
  f32 output_w[4];     // 0x50
  i32 skin_indices[3]; // 0x60
  u8 skin_weights[4];  // 0x6c
};

struct PC_GEOMETRY_GROUP { // size 0xc
  u32 element_count;       // 0x0
  u32 first_element;       // 0x4
  u32 transform_index;     // 0x8
};

struct PC_DYNAMIC_GEOMETRY {
  u32 pad0[2];
  u32 matrix_count; // 0x08
  u32 padc[2];
  NUMTX *matrices; // 0x14
};

struct Unk006e9c90Arg {
  char pad0[8];
  i32 f8;
  PC_GEOMETRY_INPUT *elements; // 0x0c
  PC_GEOMETRY_GROUP *groups;   // 0x10
};

struct Unk006e9c90Item {
  i32 v;
  i32 pad[3];
};

// GLOBAL: LEGOBATMAN 0x029f1b14
static PC_DYNAMIC_GEOMETRY *g_unk029f1b14;
extern PC_DYNAMIC_GEOMETRY *g_unk029f1b14;
// GLOBAL: LEGOBATMAN 0x029f1b18
static Unk006e9c90Arg *g_unk029f1b18;
extern Unk006e9c90Arg *g_unk029f1b18;
// GLOBAL: LEGOBATMAN 0x029f1b1c
static void *g_unk029f1b1c;
extern void *g_unk029f1b1c;
extern PC_GEOMETRY_OUTPUT *g_nuInstSurfGeomUnk029f3ed8;

static void fun_005f74e0(NUVEC &result, const NUVEC &a, const NUVEC &b) {
  result.x = a.x + b.x;
  result.y = a.y + b.y;
  result.z = a.z + b.z;
}

static void PcVecScale(NUVEC &result, const NUVEC &v, f64 scale) {
  f32 s = (f32)scale;
  result.x = v.x * s;
  result.y = v.y * s;
  result.z = v.z * s;
}

// Thread job: places the surface quads of groups start..end on their triangle
// (weighted sum of its three vertex matrices), skinning the corners first.
// FUNCTION: LEGOBATMAN 0x006e9550
i32 __stdcall FUN_006e9550(void *arg) {
  Unk006e94b0Arg *a = (Unk006e94b0Arg *)arg;
  u32 done = 0;
  for (u32 i = a->start; i < a->end; ++i) {
    PC_GEOMETRY_GROUP *group = &g_unk029f1b18->groups[i];
    NUMTX *matrices = (NUMTX *)((char *)g_unk029f3ecc);
    u32 *tri = &g_unk029f1b04->tris[group->transform_index * 3];
    NUMTX *m[3] = {&matrices[tri[0]], &matrices[tri[1]], &matrices[tri[2]]};
    for (u32 element = 0; element < group->element_count; ++element) {
      PC_GEOMETRY_INPUT *input =
          &g_unk029f1b18->elements[group->first_element + element];
      PC_GEOMETRY_OUTPUT *output =
          &g_nuInstSurfGeomUnk029f3ed8[((i32)g_unk029f1b1c) +
                                       group->first_element + element];
      PC_GEOMETRY_BASIS_VECTOR p00;
      PC_GEOMETRY_BASIS_VECTOR p01;
      PC_GEOMETRY_BASIS_VECTOR p02;
      PC_GEOMETRY_BASIS_VECTOR partial0;
      PC_GEOMETRY_BASIS_VECTOR row0;
      f32 weight_y = input->basis_weights.y;
      // Exact, but this spelling is a guess: both stores are overwritten before
      // they are read and leave no code. They give p00.y a lower symbol number
      // than p01.y and shift the later ones, which orders the operands below.
      p00.y = 0.0f;
      partial0 = p00;
      PcVecScale(p02.xyz, *(NUVEC *)&m[2]->m00, input->basis_weights.z);
      PcVecScale(p01.xyz, *(NUVEC *)&m[1]->m00, weight_y);
      PcVecScale(p00.xyz, *(NUVEC *)&m[0]->m00, input->basis_weights.x);
      fun_005f74e0(partial0.xyz, p00.xyz, p01.xyz);
      fun_005f74e0(row0.xyz, partial0.xyz, p02.xyz);
      PC_GEOMETRY_BASIS_VECTOR p10;
      PC_GEOMETRY_BASIS_VECTOR p11;
      PC_GEOMETRY_BASIS_VECTOR p12;
      PC_GEOMETRY_BASIS_VECTOR partial1;
      PC_GEOMETRY_BASIS_VECTOR row1;
      PcVecScale(p12.xyz, *(NUVEC *)&m[2]->m10, input->basis_weights.z);
      PcVecScale(p11.xyz, *(NUVEC *)&m[1]->m10, input->basis_weights.y);
      PcVecScale(p10.xyz, *(NUVEC *)&m[0]->m10, input->basis_weights.x);
      fun_005f74e0(partial1.xyz, p10.xyz, p11.xyz);
      fun_005f74e0(row1.xyz, partial1.xyz, p12.xyz);
      PC_GEOMETRY_BASIS_VECTOR p20;
      PC_GEOMETRY_BASIS_VECTOR p21;
      PC_GEOMETRY_BASIS_VECTOR p22;
      PC_GEOMETRY_BASIS_VECTOR partial2;
      PC_GEOMETRY_BASIS_VECTOR row2;
      PcVecScale(p22.xyz, *(NUVEC *)&m[2]->m20, input->basis_weights.z);
      f32 weight = input->basis_weights.y;
      p21.x = m[1]->m20 * weight;
      p21.y = m[1]->m21 * weight;
      p21.z = m[1]->m22 * weight;
      PcVecScale(p20.xyz, *(NUVEC *)&m[0]->m20, input->basis_weights.x);
      fun_005f74e0(partial2.xyz, p20.xyz, p21.xyz);
      fun_005f74e0(row2.xyz, partial2.xyz, p22.xyz);
      row2.x = -row2.x;
      row2.y = -row2.y;
      row2.z = -row2.z;
      PC_GEOMETRY_BASIS_VECTOR cross;
      NuVecCross(&cross.xyz, &row1.xyz, &row2.xyz);
      PC_GEOMETRY_CORNER *corners = output->corners;
      if (input->skin_indices[0] >= 0 && g_unk029f1b14->matrix_count > 1) {
        corners[0] = input->corners[0];
        for (i32 corner = 1; corner < 4; ++corner) {
          NUVEC delta;
          NuVecSub(&delta, &input->corners[corner].position,
                   &input->corners[corner - 1].position);
          corners[corner] = corners[corner - 1];
          for (i32 j = 0; j < 3; ++j) {
            i32 index = input->skin_indices[j];
            if (index >= 0 && index < (i32)g_unk029f1b14->matrix_count) {
              NUVEC transformed;
              f32 weight = (f64)input->skin_weights[j] * (1.0f / 255.0f);
              NuVecMtxTransform(
                  &transformed, &delta,
                  &g_unk029f1b14->matrices[index * 3 + corner - 1]);
              NuVecScale(&transformed, &transformed, weight);
              NuVecAdd(&corners[corner].position, &corners[corner].position,
                       &transformed);
            }
          }
        }
      } else {
        for (i32 corner = 0; corner < 4; ++corner) {
          corners[corner] = input->corners[corner];
        }
      }
      NUMTX matrix;
      matrix.m00 = row2.x;
      matrix.m01 = row2.y;
      matrix.m02 = row2.z;
      matrix.m03 = 0;
      matrix.m10 = cross.x;
      matrix.m11 = cross.y;
      matrix.m12 = cross.z;
      matrix.m13 = 0;
      matrix.m20 = row1.x;
      matrix.m21 = row1.y;
      matrix.m22 = row1.z;
      matrix.m23 = 0;
      matrix.m30 = row0.x;
      matrix.m31 = row0.y;
      matrix.m32 = row0.z;
      matrix.m33 = 1;
      for (i32 corner = 0; corner < 4; ++corner) {
        NuVecMtxTransform(&corners[corner].position, &corners[corner].position,
                          &matrix);
      }
      output->basis_axis.x = row1.x;
      output->basis_axis.y = row1.y;
      output->basis_axis.z = row1.z;
      output->distance_squared = 0;
      for (i32 corner = 0; corner < 4; ++corner) {
        corners[corner].w = input->output_w[corner];
      }
      ++done;
    }
  }
  a->done = done;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e9c90
u8 FUN_006e9c90(i32 a, Unk006e9c90Arg *b, i32 *c) {
  g_unk029f1b14 = (PC_DYNAMIC_GEOMETRY *)a;
  g_unk029f1b18 = b;
  (*(i32 *)&g_unk029f1b1c) = *c;
  NuMovieGrabRunThreads(0, b->f8, 0x64, FUN_006e9550);
  for (i32 i = 0; i < g_movieGrabThreads.f_0; i++) {
    if (((Unk006e9c90Item *)((u8 *)&g_movieGrabThreads + 0x20))[i].v > 0) {
      *c += ((Unk006e9c90Item *)((u8 *)&g_movieGrabThreads + 0x20))[i].v;
    }
  }
  return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006e9cf0
i32 PcUpdateGeometryDistances(PC_GEOMETRY_OUTPUT *output,
                              PC_GEOMETRY_SORT_ITEM *items, i32 count) {
  PC_GEOMETRY_BASIS_VECTOR origin;
  origin.x = (*(NUVEC4 *)&PcGeometryDistanceOrigin).x;
  origin.y = (*(NUVEC4 *)&PcGeometryDistanceOrigin).y;
  origin.z = (*(NUVEC4 *)&PcGeometryDistanceOrigin).z;
  for (i32 i = 0; i < count; ++i) {
    PC_GEOMETRY_BASIS_VECTOR delta;
    NUVEC *position = &output[i].corners[2].position;
    NUVEC difference;
    fun_005f7500(difference, origin.xyz, *position);
    delta.xyz = difference;
    output[i].distance_squared = Nu3dPcIncludesVuVecLengthSq(delta);
  }
  for (i32 i = 0; i < count; ++i) {
    items[i].distance_squared = output[items[i].output_index].distance_squared;
  }
  return 1;
}

struct MovieGrabSrc {
  char pad0[0xc];
  i32 *indices;
};

struct MovieSortElem {
  int a;
  float key;
  int c;
};

// FUNCTION: LEGOBATMAN 0x006e9f50
int MovieQuickSort(MovieSortElem *items, int output, int left, int right) {
  MovieSortElem pivot;
  MovieSortElem swap;
  int first = left;
  int last = right;
  int middle = first + (last - first) / 2;
  swap = items[left];
  items[left] = items[middle];
  items[middle] = swap;
  pivot = items[left];
  while (left < right) {
    while (items[right].key < pivot.key && left < right) {
      right--;
    }
    if (left != right) {
      swap = items[left];
      items[left] = items[right];
      items[right] = swap;
      left++;
    }
    while (items[left].key > pivot.key && left < right) {
      left++;
    }
    if (left != right) {
      swap = items[right];
      items[right] = items[left];
      items[left] = swap;
      right--;
    }
    items[left] = pivot;
  }
  middle = left;
  left = first;
  right = last;
  if (left < middle) {
    MovieQuickSort(items, output, left, middle - 1);
  }
  if (right > middle) {
    MovieQuickSort(items, output, middle + 1, right);
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ea120
i32 NuMovieGrabCopyEntries(MovieGrabSrc *src, PC_GEOMETRY_OUTPUT *dest,
                           i32 count) {
  i32 i;
  for (i = 0; i < count; ++i) {
    dest[i] = g_nuInstSurfGeomUnk029f3ed8[src->indices[i * 3]];
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ea170
void NuScreenDumpRequest_006ea170(char *name, i32 index, i32 a, i32 b) {
  g_nuScreenDumpName = name;
  g_nuScreenDumpPending = 1;
  g_nuScreenDumpIndex = index;
  g_nuScreenDumpUnk029d1050 = a;
  g_nuScreenDumpUnk029d1054 = b;
}

// FUNCTION: LEGOBATMAN 0x006ea1a0
extern "C" void NuScreenDump(void) {
  char name[0x100];
  if (g_nuScreenDumpPending) {
    sprintf(name, "%s_%d.bmp", g_nuScreenDumpName, g_nuScreenDumpIndex);
    NudxFw_GrabThumbnailScreenshotAsBMP(g_nuScreenDumpUnk029d1050,
                                        g_nuScreenDumpUnk029d1054);
    void *file = (void *)NuFileOpen(name, 1);
    if (file != NULL) {
      NuFileWrite((i32)file, (void *)PcGetValue009d58fc(),
                  PcGetValue009d5900());
      NuFileClose((i32)file);
    }
    NudxFw_ReleaseThumbnailScreenshotData();
    g_nuScreenDumpPending = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006ea240
i32 NuMovieGrabAttachFrameBuffer(numoviegrabinfo_s *info) {
  D3DDISPLAYMODE mode = d3dCore.modes[d3dCore.current_mode];
  info->width = mode.Width;
  info->height = mode.Height;
  info->buffer =
      NuMemAllocFn(info->bpp * mode.Height * mode.Width + 0x3c, __FILE__, 0x2e);
  return info->buffer != 0;
}

// FUNCTION: LEGOBATMAN 0x006ea2a0
void NuMovieGrabDetachFrameBuffer(numoviegrabinfo_s *info) {
  if (info->buffer != 0) {
    NuMemFreeFn(info->buffer, __FILE__, 0x3f);
    info->buffer = 0;
  }
}

// Grabs the back buffer as a .bmp image and copies its pixels out.
// FUNCTION: LEGOBATMAN 0x006ea2d0
i32 NuMovieGrabGetFrame(numoviegrabinfo_s *info) {
  if (info->buffer == 0)
    return 0;
  i32 width = info->width;
  i32 height = info->height;
  u8 *bitmap = 0;
  i32 size =
      d3dCore.SaveBackBufferAsBMPInMemory(width, height, (void **)&bitmap);
  if (size == *(i32 *)(bitmap + 2)) {
    u8 *pixels = bitmap + 0x36;
    if (info->bpp == 4) {
      memcpy(info->buffer, pixels, width * height * 4);
    } else if (info->bpp == 3) {
      for (i32 y = 0; y < info->height; y++) {
        for (i32 x = 0; x < info->width; x++) {
          ((u8 *)info->buffer)[(info->width * y + x) * 3] =
              pixels[(info->width * y + x) * 4];
          ((u8 *)info->buffer)[(info->width * y + x) * 3 + 1] =
              pixels[(info->width * y + x) * 4 + 1];
          ((u8 *)info->buffer)[(info->width * y + x) * 3 + 2] =
              pixels[(info->width * y + x) * 4 + 2];
        }
      }
    }
    NuMemFreeFn(bitmap, __FILE__, 0x87);
    return 1;
  }
  NuMemFreeFn(bitmap, __FILE__, 0x8c);
  return 0;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
// (there the colour follows in the same struct; here it is its own variable)
union PC_HG_SHADOW_STATE { // size 0xc

  struct {      // size 0xc
    i32 state0; // 0x0
    i32 state1; // 0x4
    i32 state2; // 0x8
  };

  NUVEC direction;
};

f32 PCShadowFarValue;
extern f32 PCShadowFarValue;
f32 PCShadowNearValue;
extern f32 PCShadowNearValue;
extern u32 g_rndr_299658c;

// FUNCTION: LEGOBATMAN 0x006ea3d0
void Unk_006ea3d0(void) {}

// FUNCTION: LEGOBATMAN 0x006ea3e0
void NuMovieGrabClear(u32 flags, u32 color, f32 z) {
  i32 mode = g_unk029dcc24;
  u32 f = 0;
  if (mode != 4 || g_unk029dcc28 != 0) {
    if (flags & 0x100)
      f = 1;
  }
  if (mode != 4 || g_unk029dcc2c != 0) {
    if (flags & 0x200)
      f |= 6;
    if (flags & 0x800)
      f |= 4;
  }
  if (flags != 0) {
    PCDeviceClear(0, 0, f,
                  ((color & 0xff) << 16) + ((color >> 16) & 0xff) +
                      (color & 0xff000000) + (color & 0xff00),
                  z, 0);
    mode = g_unk029dcc24;
  }
  if (mode > 0) {
    if (mode > 2) {
      if (mode == 4 && g_unk029dcc28 != 0) {
        g_unk029dcc28->f34 = nuapi.frame_count;
        return;
      }
    } else {
      d3dCore.FUN_0052b0e0(mode == 2);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009a2194
static i32 g_unk_009a2194 = -1;
extern i32 g_unk_009a2194;

// FUNCTION: LEGOBATMAN 0x006ea4b0
void FUN_006ea4b0(nueffecttex_s *obj) {
  switch (g_unk029dcc24) {
  case 1:
  case 2:
    if (obj != 0)
      obj->f30 = nuapi.frame_count;
    d3dCore.FUN_0052d240(obj);
    return;
  case 3:
    if (obj != 0)
      obj->f30 = nuapi.frame_count;
    d3dCore.FUN_0052d320(obj);
    return;
  case 4:
    NuErrorUnk006e40d0("", obj);
    return;
  default:
    NuErrorUnk006e40d0("", obj);
  }
}

// FUNCTION: LEGOBATMAN 0x006ea520
void FUN_006ea520(i32 v) {
  if (g_unk_009a2194 == v) {
    if (v != -1) {
      return;
    }
  } else if (v != -1) {
    g_unk_009a2194 = v;
  }
  if (g_unk029dcc08 != 0) {
    g_unk029dcc08->f30 = nuapi.frame_count;
  }
  FUN_006ea4b0(g_unk029dcc08);
}

// FUNCTION: LEGOBATMAN 0x006ea560
void FUN_006ea560(char flag) { d3dCore.FUN_0052bb00(flag, flag, 0); }

// FUNCTION: LEGOBATMAN 0x006ea580
void Unk_006ea580(i32 *width, i32 *height) {
  if (g_unk029dcc24 > 0) {
    if (g_unk029dcc24 > 3) {
      if (g_unk029dcc24 == 4) {
        *width = g_unk029dcc28->width;
        *height = g_unk029dcc28->height;
        return;
      }
    } else {
      *width = d3dCore.pp.BackBufferWidth;
      *height = d3dCore.pp.BackBufferHeight;
      return;
    }
  }
  NuErrorUnk006e40d0("");
  *height = 0;
  *width = 0;
}

// GLOBAL: LEGOBATMAN 0x029ddd94
PC_EFFECT_SURFACE g_unk029ddd94;
// GLOBAL: LEGOBATMAN 0x029dddd0
PC_EFFECT_SURFACE g_unk029dddd0;

// FUNCTION: LEGOBATMAN 0x006ea5f0
void FUN_006ea5f0(void) {
  g_unk029dddd0.Reset();
  g_unk029ddd94.Reset();
}

// FUNCTION: LEGOBATMAN 0x006ea610
void Unk_006ea610(void) {}

// FUNCTION: LEGOBATMAN 0x006ea620
void FUN_006ea620(void) { d3dCore.FUN_0052b1c0(); }

// FUNCTION: LEGOBATMAN 0x006ea630
void Unk_006ea630(void) {}

// GLOBAL: LEGOBATMAN 0x029dcc34
Unk_029dcc34_s g_unk029dcc34;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ea640
void NuRndrShadowDirCol(const NUVEC *direction, u32 colour, f32 near_distance,
                        f32 far_distance) {
  (*(union PC_HG_SHADOW_STATE *)&g_unk029dcc34).direction = *direction;
  PCShadowNearValue = near_distance;
  PCShadowFarValue = far_distance;
  g_rndr_299658c = ((colour >> 1) & 0x007f7f7fu) + (colour & 0xff000000u) * 2u;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
struct PC_HG_SHADOW_PACKET { // size 0x68
  NUMTX matrix;              // 0x00
  void *ellipse;             // 0x40
  void *cylinder;            // 0x44
  void *third_shape;         // 0x48
  i32 state0;                // 0x4c
  i32 state1;                // 0x50
  i32 state2;                // 0x54
  i32 state_byte;            // 0x58
  f32 near_value;            // 0x5c
  f32 far_value;             // 0x60
  u8 ellipse_count;          // 0x64
  u8 cylinder_count;         // 0x65
  u8 third_count;            // 0x66
  u8 sequence;               // 0x67
};

extern i32 PCShadowPacketSequence;
extern i32 PCShadowPacketCount;
// GLOBAL: LEGOBATMAN 0x029dcc50
static i32 g_unk029dcc50;
extern i32 g_unk029dcc50;
struct UnkIBuf;
struct UnkIBuf;
struct UnkIBufVtbl;

struct UnkIBuf {
  UnkIBufVtbl *vtbl;
};

// GLOBAL: LEGOBATMAN 0x029dcc44
static UnkIBuf *g_unk029dcc44;
extern UnkIBuf *g_unk029dcc44;
extern i32 g_unk029f4634;
extern char *g_unk029f4638;
extern u32 g_unk029f463c;
// GLOBAL: LEGOBATMAN 0x029e3c58
u32 *g_unk029e3c58;
extern u32 *g_unk029e3c58;
// GLOBAL: LEGOBATMAN 0x029ee870
i32 *g_unk029ee870;
extern i32 *g_unk029ee870;
MovieVB *g_unk029dcc30_vb;
extern MovieVB *g_unk029dcc30_vb;

// FUNCTION: LEGOBATMAN 0x006ea690
void MovieGrab_CreateQuadVB() {
  MovieVtx *v;
  if (g_unk029dcc30_vb) {
    g_unk029dcc30_vb->vtbl->Release(g_unk029dcc30_vb);
    g_unk029dcc30_vb = 0;
  }
  PCDeviceCreateVertexBuffer(0x70, 0, 0, 1, (void **)&g_unk029dcc30_vb);
  if (g_unk029dcc30_vb->vtbl->Lock(g_unk029dcc30_vb, 0, 0, (void **)&v, 0) >=
      0) {
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 0.5f;
    v[0].rhw = 1.0f;
    v[0].color = 0x80000000;
    v[1].x = (f32)d3dCore.pp.BackBufferWidth;
    v[1].y = 0.0f;
    v[1].z = 0.5f;
    v[1].rhw = 1.0f;
    v[1].color = 0x80000000;
    v[2].x = (f32)d3dCore.pp.BackBufferWidth;
    v[2].y = (f32)d3dCore.pp.BackBufferHeight;
    v[2].z = 0.5f;
    v[2].rhw = 1.0f;
    v[2].color = 0x80000000;
    v[3].x = 0.0f;
    v[3].y = (f32)d3dCore.pp.BackBufferHeight;
    v[3].z = 0.5f;
    v[3].rhw = 1.0f;
    v[3].color = 0x80000000;
    g_unk029dcc30_vb->vtbl->Unlock(g_unk029dcc30_vb);
  }
}

// FUNCTION: LEGOBATMAN 0x006ea7e0
void MovieGrab_SetupQuadState() {
  PCDeviceSetVertexShader(0);
  PCDeviceSetPixelShader(0);
  PCDeviceSetRenderState(0xe, 0);
  PCDeviceSetRenderState(0x89, 0);
  PCDeviceSetRenderState(0x1d, 0);
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTextureStageState(0, (_D3DTEXTURESTAGESTATETYPE)1, 2);
  PCDeviceSetTextureStageState(0, (_D3DTEXTURESTAGESTATETYPE)2, 0);
  PCDeviceSetTextureStageState(0, (_D3DTEXTURESTAGESTATETYPE)4, 2);
  PCDeviceSetTextureStageState(0, (_D3DTEXTURESTAGESTATETYPE)5, 0);
  PCDeviceSetTextureStageState(1, (_D3DTEXTURESTAGESTATETYPE)1, 1);
  PCDeviceSetTextureStageState(1, (_D3DTEXTURESTAGESTATETYPE)4, 1);
  PCDeviceSetRenderState(0x34, 1);
  PCDeviceSetRenderState(0xb9, 0);
  PCDeviceSetRenderState(0x38, 6);
  PCDeviceSetRenderState(0x37, 2);
  PCDeviceSetRenderState(0x35, 2);
  PCDeviceSetRenderState(0x36, 2);
  PCDeviceSetRenderState(0x39, 0);
  PCDeviceSetRenderState(0x3a, 0xff);
  PCDeviceSetRenderState(0x3b, 0xff);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0x1b, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0xab, 1);
  PCDeviceSetRenderState(0x13, 8);
  PCDeviceSetRenderState(0x14, 7);
  PCDeviceSetVertexDeclaration(d3dCore.screen_uv_declaration);
  PCDeviceSetStreamSource(0, (void *)g_unk029dcc30_vb, 0, 0x1c);
  PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)6, 0, 2);
}

// FUNCTION: LEGOBATMAN 0x006ea930
void FUN_006ea930() {
  PCDeviceDrawPrimitiveUPPc(4, g_unk029f4634 / 3, g_unk029f4638, 0xc);
  for (u32 i = 0; i < g_unk029f463c; i++) {
    PCDeviceDrawPrimitiveUPPc(6, g_unk029ee870[i] - 2,
                              g_unk029f4638 + g_unk029e3c58[i] * 12, 0x48);
  }
}

extern "C" void PCDeviceSetWorldIdentity(void);
// GLOBAL: LEGOBATMAN 0x029dcc40
static void *g_unk029dcc40;
extern void *g_unk029dcc40;

// FUNCTION: LEGOBATMAN 0x006ea9b0
void FUN_006ea9b0() {
  if (!g_PCSettings.shadows_enabled || g_PCSettings.shadow_method != 1 ||
      !PCShadowPacketCount) {
    PCShadowPacketCount = 0;
    g_unk029f4634 = 0;
    g_unk029f463c = 0;
    return;
  }
  FUN_00727880(0x80, 0);
  PCDeviceSetVertexShader(0);
  PCDeviceSetPixelShader(0);
  PCDeviceSetTexture(0, 0);
  PCDeviceSetWorldIdentity();
  PCDeviceSetVertexDeclaration((IDirect3DVertexDeclaration9 *)g_unk029dcc40);
  PCDeviceSetRenderState(0xe, 0);
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0x17, 4);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 1);
  PCDeviceSetRenderState(0x13, 1);
  PCDeviceSetRenderState(0x14, 2);
  d3dCore.FUN_0052bb00(1, 1, 0);
  PCDeviceSetRenderState(0x34, 1);
  PCDeviceSetRenderState(0xb9, 0);
  PCDeviceSetRenderState(0x38, 8);
  PCDeviceSetRenderState(0x37, 1);
  PCDeviceSetRenderState(0x35, 1);
  PCDeviceSetRenderState(0x36, 1);
  PCDeviceSetRenderState(0x39, 0xff);
  PCDeviceSetRenderState(0x3a, 0xff);
  PCDeviceSetRenderState(0x3b, 0xff);
  PCDeviceSetRenderState(0x16, 2);
  PCDeviceSetRenderState(0x36, 4);
  FUN_006ea930();
  PCDeviceSetRenderState(0x16, 3);
  PCDeviceSetRenderState(0x36, 5);
  FUN_006ea930();
  PCDeviceSetRenderState(0x1b, 0);
  d3dCore.FUN_0052bb00(0, 0, 0);
  MovieGrab_SetupQuadState();
  PCDeviceSetRenderState(7, 1);
  PCDeviceSetRenderState(0x34, 0);
  PCDeviceSetRenderState(0xe, 1);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0x16, 3);
  g_unk029f463c = 0;
  g_unk029f4634 = 0;
  PCShadowPacketCount = 0;
}

// FUNCTION: LEGOBATMAN 0x006eab50
void FUN_006eab50() {
  PCDeviceReleaseTexture((IDirect3DBaseTexture9 **)&g_unk029dcc44);
}

// FUNCTION: LEGOBATMAN 0x006eab60
void MovieReleaseTextureAndFinish() {
  PCDeviceReleaseTexture((IDirect3DBaseTexture9 **)&g_unk029dcc44);
  MovieGrab_CreateQuadVB();
}

// FUNCTION: LEGOBATMAN 0x006eab80
void FUN_006eab80(i32 v) { g_unk029dcc50 = v; }

// FUNCTION: LEGOBATMAN 0x006eab90
void Unk_006eab90(void) { NuErrorUnk006e40d0(""); }

// FUNCTION: LEGOBATMAN 0x006eaba0
void Unk_006eaba0(void) { NuErrorUnk006e40d0(""); }

// FUNCTION: LEGOBATMAN 0x006eabb0
void Unk_006eabb0(void) { NuErrorUnk006e40d0(""); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006eabc0
void PCEnqueueHierarchyShadowGroup(NUMTX *matrix, void *ellipse,
                                   i32 ellipse_count, void *cylinder,
                                   i32 cylinder_count, void *third,
                                   i32 third_count) {
  if (PCShadowPacketCount >= 280) {
    return;
  }
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount]
      .near_value = PCShadowNearValue;
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount]
      .far_value = PCShadowFarValue;
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount].state0 =
      (*(union PC_HG_SHADOW_STATE *)&g_unk029dcc34).state0;
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount].state1 =
      (*(union PC_HG_SHADOW_STATE *)&g_unk029dcc34).state1;
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount].state2 =
      (*(union PC_HG_SHADOW_STATE *)&g_unk029dcc34).state2;
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount]
      .state_byte = ((i8 *)&g_rndr_299658c)[3];
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount].matrix =
      *matrix;
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount].ellipse =
      ellipse;
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount]
      .ellipse_count = (u8)ellipse_count;
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount].cylinder =
      cylinder;
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount]
      .cylinder_count = (u8)cylinder_count;
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount]
      .third_shape = third;
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount]
      .third_count = (u8)third_count;
  ((struct PC_HG_SHADOW_PACKET *)&g_unk029e6960)[PCShadowPacketCount].sequence =
      (u8)PCShadowPacketSequence;
  ++PCShadowPacketCount;
  ++PCShadowPacketSequence;
}

struct Unk6eaf10 {
  i32 f0;
  i32 f4;
  char pad8[2];
  i16 fa;
  i32 fc;
  i16 f10;
  char pad12[6];
  i16 f18;
  i16 f1a;
  char pad1c[4];
  i16 f20;
};

struct Unk6eac90Group {
  void *ellipse;
  void *cylinder;
  void *third;
  u8 ellipse_count;
  u8 cylinder_count;
  u8 third_count;
  u8 joint;
};

struct Unk6eac90Obj {
  char pad0[0x19c];
  Unk6eac90Group *groups;
  u8 disabled;
};

i32 g_unk009a727c = 1;
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

// FUNCTION: LEGOBATMAN 0x006eac90
void FUN_006eac90(Unk6eac90Obj *obj, NUMTX *parent, NUMTX *base, u8 *remap) {
  if (g_PCSettings.shadows_enabled != 0 && g_PCSettings.shadow_method == 1) {
    Unk6eac90Group *g = obj->groups;
    if (g != NULL && obj->disabled == 0 && g->joint != 0xff) {
      do {
        if (PCShadowPacketCount < 0x118 && g_unk009a727c != 0) {
          NUMTX tmp;
          if (remap != NULL)
            NuMtxMulVU0(&tmp, &base[remap[g->joint]], parent);
          else
            NuMtxMulVU0(&tmp, &base[g->joint], parent);
          PCEnqueueHierarchyShadowGroup(&tmp, g->ellipse, g->ellipse_count,
                                        g->cylinder, g->cylinder_count,
                                        g->third, g->third_count);
          g_unk029f2b30.NuRndrFxClearFlags = 1;
        }
        g++;
      } while (g->joint != 0xff);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ead80
u8 *Unk_006ead80(void) { return g_unk029f4018.f_4b8.f_0; }

// GLOBAL: LEGOBATMAN 0x029ee87c
int g_unk029ee87c;
// GLOBAL: LEGOBATMAN 0x029ee87c
extern i32 g_unk029ee87c;
// GLOBAL: LEGOBATMAN 0x029dcac4
extern int g_unk029dcac4;
// GLOBAL: LEGOBATMAN 0x029dcac4
extern i32 g_unk029dcac4;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern variptr_u *NuDisplayListStreamCursor;
// GLOBAL: LEGOBATMAN 0x00b05ffc
char g_unk00b05ffc[4];
// GLOBAL: LEGOBATMAN 0x00b05ffc
extern char g_unk00b05ffc[];

// FUNCTION: LEGOBATMAN 0x006ead90
void Unk_006ead90(void) {
  (*(u32 ***)&NuDisplayListStreamCursor) = (u32 **)g_unk00b05ffc;
  g_unk029ee87c = g_unk029dcac4;
}

// FUNCTION: LEGOBATMAN 0x006eadb0
u32 **Unk_006eadb0(void) {
  *((u32 **)NuDisplayListStreamCursor) =
      (u32 *)(((u32) * ((u32 **)NuDisplayListStreamCursor) + 15) & ~15);
  return ((u32 **)NuDisplayListStreamCursor);
}

// FUNCTION: LEGOBATMAN 0x006eadd0
i32 Unk_006eadd0(void) { return g_unk029ee87c; }

// FUNCTION: LEGOBATMAN 0x006eade0
void NuDisplayListCheckStreamOverflow(void) {
  if ((u32) * ((u32 **)NuDisplayListStreamCursor) > (u32)g_unk029ee87c) {
    NuErrorUnk006e40e0("");
  }
}

struct Unk006eae00Obj {
  i32 f0;
  i32 f4;
};

// FUNCTION: LEGOBATMAN 0x006eae00
static __declspec(noinline) void Unk_006eae00(Unk006eae00Obj *o, i32 v) {
  o->f4 = v;
}

// Keeps Unk_006eae00 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae00(Unk006eae00Obj *o, i32 v) { Unk_006eae00(o, v); }

struct Unk006eae10Obj {
  u8 f0;
  u8 f1;
};

// FUNCTION: LEGOBATMAN 0x006eae10
static __declspec(noinline) void Unk_006eae10(Unk006eae10Obj *o) { o->f1 = 3; }

// Keeps Unk_006eae10 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae10(Unk006eae10Obj *o) { Unk_006eae10(o); }

// FUNCTION: LEGOBATMAN 0x006eae20
static __declspec(noinline) void Unk_006eae20(Unk006eae10Obj *o) { o->f1 = 0; }

// Keeps Unk_006eae20 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae20(Unk006eae10Obj *o) { Unk_006eae20(o); }

// FUNCTION: LEGOBATMAN 0x006eae30
static __declspec(noinline) void Unk_006eae30(Unk006eae10Obj *o) { o->f1 = 1; }

// Keeps Unk_006eae30 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae30(Unk006eae10Obj *o) { Unk_006eae30(o); }

// FUNCTION: LEGOBATMAN 0x006eae40
static __declspec(noinline) void Unk_006eae40(Unk006eae10Obj *o) { o->f1 = 4; }

// Keeps Unk_006eae40 alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae40(Unk006eae10Obj *o) { Unk_006eae40(o); }

struct PcDlItem { // size 0x10
  u8 type;        // 0x0
  u8 id;          // 0x1
  u8 pad2[2];
  void *next; // 0x4
  u32 data[2];
};

static __forceinline void PcItemSetOpCases(PcDlItem *item, u8 op) {
  switch (op) {
  case 3:
    item->id = 3;
    break;
  case 0:
    item->id = 0;
    break;
  case 1:
    item->id = 1;
    break;
  case 4:
    item->id = 4;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006eae50
static __declspec(noinline) void PcItemSetOp(PcDlItem *item, u8 op) {
  PcItemSetOpCases(item, op);
}

// Keeps PcItemSetOp alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae50(PcDlItem *item, u8 *op) {
  PcItemSetOp(item, op[0]);
  PcItemSetOp(item + 1, op[1]);
}

// FUNCTION: LEGOBATMAN 0x006eaec0
static __declspec(noinline) void PcItemInit(PcDlItem *item, u8 type, u8 op,
                                            void *next) {
  item->type = type;
  item->next = next;
  PcItemSetOpCases(item, op);
}

struct PcDlStream {
  u8 pad0[0x24];
  PcDlItem *cursor; // 0x24
};

// FUNCTION: LEGOBATMAN 0x006eae90
static __declspec(noinline) PcDlItem *PcStreamAdd(PcDlStream *s, u8 type,
                                                  void *next) {
  s->cursor->type = type;
  s->cursor->id = 3;
  s->cursor->next = next;
  s->cursor++;
  return s->cursor - 1;
}

// Keeps PcStreamAdd alive and static; the exe has no reference to it.
void Unk_InlineUser_006eae90(PcDlStream *s, u8 *type, void **next) {
  PcStreamAdd(s, type[0], next[0]);
  PcStreamAdd(s + 1, type[1], next[1]);
}

// Keeps PcItemInit alive and static; the exe has no reference to it.
void Unk_InlineUser_006eaec0(PcDlItem *item, u8 *op, void **next) {
  PcItemInit(item, op[0], op[1], next[0]);
  PcItemInit(item + 1, op[2], op[3], next[1]);
}

// FUNCTION: LEGOBATMAN 0x006eaf10
void NuDisplayListResetStateCache(Unk6eaf10 *o) {
  o->f0 = 0;
  o->f4 = -1;
  o->fc = -1;
  o->f10 = -1;
  o->f18 = -1;
  o->f1a = -1;
  o->fa = -1;
  o->f20 = -1;
}

// write it here

// FUNCTION: LEGOBATMAN 0x006eaf40
void Unk_006eaf40(void) {}

// GLOBAL: LEGOBATMAN 0x00b102c8
NUGLOBALRNDRSTATE render_state;

// FUNCTION: LEGOBATMAN 0x006eaf50
extern "C" i32 NuRndrSetAmbientLightPS(NUVEC *colour) {
  render_state.ambient_intensity.x = colour->x;
  render_state.ambient_intensity.y = colour->y;
  render_state.ambient_intensity.z = colour->z;
  render_state.global_id++;
  render_state.lights_id++;
  render_state.light_packet_cache = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006eaf90
extern "C" void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1,
                                             nuvec_s *a2, nuvec_s *a3,
                                             nuvec_s *a4, nuvec_s *a5) {
  void *vp = (void *)NuCameraGetViewportMtx();
  render_state.light_intensity[0] = *a1;
  render_state.light_intensity[1] = *a3;
  render_state.light_intensity[2] = *a5;
  NuVecMtxRotate(&render_state.light_direction[0], a0, (numtx_s *)vp);
  NuVecMtxRotate(&render_state.light_direction[1], a2, (numtx_s *)vp);
  NuVecMtxRotate(&render_state.light_direction[2], a4, (numtx_s *)vp);
  NuVecNorm(&render_state.light_direction[0], &render_state.light_direction[0]);
  NuVecNorm(&render_state.light_direction[1], &render_state.light_direction[1]);
  NuVecNorm(&render_state.light_direction[2], &render_state.light_direction[2]);
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
}

// FUNCTION: LEGOBATMAN 0x006eb080
void FUN_006eb080(nuvec_s *a0, nuvec_s *a1, nuvec_s *a2, nuvec_s *a3,
                  nuvec_s *a4, nuvec_s *a5) {
  void *vp = (void *)NuCameraGetViewportMtx();
  render_state.light_intensity_0a0[0] = *a1;
  render_state.light_intensity_0a0[1] = *a3;
  render_state.light_intensity_0a0[2] = *a5;
  NuVecMtxRotate(&render_state.light_direction_07c[0], a0, (numtx_s *)vp);
  NuVecMtxRotate(&render_state.light_direction_07c[1], a2, (numtx_s *)vp);
  NuVecMtxRotate(&render_state.light_direction_07c[2], a4, (numtx_s *)vp);
  NuVecNorm(&render_state.light_direction_07c[0],
            &render_state.light_direction_07c[0]);
  NuVecNorm(&render_state.light_direction_07c[1],
            &render_state.light_direction_07c[1]);
  NuVecNorm(&render_state.light_direction_07c[2],
            &render_state.light_direction_07c[2]);
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
}

// FUNCTION: LEGOBATMAN 0x006eb170
i32 FUN_006eb170(nuvec4_s *position, nuvec_s *colour, u32 count) {
  numtx_s *vp = (numtx_s *)NuCameraGetViewportMtx();
  render_state.point_light_count = (u8)count;
  NuMemCpy(render_state.point_light_colour, colour, count * sizeof(nuvec_s));
  for (u32 i = 0; i != count; i++) {
    NuVecMtxTransform((nuvec_s *)&render_state.point_lights[i].position,
                      (nuvec_s *)&position[i], vp);
    render_state.point_lights[i].inverse_range = 1.0f / position[i].w;
  }
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006eb200
void FUN_006eb200(nuvec4_s *position, nuvec4_s *direction, nuvec_s *colour) {
  numtx_s *vp = (numtx_s *)NuCameraGetViewportMtx();
  render_state.spot_colour = *colour;
  NuVecMtxTransform((nuvec_s *)&render_state.spot_position, (nuvec_s *)position,
                    vp);
  NuVecMtxRotate(&render_state.spot_direction, (nuvec_s *)direction, vp);
  render_state.spot_inverse_range = 1.0f / position->w;
  render_state.spot_angle = direction->w;
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
}

// FUNCTION: LEGOBATMAN 0x006eb280
i32 NuRndrStateSetSpecularLight(const numtx_s *matrix, const NUVEC *colour) {
  render_state.specular_mtx = *matrix;
  render_state.specular_colour = *colour;
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006eb2d0
void NuRndrStateSetSpecularLightEx(const NUVEC *direction,
                                   const numtx_s *matrix, const NUVEC *colour) {
  render_state.specular_mtx = *matrix;
  render_state.specular_colour = *colour;
  render_state.specular_direction = *direction;
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
}

struct DLVertexGroupCursor {
  union {
    u32 addr;
    u32 *u32_ptr;
    f32 *f32_ptr;
    void *void_ptr;
  };
};

// The render state as 0x006eb680 and 0x006eb840 see it.
struct DLVertexGroupSource {
  u8 count;
  u8 pad1;
  u8 flags;
  u8 pad3;
  i8 *values;
};

extern void *nuspecial_vertex_states;
extern i32 PS2_REZ_W;
extern i32 PS2_REZ_H;
void NuVpGetPosition2(f32 *x, f32 *y);
void NuVpGetSize2(f32 *width, f32 *height);

// FUNCTION: LEGOBATMAN 0x006eb340
void FUN_006eb340(void) {
  f32 *scissor = (f32 *)NuCameraGetScissorMtx();
  render_state.camera_matrix = *NuCameraGetViewportMtx();
  render_state.projection_m00 = scissor[0];
  render_state.projection_m11 = scissor[5];
  render_state.projection_m22 = scissor[10];
  render_state.projection_m23 = scissor[11];
  render_state.projection_m32 = scissor[14];
  render_state.projection_m33 = scissor[15];
  NuVpGetPosition2(&render_state.viewport_x, &render_state.viewport_y);
  NuVpGetSize2(&render_state.viewport_width, &render_state.viewport_height);
  {
    f64 sx = (f64)PS2_REZ_W / 640.0;
    render_state.global_id += 1;
    render_state.camera_id += 1;
    render_state.camera_packet_cache = 0;
    render_state.viewport_x *= sx;
    render_state.viewport_width *= sx;
  }
  {
    f64 sy = (f64)PS2_REZ_H / 224.0;
    render_state.viewport_y *= sy;
    render_state.viewport_height *= sy;
  }
}

// FUNCTION: LEGOBATMAN 0x006eb420
void FUN_006eb420(i32 value) {
  render_state.fog_state_word = value;
  render_state.global_id += 1;
  render_state.fog_id += 1;
  render_state.fog_packet_cache = 0;
}

struct Unk6eb4c0Out {
  VuVec pos;
  VuVec a[3];
  VuVec b[3];
  VuVec c[3];
  VuVec d[3];
  numtx_s mtx;
  NUVEC t;
};

struct Unk6eb4c0Src {
  u8 pad0[0x28];
  NUVEC pos;  // 0x28
  NUVEC b[3]; // 0x34
  NUVEC a[3]; // 0x58
  NUVEC d[3]; // 0x7c
  NUVEC c[3]; // 0xa0
  u8 pad_c4[0x180 - 0xc4];
  numtx_s mtx; // 0x180
  NUVEC t;     // 0x1c0
};

struct RndrGlobal;
struct RndrGlobal;

// FUNCTION: LEGOBATMAN 0x006eb450
i32 Unk_006eb450(void) { return render_state.fog_state_word; }

// FUNCTION: LEGOBATMAN 0x006eb460
void NuRndrStateSetFogState(f32 near_distance, f32 far_distance, u32 colour,
                            f32 density, f32 a, f32 b) {
  render_state.fog_value_0254 = near_distance;
  render_state.fog_value_0258 = far_distance;
  render_state.fog_pointer_025c = colour;
  render_state.fog_density = density;
  render_state.fog_packet_cache = 0;
  render_state.fog_value_0264 = a;
  render_state.fog_value_0268 = b;
  ++render_state.global_id;
  ++render_state.fog_id;
}

struct DLMtx {
  f32 m[16];
};

struct RndrGlobal {
  u8 pad0[0xa]; // 0x0
  u16 id0a; // 0xa
  i32 global_id; // 0xc
  u16 id10; // 0x10
  u8 pad_12[0x18 - 0x12];
  u16 id18; // 0x18
  u16 id1a; // 0x1a
  u16 id1c; // 0x1c
  u16 id1e; // 0x1e
  u16 id20; // 0x20
  u8 pad_22[0x24 - 0x22];
  void *cache24; // 0x24
  union {
    u8 pad28[0x1f0 - 0x28]; // 0x28
    struct {
      u8 pad_28[0x1d9 - 0x28];
      u8 f_1d9; // 0x1d9
      u8 f_1da; // 0x1da
      u8 pad_1db[0x1dc - 0x1db];
      f32 f_1dc; // 0x1dc
      u8 pad_1e0[0x1e4 - 0x1e0];
      f32 f_1e4; // 0x1e4
      f32 f_1e8; // 0x1e8
      f32 f_1ec; // 0x1ec
    };
  };
  void *cache1f0; // 0x1f0
  DLMtx camera_matrix; // 0x1f4
  f32 proj_m00; // 0x234
  f32 proj_m11; // 0x238
  f32 proj_m22; // 0x23c
  f32 proj_m23; // 0x240
  f32 proj_m32; // 0x244
  f32 proj_m33; // 0x248
  void *cache24c; // 0x24c
  u8 pad_250[0x26c - 0x250];
  void *cache26c; // 0x26c
  f32 viewport[4]; // 0x270
  u32 f_280; // 0x280
  void *cache284; // 0x284
  u8 pad_288[0x298 - 0x288];
  void *cache298; // 0x298
};

// FUNCTION: LEGOBATMAN 0x006eb4c0
void *FUN_006eb4c0(RndrGlobal *g) {
  Unk6eb4c0Src *o = (Unk6eb4c0Src *)g;
  ((DLVertexGroupCursor *)NuDisplayListStreamCursor)->addr =
      (((DLVertexGroupCursor *)NuDisplayListStreamCursor)->addr + 0xf) & ~0xfU;
  DLVertexGroupCursor *cursor =
      ((DLVertexGroupCursor *)NuDisplayListStreamCursor);
  Unk6eb4c0Out *out = (Unk6eb4c0Out *)cursor->void_ptr;
  cursor->addr += sizeof(Unk6eb4c0Out);
  out->pos.x = o->pos.x;
  out->pos.y = o->pos.y;
  out->pos.z = o->pos.z;
  out->pos.w = 1.0f;
  i32 i;
  for (i = 0; i != 3; i++) {
    out->a[i].x = o->a[i].x;
    out->a[i].y = o->a[i].y;
    out->a[i].z = o->a[i].z;
    out->a[i].w = 1.0f;
    out->b[i].xyz = o->b[i];
    out->b[i].w = 1.0f;
  }
  for (i = 0; i != 3; i++) {
    out->c[i].x = o->c[i].x;
    out->c[i].y = o->c[i].y;
    out->c[i].z = o->c[i].z;
    out->c[i].w = 1.0f;
    out->d[i].xyz = o->d[i];
    out->d[i].w = 1.0f;
  }
  out->mtx = o->mtx;
  out->t = o->t;
  return out;
}

// FUNCTION: LEGOBATMAN 0x006eb5c0
void *FUN_006eb5c0(RndrGlobal *o_) {
  char *o = (char *)o_;
  ((DLVertexGroupCursor *)NuDisplayListStreamCursor)->addr =
      (((DLVertexGroupCursor *)NuDisplayListStreamCursor)->addr + 0xf) & ~0xfU;
  DLVertexGroupCursor *cursor =
      ((DLVertexGroupCursor *)NuDisplayListStreamCursor);
  void *packet = cursor->void_ptr;
  *cursor->u32_ptr = ((RndrGlobal *)o)->f_1d9;
  cursor->addr += sizeof(u32);
  f32 *&p = cursor->f32_ptr;
  f32 **c = &p;
  if (((RndrGlobal *)o)->f_1d9 != 0) {
    *(*c)++ = ((RndrGlobal *)o)->f_1dc;
  } else {
    *(*c)++ = 1.0f;
  }
  if (((RndrGlobal *)o)->f_1da != 0) {
    *(*c)++ = ((RndrGlobal *)o)->f_1e4;
    *(*c)++ = ((RndrGlobal *)o)->f_1e8;
    *(*c)++ = ((RndrGlobal *)o)->f_1ec;
  } else {
    *(*c)++ = 1.0f;
    *(*c)++ = 1.0f;
    *(*c)++ = 1.0f;
  }
  return packet;
}

// FUNCTION: LEGOBATMAN 0x006eb650
void *FUN_006eb650(RndrGlobal *o_) {
  char *o = (char *)o_;
  ((DLVertexGroupCursor *)NuDisplayListStreamCursor)->addr =
      (((DLVertexGroupCursor *)NuDisplayListStreamCursor)->addr + 0xf) & ~0xfU;
  DLVertexGroupCursor *cursor =
      ((DLVertexGroupCursor *)NuDisplayListStreamCursor);
  void *packet = cursor->void_ptr;
  *cursor->u32_ptr = ((RndrGlobal *)o)->f_280;
  cursor->addr += sizeof(u32);
  return packet;
}

// FUNCTION: LEGOBATMAN 0x006eb680
void *FUN_006eb680(RndrGlobal *o) {
  NUGLOBALRNDRSTATE *state = (NUGLOBALRNDRSTATE *)o;
  DLVertexGroupCursor *cursor;
  void *packet;
  f32 *field;
  ((DLVertexGroupCursor *)NuDisplayListStreamCursor)->addr =
      (((DLVertexGroupCursor *)NuDisplayListStreamCursor)->addr + 0xf) & ~0xfU;
  cursor = ((DLVertexGroupCursor *)NuDisplayListStreamCursor);
  packet = cursor->void_ptr;
  *cursor->u32_ptr = state->fog_state_word;
  cursor->addr += sizeof(u32);
  if (state->fog_state_word != 0) {
    *cursor->u32_ptr = state->fog_pointer_025c;
    cursor->addr += sizeof(u32);
    field = cursor->f32_ptr;
    *field = state->fog_value_0254;
    cursor->void_ptr = field + 1;
    field = cursor->f32_ptr;
    *field = state->fog_value_0258;
    cursor->void_ptr = field + 1;
    field = cursor->f32_ptr;
    *field = state->fog_density;
    cursor->void_ptr = field + 1;
    field = cursor->f32_ptr;
    *field = state->fog_value_0264;
    cursor->void_ptr = field + 1;
    field = cursor->f32_ptr;
    *field = state->fog_value_0268;
    cursor->void_ptr = field + 1;
  }
  return packet;
}

// FUNCTION: LEGOBATMAN 0x006eb710
void *DisplayListBuildVertexGroupPacket(void *unused) {
  DLVertexGroupCursor *cursor;
  u32 *packet;
  f32 *output;
  i8 *values;
  i32 i;

  if (((DLVertexGroupSource *)nuspecial_vertex_states) != 0) {
    ((DLVertexGroupCursor *)NuDisplayListStreamCursor)->addr =
        (((DLVertexGroupCursor *)NuDisplayListStreamCursor)->addr + 0xf) &
        ~0xfU;
    cursor = ((DLVertexGroupCursor *)NuDisplayListStreamCursor);
    packet = cursor->u32_ptr;
    *packet = ((DLVertexGroupSource *)nuspecial_vertex_states)->count;
    cursor->addr += sizeof(u32);
    *cursor->u32_ptr = ((DLVertexGroupSource *)nuspecial_vertex_states)->flags;
    cursor->addr += sizeof(u32);
    output = cursor->f32_ptr;
    cursor->addr +=
        ((((DLVertexGroupSource *)nuspecial_vertex_states)->count + 3) / 4) *
        0x10;
    values = ((DLVertexGroupSource *)nuspecial_vertex_states)->values;
    for (i = 0; i < ((DLVertexGroupSource *)nuspecial_vertex_states)->count;
         ++i) {
      *output++ = (f32)*values++;
    }
    return packet;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006eb810
void FUN_006eb810(NUGLOBALRNDRSTATE *p) {
  *p = render_state;
  p->fog_packet_cache = NULL;
  p->camera_packet_cache = NULL;
  p->light_packet_cache = NULL;
  p->konst_packet_cache = NULL;
}

// GLOBAL: LEGOBATMAN 0x029f3f14
extern i32 nuspecial_vertex_noffsets;
// GLOBAL: LEGOBATMAN 0x029f3f18
extern u32 nuspecial_vertex_offsets;

// FUNCTION: LEGOBATMAN 0x006eb7b0
u32 *NuDisplayListWriteVertexOffsets(void) {
  DLVertexGroupCursor *cursor;
  u32 *packet;

  if (nuspecial_vertex_noffsets > 0) {
    ((DLVertexGroupCursor *)NuDisplayListStreamCursor)->addr =
        (((DLVertexGroupCursor *)NuDisplayListStreamCursor)->addr + 15) & ~15;
    cursor = ((DLVertexGroupCursor *)NuDisplayListStreamCursor);
    packet = cursor->u32_ptr;
    *packet = nuspecial_vertex_noffsets;
    cursor->addr += 4;
    NuMemCpy(cursor->u32_ptr, (void *)nuspecial_vertex_offsets,
             nuspecial_vertex_noffsets * 16);
    cursor->addr += nuspecial_vertex_noffsets * 16;
    return packet;
  }
  return 0;
}

void FUN_006eb840(char *p);

// FUNCTION: LEGOBATMAN 0x006eb8a0
void FUN_006eb8a0(void) { FUN_006eb840((char *)&render_state); }

// GLOBAL: LEGOBATMAN 0x029960d0
extern NUMTX RndrStateTransform;
// GLOBAL: LEGOBATMAN 0x00b05940
static NUMTX RndrStateScaledTransform;
// GLOBAL: LEGOBATMAN 0x009a1958
static f32 RndrStateTransformScale = 1.0f;

// FUNCTION: LEGOBATMAN 0x006eb8b0
u8 *Unk_006eb8b0(void) { return (u8 *)&render_state; }

// FUNCTION: LEGOBATMAN 0x006eb8c0
void FUN_006eb8c0(void) {
  memset(&render_state, 0, 0x29c);
  NuMtxSetIdentity(&RndrStateTransform);
  NuMtxSetIdentity(&RndrStateScaledTransform);
  RndrStateTransformScale = 1.0f;
  render_state.global_id += 1;
  render_state.fog_id += 1;
  render_state.fog_state_word = 0;
  render_state.fog_packet_cache = 0;
  FUN_006eb340();
}

// FUNCTION: LEGOBATMAN 0x006eb920
extern "C" void RndrStateSetConstAlphaTint(i32 a, i32 b, f32 c, f32 *v) {
  render_state.const_alpha = c;
  render_state.const_alpha_enabled = a;
  render_state.const_tint_enabled = b;
  if (v) {
    render_state.const_tint.x = v[0];
    render_state.const_tint.y = v[1];
    render_state.const_tint.z = v[2];
  }
  i32 one = 1;
  render_state.global_id += one;
  render_state.konst_id += one;
  (*(i32 *)(i32 *)&render_state.konst_packet_cache) = 0;
}

struct NuRndrStateMtl {
  u8 pad0[0x30];
  NuRndrStateMtl *next; // 0x30
  u8 pad34[0x60 - 0x34];
  f32 transform_scale; // 0x60
  u8 pad64[0x99 - 0x64];
  u8 material_kind; // 0x99
};

// FUNCTION: LEGOBATMAN 0x006eb980
void NuRndrStateGetTransform(NUMTX *output, const NuRndrStateMtl *material) {
  const NuRndrStateMtl *selected = material;
  f32 scale;
  NUVEC scaling;

  if (selected->next != 0) {
    selected = selected->next;
  }
  if (selected->material_kind != 0x81 && selected->material_kind != 0x85) {
    *output = RndrStateTransform;
    return;
  }
  scale = selected->transform_scale != 0.0f ? selected->transform_scale : 1.0f;
  if (scale != RndrStateTransformScale) {
    RndrStateTransformScale = scale;
    RndrStateScaledTransform = RndrStateTransform;
    if (scale != 1.0f) {
      scaling.z = scale;
      scaling.y = scale;
      scaling.x = scale;
      NuMtxPreScale(&RndrStateScaledTransform, &scaling);
    }
  }
  *output = RndrStateScaledTransform;
}

// FUNCTION: LEGOBATMAN 0x006eba50
void NuRndrStateSetTransform(const NUMTX *matrix) {
  f32 temporary;

  RndrStateTransformScale = 1.0f;
  RndrStateTransform = *matrix;
  temporary = RndrStateTransform.m01;
  RndrStateTransform.m01 = RndrStateTransform.m10;
  RndrStateTransform.m10 = temporary;
  temporary = RndrStateTransform.m02;
  RndrStateTransform.m02 = RndrStateTransform.m20;
  RndrStateTransform.m20 = temporary;
  temporary = RndrStateTransform.m21;
  RndrStateTransform.m21 = RndrStateTransform.m12;
  RndrStateTransform.m12 = temporary;
  RndrStateScaledTransform = RndrStateTransform;
}

// FUNCTION: LEGOBATMAN 0x006eb840
void FUN_006eb840(char *p) {
  NUGLOBALRNDRSTATE *state = (NUGLOBALRNDRSTATE *)p;
  state->const_alpha_enabled = 0;
  state->const_tint_enabled = 0;
  state->fog_packet_cache = NULL;
  state->light_packet_cache = NULL;
  state->camera_packet_cache = NULL;
  state->konst_packet_cache = NULL;
  state->reflection_packet_cache = NULL;

  render_state.mtl = 0;
  render_state.tex_id = -1;
  render_state.global_id = -1;
  memset(&render_state.lights_id, 0xff, sizeof(render_state.lights_id));
  memset(&render_state.camera_id, 0xff, sizeof(render_state.camera_id));
  memset(&render_state.fog_id, 0xff, sizeof(render_state.fog_id));
  memset(&render_state.konst_id, 0xff, sizeof(render_state.konst_id));
  memset(&render_state.id_020, 0xff, sizeof(render_state.id_020));
}

// FUNCTION: LEGOBATMAN 0x006ebae0
void RndrStateSetReflection(i32 reflection) {
  render_state.reflection_state = reflection;
  render_state.global_id++;
  render_state.reflection_id++;
  render_state.reflection_packet_cache = NULL;
}

void NuRndrClear(i32 clear_flags, i32 bg_colour, f32 alpha);

// FUNCTION: LEGOBATMAN 0x006ebb10
void Unk_006ebb10(f32 a, f32 b, f32 c) {
  render_state.value_288 = a;
  render_state.value_28c = b;
  render_state.global_id++;
  render_state.reflection_id++;
  render_state.reflection_packet_cache = NULL;
  render_state.value_290 = c;
}

struct PC_DL_FACEON_DRAW_PACKET {
  int pad0;
  u32 primitive_count;
  void *vertex_buffer;
  u32 first_vertex;
};

static inline f32 FogFarOr(f32 zero, f32 v) { return v <= zero ? 30000.0f : v; }

// FUNCTION: LEGOBATMAN 0x006ebb50
void NuRndrGetFogParams(f32 *a, f32 *b, f32 *c) {
  f32 v = FogFarOr(0.0f, render_state.value_288);
  *a = v;
  *b = render_state.value_28c;
  *c = render_state.value_290;
}

struct RndrMatView {
  char pad0[0x26c];
  u32 flags_26c;
  u32 flags_270;
};

RndrMatView *g_rndr_mat_b1ba7c;
// GLOBAL: LEGOBATMAN 0x029de330
static f32 g_rndr_f_29de330;
extern f32 g_rndr_f_29de330;
i32 g_unk009a1960 = 1;
struct RndrSizePacket;
struct RndrSizePacket;
void NuRndrResetStreamBuffer(void);
// GLOBAL: LEGOBATMAN 0x00b1bf68
extern VARIPTR g_stream_b1bf68;
// GLOBAL: LEGOBATMAN 0x029d1074
static VARIPTR g_stream_29d1074 = {0};
// GLOBAL: LEGOBATMAN 0x029dcc54
static i32 g_stream_29dcc54;
// GLOBAL: LEGOBATMAN 0x029dcc58
static i32 g_stream_29dcc58;
// GLOBAL: LEGOBATMAN 0x02993f78
extern u32 g_stream_used_2993f78;
// GLOBAL: LEGOBATMAN 0x029d1060
static u32 g_stream_max_used_29d1060;
extern "C" __declspec(dllimport) void __stdcall DebugBreak(void);
// GLOBAL: LEGOBATMAN 0x029dcac4
int g_unk029dcac4;

// FUNCTION: LEGOBATMAN 0x006ebba0
void NuRndrResetStreamBuffer(void) {
  switch (g_stream_29dcc58) {
  case 0:
    *(u32 *)g_unk00b05ffc = g_stream_b1bf68.addr;
    g_unk029dcac4 = g_stream_b1bf68.addr + g_stream_29dcc54;
    break;
  case 1:
    *(u32 *)g_unk00b05ffc = g_stream_29d1074.addr;
    g_unk029dcac4 = g_stream_29d1074.addr + g_stream_29dcc54;
    break;
  }
  if (*(u32 *)g_unk00b05ffc & 15) {
    *(u32 *)g_unk00b05ffc = (*(u32 *)g_unk00b05ffc + 15) & ~15u;
  }
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ebc00
extern "C" void NuRndrSwapStreamBuffers(void) {
  switch (g_stream_29dcc58) {
  case 0:
    g_stream_used_2993f78 = *(u32 *)g_unk00b05ffc - g_stream_b1bf68.addr;
    break;
  case 1:
    g_stream_used_2993f78 = *(u32 *)g_unk00b05ffc - g_stream_29d1074.addr;
    break;
  }
  if (g_stream_used_2993f78 > g_stream_max_used_29d1060) {
    g_stream_max_used_29d1060 = g_stream_used_2993f78;
  }
  if (g_stream_used_2993f78 > (u32)g_stream_29dcc54) {
    NuErrorUnk006e40d0("");
    DebugBreak();
  }
  g_stream_29dcc58 = (g_stream_29dcc58 + 1) % 2;
  NuRndrResetStreamBuffer();
}

// FUNCTION: LEGOBATMAN 0x006ebc80
extern "C" void NuRndrStreamInit(i32 size, VARIPTR *buffer) {
  if (buffer == NULL) {
    g_stream_b1bf68.void_ptr =
        NuMemAllocFn(size,
                     "c:\\tt\\legobatman1_clean\\batman_"
                     "resub2\\nu2api\\nu3d\\pc\\nustream.cpp",
                     0x78);
    g_stream_29d1074.void_ptr =
        NuMemAllocFn(size,
                     "c:\\tt\\legobatman1_clean\\batman_"
                     "resub2\\nu2api\\nu3d\\pc\\nustream.cpp",
                     0x79);
  } else {
    g_stream_b1bf68.addr = (buffer->addr + 31) & ~31u;
    buffer->addr = (g_stream_b1bf68.addr + size + 31) & ~31u;
    g_stream_29d1074.addr = buffer->addr;
    buffer->addr += size;
  }
  g_stream_29dcc54 = size;
  g_stream_29dcc58 = 0;
  memset(g_stream_b1bf68.void_ptr, 0, size);
  memset(g_stream_29d1074.void_ptr, 0, size);
  NuRndrResetStreamBuffer();
}

// FUNCTION: LEGOBATMAN 0x006ec120
void NuRndrSetState006ec120(i32 value) {
  RndrMatView *m;
  g_rndr_f_29de330 = 1.0f;
  m = g_rndr_mat_b1ba7c;
  if (m == NULL || !(m->flags_26c & 0x4000000)) {
    u32 f = m->flags_270;
    if (!(f & 0x10000) && !(f & 4) && !(m->flags_26c & 0x80001000)) {
      goto skip;
    }
  }
  g_rndr_f_29de330 = 0.0f;
skip:
  FUN_00692d10(0x62, &g_rndr_f_29de330);
  g_unk009a1960 = value;
}

struct RndrQ4 {
  u32 a, b, c, d;
};

void FUN_006ebe80(f32 a, RndrQ4 q);
i32 g_rndr_29dcc5c;
// GLOBAL: LEGOBATMAN 0x009a195c
f32 g_unk009a195c = -1.0f;

struct Unk6ebe80Mat {
  char pad0[0x40];
  u32 attribs;
};

void *g_NuPrimVertexBuffer;

struct Unk006ebd10Prim {
  i32 type;
  char pad4[0x14 - 4];
  u32 start;
  u32 count;
};

// FUNCTION: LEGOBATMAN 0x006ebd10
void Unk_006ebd10(Unk006ebd10Prim *p) {
  if (p != NULL && ((u8 *)g_unk029dcbf4) != NULL &&
      (FUN_006930a0() != 0 || ((u8 *)g_unk029dcbf4)[0x99] == 0xa8 ||
       ((u8 *)g_unk029dcbf4)[0x99] == 0xab) &&
      p->count != 0) {
    PCDeviceSetStreamSource(0, g_NuPrimVertexBuffer, 0, 0x18);
    switch (p->type) {
    case 16:
      if (p->count > 2) {
        PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)4, p->start, p->count / 3);
      }
      break;
    case 15:
      if (p->count > 1) {
        PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)3, p->start, p->count - 1);
      }
      break;
    case 13:
      if (p->count > 2) {
        PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)5, p->start, p->count - 2);
      }
      break;
    case 14:
      if (p->count > 1) {
        PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)2, p->start, p->count >> 1);
      }
      break;
    case 12:
      if (p->count > 2) {
        PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)4, p->start, p->count / 3);
      }
      break;
    case 18: {
      f32 size = 32.0f;
      PCDeviceSetRenderState(0x9a, *(u32 *)&size);
      PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)1, p->start, p->count);
      size = 1.0f;
      PCDeviceSetRenderState(0x9a, *(u32 *)&size);
      break;
    }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ebe80
void FUN_006ebe80(f32 a, RndrQ4 q) {
  Unk6ebe80Mat *m = (Unk6ebe80Mat *)((i32)((u8 *)g_unk029dcbf4));
  f32 *alpha = (f32 *)&q.d;
  union {
    f32 f;
    u32 u;
  } d;
  if ((m->attribs & 0xf) == 0xf) {
    *alpha = (f32)(0.5 + a * 0.5);
    d.f = g_unk009a195c - *alpha;
    u32 bits = d.u;
    bits &= 0x7fffffff;
    d.u = bits;
    if (d.f > 0.001f) {
      FUN_00692d10(0x37, &q);
      g_unk009a195c = *alpha;
    }
    if (PCDeviceStateCacheEnabled == 0 || g_unk009d6978.state_key != 0) {
      PCDeviceSetRenderState(0xce, 0);
      PCDeviceSetRenderState(0x1b, 0);
      g_unk009d6978.state_key = 0;
    }
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, 0x80);
    PCDeviceSetRenderState(0x19, 5);
    return;
  }
  if (a < 1.0f) {
    *alpha = a * *alpha;
    g_unk009a1a7c = 1;
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    u32 attribs = m->attribs;
    u32 mode = attribs & 0xf;
    if ((mode == 0 || mode == 10) &&
        (PCDeviceStateCacheEnabled == 0 || g_unk009d6978.state_key != 1)) {
      PCDeviceSetRenderState(0xce, 0);
      PCDeviceSetRenderState(0x1b, 1);
      PCDeviceSetRenderState(0xab, 1);
      PCDeviceSetRenderState(0x13, 5);
      PCDeviceSetRenderState(0x14, 6);
      g_unk009d6978.state_key = 1;
    }
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, 0);
    PCDeviceSetRenderState(0x19, 5);
  } else {
    if (!(*alpha < 1.0f) || g_rndr_29dcc5c != 1) {
      SetDepthMode((m->attribs >> 14) & 3);
      FUN_006e5bb0(m->attribs & 0xf, (m->attribs >> 23) & 0xff);
    } else {
      g_unk009a1a7c = 1;
      PCDeviceSetRenderState(7, 1);
      PCDeviceSetRenderState(0xe, 0);
      PCDeviceSetRenderState(0x17, 4);
      u32 mode = m->attribs & 0xf;
      if ((mode == 0 || mode == 10) &&
          (PCDeviceStateCacheEnabled == 0 || g_unk009d6978.state_key != 1)) {
        PCDeviceSetRenderState(0xce, 0);
        PCDeviceSetRenderState(0x1b, 1);
        PCDeviceSetRenderState(0xab, 1);
        PCDeviceSetRenderState(0x13, 5);
        PCDeviceSetRenderState(0x14, 6);
        g_unk009d6978.state_key = 1;
      }
    }
  }
  d.f = g_unk009a195c - *alpha;
  {
    u32 bits = d.u;
    bits &= 0x7fffffff;
    d.u = bits;
  }
  if (d.f > 0.001f) {
    g_unk009a195c = *alpha;
    FUN_00692d10(0x37, &q);
  }
}

void FUN_00714f20(i32 a, f32 *v);

struct RndrSizePacket {
  char pad0[8];
  i32 b8;
  i32 bc;
};

// FUNCTION: LEGOBATMAN 0x006ec180
void Unk_006ec180(f32 *p) {
  f32 a = p[0x3c / 4];
  f32 b = p[0x2c / 4];
  RndrQ4 q;
  q.a = g_unk00b109c0.f_0_3;
  q.b = g_unk00b109c0.f_4;
  q.c = g_unk00b109c0.f_8;
  q.d = g_unk00b109c0.f_c;
  FUN_006ebe80(a, q);
  NuRndrSetState006ec120((i32)b != 1);
  FUN_00714f20(((i32)((u8 *)g_unk029dcbf4)), &p[0x30 / 4]);
  p[0x3c / 4] = 1.0f;
  p[0x2c / 4] = 0.0f;
  // Exact, but this spelling is a guess: the branch with two equal arms keeps
  // this call's argument pops apart from the calls before it, then folds away.
  // The condition is borrowed from 0x006ec540.
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    FUN_00692d10(0x11, (RndrSizePacket *)p);
  } else {
    FUN_00692d10(0x11, (RndrSizePacket *)p);
  }
  p[0x3c / 4] = a;
  p[0x2c / 4] = b;
}

// FUNCTION: LEGOBATMAN 0x006ec220
void NuRndrSetFaceOnState(f32 *p) {
  f32 a = p[0x3c / 4];
  f32 b = p[0x38 / 4];
  RndrQ4 q;
  q.a = g_unk00b109c0.f_0_3;
  q.b = g_unk00b109c0.f_4;
  q.c = g_unk00b109c0.f_8;
  q.d = g_unk00b109c0.f_c;
  FUN_006ebe80(a, q);
  NuRndrSetState006ec120((int)b != 1);
  f32 v[3];
  v[0] = p[0xc / 4];
  v[1] = p[0x1c / 4];
  v[2] = p[0x2c / 4];
  FUN_00714f20(((i32)((u8 *)g_unk029dcbf4)), v);
  p[0x3c / 4] = 1.0f;
  p[0x38 / 4] = 0.0f;
  FUN_00692d70(0x11, 0, 1, (i32)p);
  p[0x3c / 4] = a;
  p[0x38 / 4] = b;
}

// FUNCTION: LEGOBATMAN 0x006ec2e0
void NuDisplayListShadowTransform(void *data) {
  f32 *m = (f32 *)data;
  f32 saved33 = m[15];
  f32 saved23 = m[11];
  m[15] = 1.0f;
  m[11] = 0.0f;
  FUN_00692d10(0x11, m);
  m[15] = saved33;
  m[11] = saved23;
}

// FUNCTION: LEGOBATMAN 0x006ec320
void NuDisplayListShadowTransformTranspose(void *data) {
  f32 *m = (f32 *)data;
  f32 saved33 = m[15];
  f32 saved32 = m[14];
  m[15] = 1.0f;
  m[14] = 0.0f;
  FUN_00692d70(0x11, 0, 1, (i32)m);
  m[15] = saved33;
  m[14] = saved32;
}

struct ShaderParamTableView;

// FUNCTION: LEGOBATMAN 0x006ec360
void NuDisplayListSkinPalette(void *arg) {
  i32 count = *(i32 *)arg;
  f32 *elements = (f32 *)((char *)arg + 4);
  ShaderParamTableView *shader = (ShaderParamTableView *)FUN_006930a0();
  if (shader != NULL) {
    if (count > 8) {
      NuErrorUnk006e40e0("");
    }
    ShaderParamSetValuesByIndex(shader, 0x18, 0, count, elements);
  }
}

// FUNCTION: LEGOBATMAN 0x006ec390
void NuDisplayListDrawFaceOn(void *arg) {
  PC_DL_FACEON_DRAW_PACKET *packet = (PC_DL_FACEON_DRAW_PACKET *)arg;
  if (packet == NULL) {
    return;
  }
  PCDeviceSetStreamSource(0, packet->vertex_buffer, 0, 32);
  PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)4, packet->first_vertex,
                        packet->primitive_count * 2u);
}

struct RndrVec5View {
  i32 w0;
  f32 w4;
  f32 w8;
  f32 wc;
  f32 w10;
};

extern i32 g_rndr_29dcc5c;

struct RndrFaceMtx {
  f32 m[16];
};

struct RndrFaceVec4 {
  f32 x, y, z, w;
};

struct RndrFaceMat {
  char pad0[0x40];
  u32 attribs;
};

// FUNCTION: LEGOBATMAN 0x006ec3c0
void NuDisplayListFaceOnTransform(void *arg) {
  RndrFaceMtx mtx = *(RndrFaceMtx *)arg;
  RndrFaceVec4 values;
  RndrFaceVec4 tint;
  f32 opacity;
  f32 *cursor = (f32 *)arg;
  values.x = mtx.m[12];
  values.y = mtx.m[13];
  values.z = mtx.m[14];
  values.w = 1.0f;
  mtx.m[12] = 0.0f;
  mtx.m[13] = 0.0f;
  mtx.m[14] = 0.0f;
  opacity = mtx.m[15];
  mtx.m[15] = 1.0f;
  NuMtxTranspose((numtx_s *)&mtx, (numtx_s *)&mtx);
  PCDeviceSetVertexShaderConstantsF(0x50, mtx.m, 4);
  cursor += 16;
  PCDeviceSetVertexShaderConstantsF(0x59, &values.x, 1);
  values.x = *cursor;
  cursor += 1;
  values.y = 1.0f;
  values.z = values.w = 0.0f;
  PCDeviceSetVertexShaderConstantsF(0x54, &values.x, 1);
  mtx = *(RndrFaceMtx *)cursor;
  NuMtxTranspose((numtx_s *)&mtx, (numtx_s *)&mtx);
  PCDeviceSetVertexShaderConstantsF(0x55, mtx.m, 4);
  *(u32 *)&tint.x = g_unk00b109c0.f_0_3;
  *(u32 *)&tint.y = g_unk00b109c0.f_4;
  *(u32 *)&tint.z = g_unk00b109c0.f_8;
  *(u32 *)&tint.w = g_unk00b109c0.f_c;
  if (opacity < 1.0f) {
    tint.w *= opacity;
    g_unk009a1a7c = 1;
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    PCDeviceSetVertexShaderConstantsF(0x28, &tint.x, 4);
  } else {
    SetDepthMode(
        (((RndrFaceMat *)((i32)((u8 *)g_unk029dcbf4)))->attribs >> 14) & 3);
    PCDeviceSetVertexShaderConstantsF(0x28, &tint.x, 4);
  }
}

void NuVec4Add(nuvec4_s *out, nuvec4_s *a, nuvec4_s *b);
i32 NuTexAnm_GetUnk009a6ea4();
i32 NuTexAnm_GetUnk009a6ea4(void);

struct Unk6ec540Lights {
  f32 v[7][4];
};

struct Unk6ec540Mat {
  char pad0[0x26c];
  u32 flags;
};

#define RNDR_MAX(a, b) ((a) > (b) ? (a) : (b))

// FUNCTION: LEGOBATMAN 0x006ec540
void FUN_006ec540(f32 *p) {
  f32 col[4];
  f32 vec[4];
  f32 *light = 0;
  FUN_006e5520((i32 *)(p + 0x10));
  FUN_006e5590((i32 *)(p + 4));
  FUN_006e5600((i32 *)(p + 0x28));
  FUN_006e5670((i32 *)(p + 0x1c));
  if ((((Unk6ec540Mat *)((i32)((u8 *)g_unk029dcbf4)))->flags & 0x1000) > 0) {
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x75, (*(Unk6ec540Lights *)&g_unk00b10a18).v[6]);
    }
  } else {
    light = (*(Unk6ec540Lights *)&g_unk00b10a18).v[3];
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x23, (*(Unk6ec540Lights *)&g_unk00b10a18).v[0]);
    } else {
      FUN_00692d10(3, (*(Unk6ec540Lights *)&g_unk00b10a18).v[0]);
      FUN_00692d10(4, (*(Unk6ec540Lights *)&g_unk00b10a18).v[1]);
      FUN_00692d10(5, (*(Unk6ec540Lights *)&g_unk00b10a18).v[2]);
      FUN_00692d10(6, (*(Unk6ec540Lights *)&g_unk00b10a18).v[3]);
      FUN_00692d10(7, (*(Unk6ec540Lights *)&g_unk00b10a18).v[4]);
      FUN_00692d10(8, (*(Unk6ec540Lights *)&g_unk00b10a18).v[5]);
    }
    f32 *extra = NuTexAnm_GetUnk009a6ea4() != 0
                     ? (*(Unk6ec540Lights *)&g_unk00b10a18).v[6]
                     : (*(Unk6ec540Lights *)&g_unk00b10a18).v[0];
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x75, extra);
    }
  }
  if (light != 0) {
    col[0] = RNDR_MAX((*(Unk6ec540Lights *)&g_unk00b10a18).v[0][0],
                      RNDR_MAX((*(Unk6ec540Lights *)&g_unk00b10a18).v[1][0],
                               (*(Unk6ec540Lights *)&g_unk00b10a18).v[2][0]));
    col[1] = RNDR_MAX((*(Unk6ec540Lights *)&g_unk00b10a18).v[0][1],
                      RNDR_MAX((*(Unk6ec540Lights *)&g_unk00b10a18).v[1][1],
                               (*(Unk6ec540Lights *)&g_unk00b10a18).v[2][1]));
    col[2] = RNDR_MAX((*(Unk6ec540Lights *)&g_unk00b10a18).v[0][2],
                      RNDR_MAX((*(Unk6ec540Lights *)&g_unk00b10a18).v[1][2],
                               (*(Unk6ec540Lights *)&g_unk00b10a18).v[2][2]));
    col[3] = 1.0f;
  } else {
    col[0] = col[1] = col[2] = col[3] = 1.0f;
  }
  p[3] = (f32)(col[0] * (f64)0.3f + col[1] * (f64)0.59f + col[2] * (f64)0.11f);
  FUN_00692d10(1, p);
  FUN_00692d10(0x48, (p + 0x34));
  if (PCDeviceHardwareVertexProcessingPC != 4 && light != 0) {
    NuVec4Add((nuvec4_s *)vec, (nuvec4_s *)light, (nuvec4_s *)(light + 4));
    NuVec4Add((nuvec4_s *)vec, (nuvec4_s *)vec, (nuvec4_s *)(light + 8));
    NuVecNorm((nuvec_s *)vec, (nuvec_s *)vec);
    FUN_00692d10(0x4b, vec);
    FUN_00692d10(0x4a, col);
  }
}

// FUNCTION: LEGOBATMAN 0x006ec7f0
void NuRndrSetVec006ec7f0(RndrVec5View *p) {
  f32 v[4];
  v[0] = p->w8;
  v[1] = p->wc;
  g_rndr_29dcc5c = p->w0;
  v[2] = p->w10;
  v[3] = p->w4;
  g_unk00b109c0.f_0_3 = *(u32 *)&v[0];
  g_unk00b109c0.f_4 = *(u32 *)&v[1];
  g_unk00b109c0.f_8 = *(u32 *)&v[2];
  g_unk00b109c0.f_c = *(u32 *)&v[3];
  FUN_00692d10(0x37, v);
}

struct RndrTexState006ec890 {
  i32 mode;
  i32 tex;
  i32 tex_ids[3];
  f32 a;
  f32 b;
  f32 c;
  f32 d;
};

// GLOBAL: LEGOBATMAN 0x02996110
RndrTexState006ec890 *g_rndr_tex_state_cur;
RndrTexState006ec890 *g_rndr_tex_state_last;


extern i32 g_unk009a18c8;

// FUNCTION: LEGOBATMAN 0x006ec850
void Unk_006ec850(const Unk_009a18cc_s *src) {
  (*(Unk_009a18cc_s *)&g_unk009a18cc) = *src;
  if (g_unk009a18c8 == 0) {
    FUN_006e5cf0(&(*(Unk_009a18cc_s *)&g_unk009a18cc).tex, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006ec880
void Unk_006ec880(i32 value) {
  g_rndr_tex_state_cur = (RndrTexState006ec890 *)value;
}

// FUNCTION: LEGOBATMAN 0x006ec890
void FUN_006ec890(void) {
  RndrTexState006ec890 *s = g_rndr_tex_state_cur;
  f32 v[4];
  if (s == 0 || s == g_rndr_tex_state_last) {
    return;
  }
  g_rndr_tex_state_last = s;
  if ((s->mode == 2 || s->mode == 4) && g_PCSettings.use_hires == 0) {
    s->mode = 3;
  }
  if (s->mode == 1 || s->mode == 3) {
    i32 stage = 0;
    if (PCDeviceHardwareVertexProcessingPC == 1) {
      stage = 1;
    }
    NUNATIVETEX *t;
    if (s->tex > 0) {
      t = NuTextureGetDimensions(s->tex);
    } else {
      t = NuTextureGetDimensions(1);
    }
    PCDeviceSetTexture(stage, t->resource);
    PCDeviceSetSamplerState(stage, 1, 1);
    PCDeviceSetSamplerState(stage, 2, 1);
    v[0] = s->a;
    v[1] = s->b;
    if (s->mode == 3) {
      v[2] = s->c;
      v[3] = s->d;
    } else {
      v[2] = 1.0f;
      v[3] = 1.0f;
    }
    FUN_00692d10(0x5f, v);
  } else if (s->mode == 2 || s->mode == 4) {
    for (i32 i = 0; i < 3; i++) {
      NUNATIVETEX *t;
      if (s->tex_ids[i] > 0) {
        t = NuTextureGetDimensions(s->tex_ids[i]);
      } else {
        t = NuTextureGetDimensions(1);
      }
      PCDeviceSetTexture(i, t->resource);
      PCDeviceSetSamplerState(i, 1, 1);
      PCDeviceSetSamplerState(i, 2, 1);
    }
    v[0] = s->a;
    v[1] = s->b;
    if (s->mode == 4) {
      v[2] = s->c;
      v[3] = s->d;
    } else {
      v[2] = 1.0f;
      v[3] = 1.0f;
    }
    FUN_00692d10(0x5f, v);
  }
}

// FUNCTION: LEGOBATMAN 0x006eca10
void RndrSetTextures006eca10(i32 *tex_ids) {
  f32 v[3];
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  for (i32 i = 0; i < 3; i++) {
    NUNATIVETEX *t;
    if (tex_ids[i] != -1) {
      t = NuTextureGetDimensions(tex_ids[i]);
    } else {
      t = NuTextureGetDimensions(1);
    }
    PCDeviceSetTexture(i, t->resource);
    PCDeviceSetSamplerState(i, 1, 1);
    PCDeviceSetSamplerState(i, 2, 1);
  }
  FUN_00692d10(0x5f, v);
}

struct RndrTexParams006eca90 {
  i32 tex_ids[3];
  f32 a;
  f32 b;
};

// FUNCTION: LEGOBATMAN 0x006eca90
void RndrSetTextures006eca90(RndrTexParams006eca90 *p) {
  f32 v[3];
  i32 i;
  for (i = 0; i < 3; i++) {
    NUNATIVETEX *t;
    if (p->tex_ids[i] != -1) {
      t = NuTextureGetDimensions(p->tex_ids[i]);
    } else {
      t = NuTextureGetDimensions(1);
    }
    PCDeviceSetTexture(i, t->resource);
    PCDeviceSetSamplerState(i, 1, 1);
    PCDeviceSetSamplerState(i, 2, 1);
  }
  v[0] = p->a;
  v[1] = -p->b;
  v[2] = 0.0f;
  FUN_00692d10(0x5f, v);
}

// FUNCTION: LEGOBATMAN 0x006ecb10
void Unk_006ecb10(void) {}

// FUNCTION: LEGOBATMAN 0x006ecb20
int Unk_ReturnOne_006ecb20(numtx_s *) { return 1; }

i32 g_rndr_size_c;
i32 g_rndr_size_8;

// FUNCTION: LEGOBATMAN 0x006ecb30
void Unk_006ecb30(void) {}

// FUNCTION: LEGOBATMAN 0x006ecb40
void NuRndrSetSize(RndrSizePacket *p) {
  FUN_00692d10(0x6b, p);
  g_rndr_size_c = p->bc;
  g_rndr_size_8 = p->b8;
}

i32 g_dwa_limit = 61184;
i32 g_dwa_count = 2048;
i32 DwaBlockCount;
i32 DwaWeightCapacity = 16384;
i32 DwaPointerCapacity = 16384;
i32 DwaBlockCapacity = 8192;
i32 DwaEnabled = 1;
i32 DwaStreamCapacity = 8192;
// GLOBAL: LEGOBATMAN 0x02973770
char DwaBlockTable[0x400];

// FUNCTION: LEGOBATMAN 0x006ecb70
void NuRndrDwaInit(void) {
  DwaWeightCapacity = 0x4000;
  DwaPointerCapacity = 0x4000;
  DwaBlockCapacity = 0x2000;
  DwaEnabled = 1;
  DwaBlockCount = 0;
  g_dwa_limit = 0xef00;
  g_dwa_count = 0x800;
  memset(DwaBlockTable, 0, sizeof(DwaBlockTable));
  DwaStreamCapacity = 0x2000;
}

void NuRndrInitGeneric(void);

struct RndrEntry28 {
  u16 v;
  char pad[0x26];
};

numtx_s g_rndr_mtx_29dcac8;
// GLOBAL: LEGOBATMAN 0x029dcac8
extern numtx_s g_rndr_mtx_29dcac8;
i32 g_rndr_29dcc70;
i32 g_rndr_29dcc74;

struct RndrV3 {
  f32 x, y, z;
};

union PC_HG_SHADOW_STATE;
// GLOBAL: LEGOBATMAN 0x00b0bb00
Unk_00b0bb00_s g_unk00b0bb00;

// FUNCTION: LEGOBATMAN 0x006ecbd0
void NuRndrStateInit006ecbd0(void) {
  g_rndr_29dcc70 = 1;
  g_rndr_29dcc74 = 1;
  NuMtxSetIdentity(&g_rndr_mtx_29dcac8);
  RndrV3 v;
  v.x = 0.0f;
  v.y = -0.75f;
  v.z = -0.75f;
  (*(RndrV3 *)&(*(PC_HG_SHADOW_STATE *)&g_unk029dcc34)) = v;
  PCShadowNearValue = 4.0f;
  PCShadowFarValue = 6.0f;
  g_rndr_299658c = 0x101010;
  for (i32 i = 0; i < 32; i++) {
    ((RndrEntry28 *)((u8 *)&g_unk00b0bb00 + 0x20))[i].v = 0;
  }
  NuRndrInitGeneric();
}

// FUNCTION: LEGOBATMAN 0x006ecc70
void Unk_006ecc70(void) {}

// GLOBAL: LEGOBATMAN 0x009a1970
extern i32 g_dwa_limit;
// GLOBAL: LEGOBATMAN 0x009a1974
extern i32 g_dwa_count;
// GLOBAL: LEGOBATMAN 0x00b06080
static void *g_dwa_pool[2048];
char g_dwa_block_pool[7506528];
// GLOBAL: LEGOBATMAN 0x029f3f70
extern i32 g_unk029f3f70;

// FUNCTION: LEGOBATMAN 0x006ecc80
i32 Unk_006ecc80(void) { return g_unk029f3f70; }

// GLOBAL: LEGOBATMAN 0x029965ac
extern u32 g_unk029965ac;
// GLOBAL: LEGOBATMAN 0x029dccb8
static i32 g_unk029dccb8;

// FUNCTION: LEGOBATMAN 0x006ecc90
void PCFogSetColour(u32 colour) {
  g_unk029965ac = colour & 0xffffff;
  PCDeviceSetRenderState(0x22, colour);
  g_unk029dccb8 = 0;
}

// FUNCTION: LEGOBATMAN 0x006eccc0
void Unk_006eccc0(u32 value) { PCDeviceSetRenderState(0x26, value); }

// FUNCTION: LEGOBATMAN 0x006eccd0
void PCFogSuppressColour(void) {
  if (g_unk029dccb8 == 0) {
    PCDeviceSetRenderState(0x22, 0);
  }
  g_unk029dccb8 = 1;
}

// FUNCTION: LEGOBATMAN 0x006eccf0
void PCFogRestoreColour(void) {
  if (g_unk029dccb8 != 0) {
    PCDeviceSetRenderState(0x22, g_unk029965ac);
    g_unk029dccb8 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006ecd20
void PCFogSetRange(f32 start, f32 end) {
  PCDeviceSetRenderState(0x24, *(u32 *)&start);
  PCDeviceSetRenderState(0x25, *(u32 *)&end);
}

// FUNCTION: LEGOBATMAN 0x006ecd40
void PCFogSetDensity(f32 density) {
  PCDeviceSetRenderState(0x26, *(u32 *)&density);
}

// GLOBAL: LEGOBATMAN 0x029dccb4
static i32 PCFogEnabled;

// FUNCTION: LEGOBATMAN 0x006ecd50
i32 PCFogSetEnabled(i32 enable) {
  i32 previous = PCFogEnabled;
  PCFogEnabled = enable != 0;
  PCDeviceSetRenderState(0x1c, PCFogEnabled);
  return previous;
}

// FUNCTION: LEGOBATMAN 0x006ecd80
i32 Unk_006ecd80(void) {
  NuErrorUnk006e40d0("");
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ecd90
void Unk_006ecd90(void) {}

// FUNCTION: LEGOBATMAN 0x006ecda0
void Unk_006ecda0(void) {}

// FUNCTION: LEGOBATMAN 0x006ecdb0
void Unk_006ecdb0(void) {}

// FUNCTION: LEGOBATMAN 0x006ecdc0
void *NuRndrAllocDWABlock(i32 count) {
  if (count == 0) {
    return NULL;
  }
  i32 size = count * 4 + 0x204;
  g_dwa_limit -= size;
  if (g_dwa_limit < 0) {
    NuErrorUnk006e40d0("");
    return NULL;
  }
  void *p = g_dwa_block_pool + g_dwa_limit * 0x208;
  memset(p, 0, size);
  return p;
}

// FUNCTION: LEGOBATMAN 0x006ece10
void **NuRndrCreateBlendShapeDWAPointers(i32 count) {
  g_dwa_count -= count;
  if (g_dwa_limit < 0) {
    NuErrorUnk006e40d0("");
    return NULL;
  }
  return &g_dwa_pool[g_dwa_count];
}

// FUNCTION: LEGOBATMAN 0x006ece40
void Unk_006ece40(void) {}

void FUN_007228d0(i32 paused);
void FUN_007233b0(i32 paused);
// GLOBAL: LEGOBATMAN 0x029dccf0
static f32 g_unk029dccf0;
extern f32 g_unk029dccf0;
// GLOBAL: LEGOBATMAN 0x009a19d4
static f32 g_unk009a19d4 = -10000.0f;
extern f32 g_unk009a19d4;
// GLOBAL: LEGOBATMAN 0x009a19d8
static f32 g_unk009a19d8 = -10000.0f;
extern f32 g_unk009a19d8;
extern u32 NuRndrFxColour;

// FUNCTION: LEGOBATMAN 0x006ece50
void Unk_006ece50(void) {}

// FUNCTION: LEGOBATMAN 0x006ece60
void Unk_006ece60(void) {}

struct RndrClearVec {
  f32 x, y, z;
};

struct RENDERER_CLEAR_RECORD {
  RndrClearVec position;
  f32 start_radius;
  f32 end_radius;
  f32 radius;
  u32 colour;
  u32 current_colour;
  i16 active;
  i16 duration;
  i16 extra_bytes;
};

// FUNCTION: LEGOBATMAN 0x006ece70
void RendererClearAdd(RndrClearVec *position, f32 start_radius, f32 end_radius,
                      i32 duration, u32 colour, i32 extra) {
  for (i32 i = 0; i < 32; i++) {
    if (((RENDERER_CLEAR_RECORD *)&g_unk00b0bb00)[i].active == 0) {
      position->y += 0.01f;
      ((RENDERER_CLEAR_RECORD *)&g_unk00b0bb00)[i].position = *position;
      ((RENDERER_CLEAR_RECORD *)&g_unk00b0bb00)[i].start_radius = start_radius;
      ((RENDERER_CLEAR_RECORD *)&g_unk00b0bb00)[i].radius = start_radius;
      ((RENDERER_CLEAR_RECORD *)&g_unk00b0bb00)[i].end_radius = end_radius;
      ((RENDERER_CLEAR_RECORD *)&g_unk00b0bb00)[i].active = duration;
      ((RENDERER_CLEAR_RECORD *)&g_unk00b0bb00)[i].duration = duration;
      ((RENDERER_CLEAR_RECORD *)&g_unk00b0bb00)[i].colour = colour;
      ((RENDERER_CLEAR_RECORD *)&g_unk00b0bb00)[i].current_colour = 0;
      ((RENDERER_CLEAR_RECORD *)&g_unk00b0bb00)[i].extra_bytes = extra * 4;
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ecf20
void Unk_006ecf20(void) {}

// FUNCTION: LEGOBATMAN 0x006ecf30
void RendererClearUpdate(i32 frames) {
  for (i32 i = 0; i < 32; i++) {
    RENDERER_CLEAR_RECORD *record =
        &((RENDERER_CLEAR_RECORD *)&g_unk00b0bb00)[i];
    if (record->active != 0) {
      record->active -= frames;
      if (record->active <= 0) {
        record->active = 0;
      } else {
        f32 t = (f32)record->active / record->duration;
        f32 fade;
        record->radius = (record->start_radius - record->end_radius) * t +
                         record->end_radius;
        if (t > 0.75f) {
          fade = (1.0f - t) * 4.0f;
        } else {
          fade = t * 1.3333334f;
        }
        record->current_colour = ((u32)((record->colour >> 24) * fade) << 24) +
                                 (record->colour & 0xffffff);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ed030
void Unk_006ed030(void) {}

// FUNCTION: LEGOBATMAN 0x006ed040
void NuRndrFxSet(f32 height, u32 colour) {
  u32 swapped = colour >> 24;
  g_unk009a19d4 = height;
  swapped = (swapped << 8) + (colour & 0xff);
  u32 green = (colour >> 8) & 0xff;
  swapped = (swapped << 8) + green;
  i32 packed = (swapped << 8) + ((colour >> 16) & 0xff);
  NuRndrFxColour = packed;
}

// GLOBAL: LEGOBATMAN 0x009a19dc
static i32 g_unk009a19dc = 1;

// FUNCTION: LEGOBATMAN 0x006ed080
void Unk_006ed080(i32 value) { g_unk009a19dc = value; }

// FUNCTION: LEGOBATMAN 0x006ed090
void NuRndrFxApplyHeight(i32 restore) {
  if (g_unk029dccf0 != 0.0f) {
    g_unk009a19d4 = g_unk029dccf0;
    NuRndrFxColour = 0xc04080c0;
  }
  if (restore) {
    g_unk009a19d4 = g_unk009a19d8;
  } else {
    g_unk009a19d8 = g_unk009a19d4;
  }
}

// FUNCTION: LEGOBATMAN 0x006ed0e0
extern "C" void NuRndrFx(i32 paused, nuvec_s *) {
  FUN_007228d0(paused);
  FUN_007233b0(paused);
  if (g_unk029dccf0 != 0.0f) {
    g_unk009a19d4 = g_unk029dccf0;
    NuRndrFxColour = 0xc04080c0;
  }
  if (paused != 0) {
    g_unk009a19d4 = g_unk009a19d8;
  } else {
    g_unk009a19d8 = g_unk009a19d4;
  }
  g_unk029f2b30.NuRndrFxClearFlags = 1;
}

// GLOBAL: LEGOBATMAN 0x029dccf4
static void *g_unk029dccf4;
// GLOBAL: LEGOBATMAN 0x029dccf8
static i32 g_unk029dccf8;
// GLOBAL: LEGOBATMAN 0x02996598
extern void *g_unk02996598;
// GLOBAL: LEGOBATMAN 0x00b09888
extern void *g_unk00b09888;
// GLOBAL: LEGOBATMAN 0x00b09890
static u8 g_unk00b09890[512];
// GLOBAL: LEGOBATMAN 0x00b09a90
static u8 g_unk00b09a90[8192];
// GLOBAL: LEGOBATMAN 0x029d1078
static u8 g_unk029d1078[512];
// GLOBAL: LEGOBATMAN 0x00b05ff0
static void *g_unk00b05ff0;
// GLOBAL: LEGOBATMAN 0x00b05ff8
static void *g_unk00b05ff8;
// GLOBAL: LEGOBATMAN 0x00b05f88
static i32 g_unk00b05f88;
// GLOBAL: LEGOBATMAN 0x029dcba8
static void *g_unk029dcba8;
// GLOBAL: LEGOBATMAN 0x029dcbcc
static f32 g_unk029dcbcc;
// GLOBAL: LEGOBATMAN 0x029dcbd0
static f32 g_unk029dcbd0;
// GLOBAL: LEGOBATMAN 0x029dcbfc
static nushaderprogram_s *g_unk029dcbfc;
// GLOBAL: LEGOBATMAN 0x029dcc00
static nushaderprogram_s *g_unk029dcc00;
// GLOBAL: LEGOBATMAN 0x029dcc04
static nushaderprogram_s *g_unk029dcc04;
// GLOBAL: LEGOBATMAN 0x029d1064
static void *g_unk029d1064;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ed150
i32 fun_005fe8b0(void *owner, i32 value) {
  if (g_unk029dccf4 != NULL) {
    NuErrorUnk006e40d0("");
  }
  g_unk029dccf4 = owner;
  g_unk02996598 = g_unk00b09a90;
  g_unk00b09888 = g_unk00b09a90;
  g_unk00b05ff0 = g_unk029d1078;
  g_unk00b05ff8 = g_unk029d1078;
  g_unk029dccf8 = value;
  g_unk00b05f88 = 0;
  g_unk029dcba8 = g_unk00b09890;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ed1b0
i32 fun_005fe910(void *owner, i32 value, void *items, void *packets) {
  if (g_unk029dccf4 != NULL) {
    NuErrorUnk006e40d0("");
  }
  g_unk029dccf4 = owner;
  g_unk029dccf8 = value;
  g_unk00b05f88 = 0;
  g_unk02996598 = items;
  g_unk00b09888 = items;
  g_unk00b05ff0 = NULL;
  g_unk00b05ff8 = NULL;
  NuErrorUnk006e40d0("");
  g_unk029dcba8 = packets;
  g_unk029d1064 = packets;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ed210
extern "C" void *NuRndrGobj(void *, numtx_s *) {
  NuErrorUnk006e40d0("");
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006ed220
void Unk_006ed220(void) {}

// FUNCTION: LEGOBATMAN 0x006ed230
void Unk_006ed230(void) {}

// FUNCTION: LEGOBATMAN 0x006ed240
void Unk_006ed240(void) { NuErrorUnk006e40e0(""); }

// FUNCTION: LEGOBATMAN 0x006ed250
i32 Unk_006ed250(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x006ed260
void FUN_006ed260(i32 a, i32 b) {
  NuRndrStreamInit(a, (VARIPTR *)b);
  NuRndrStateInit006ecbd0();
}

// FUNCTION: LEGOBATMAN 0x006ed280
i32 Unk_006ed280(void) { return 0; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ed290
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour,
                     f32 alpha) {
  NuRndrClear(clear_flags, bottom_colour, alpha);
}

struct RndrVtx2d {
  f32 x, y, z, rhw; // 0x00
  u32 colour;       // 0x10
  f32 uv[2];        // 0x14
};

// GLOBAL: LEGOBATMAN 0x029dcca0
static i32 g_unk029dcca0;

// FUNCTION: LEGOBATMAN 0x006ed2b0
void Unk_006ed2b0(i32 value) { g_unk029dcca0 = value; }

// GLOBAL: LEGOBATMAN 0x029dcc9c
static i32 g_unk029dcc9c;

// FUNCTION: LEGOBATMAN 0x006ed2c0
void Unk_006ed2c0(i32 value) { g_unk029dcc9c = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ed2d0
void NuRndrRect2dUV(f32 x, f32 y, f32 z, f32 width, f32 height, f32 u0, f32 v0,
                    f32 u1, f32 v1, u32 colour) {
  RndrVtx2d vertices[6];
  f32 right;
  f32 bottom;
  vertices[0].x = x;
  vertices[0].y = y;
  vertices[0].z = z;
  vertices[0].rhw = 1.0f;
  vertices[0].colour = colour;
  vertices[0].uv[0] = u0;
  vertices[0].uv[1] = v0;
  right = x + width;
  vertices[1].x = right;
  vertices[1].y = y;
  vertices[1].z = z;
  vertices[1].rhw = 1.0f;
  vertices[1].colour = colour;
  vertices[1].uv[0] = u1;
  vertices[1].uv[1] = v0;
  vertices[2].x = x;
  bottom = y + height;
  vertices[2].y = bottom;
  vertices[2].z = z;
  vertices[2].rhw = 1.0f;
  vertices[2].colour = colour;
  vertices[2].uv[0] = u0;
  vertices[2].uv[1] = v1;
  vertices[3].x = right;
  vertices[3].y = y;
  vertices[3].z = z;
  vertices[3].rhw = 1.0f;
  vertices[3].colour = colour;
  vertices[3].uv[0] = u1;
  vertices[3].uv[1] = v0;
  vertices[4].x = right;
  vertices[4].y = bottom;
  vertices[4].z = z;
  vertices[4].rhw = 1.0f;
  vertices[4].colour = colour;
  vertices[4].uv[0] = u1;
  vertices[4].uv[1] = v1;
  vertices[5].x = x;
  vertices[5].y = bottom;
  vertices[5].z = z;
  vertices[5].rhw = 1.0f;
  vertices[5].colour = colour;
  vertices[5].uv[0] = u0;
  vertices[5].uv[1] = v1;
  PCDeviceSetVertexDeclaration(d3dCore.screen_uv_declaration);
  PCDeviceDrawPrimitiveUPPc(4, 2, vertices, sizeof(RndrVtx2d));
}

// GLOBAL: LEGOBATMAN 0x029f19d8
NUMTX NuCameraScalingTemplate;

// FUNCTION: LEGOBATMAN 0x006ed460
i32 Unk_006ed460(void) {
  NuErrorUnk006e40d0("");
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ed470
void Unk_006ed470(void) { NuErrorUnk006e40d0(""); }

// FUNCTION: LEGOBATMAN 0x006ed480
void Unk_006ed480(void) {}

// FUNCTION: LEGOBATMAN 0x006ed490
void Unk_006ed490(void) { NuErrorUnk006e40d0(""); }

// FUNCTION: LEGOBATMAN 0x006ed4a0
void Unk_006ed4a0(void) { NuErrorUnk006e40d0(""); }

struct Unk73ab20Hier;

// FUNCTION: LEGOBATMAN 0x006ed4b0
i32 Unk_006ed4b0(Unk73ab20Hier *hier, NUMTX *world, i32 render_count,
                 i16 *render_indices, NUMTX *joints) {
  return NuHGobjRndrMtxDwa(hier, world, render_count, render_indices, joints, 0,
                           0);
}

// FUNCTION: LEGOBATMAN 0x006ed4e0
void FUN_006ed4e0(void *) { NuErrorUnk006e40e0(""); }

// FUNCTION: LEGOBATMAN 0x006ed4f0
void Unk_006ed4f0(void) { NuErrorUnk006e40d0(""); }

// FUNCTION: LEGOBATMAN 0x006ed500
void Unk_006ed500(void) {}

// FUNCTION: LEGOBATMAN 0x006ed510
void Unk_006ed510(void) {}

// FUNCTION: LEGOBATMAN 0x006ed520
void Unk_006ed520(void) {}

// FUNCTION: LEGOBATMAN 0x006ed530
void Unk_006ed530(void) {}

// FUNCTION: LEGOBATMAN 0x006ed540
void Unk_006ed540(void) {}

// FUNCTION: LEGOBATMAN 0x006ed550
void Unk_006ed550(void) {}

// FUNCTION: LEGOBATMAN 0x006ed560
void Unk_006ed560(void) {}

// FUNCTION: LEGOBATMAN 0x006ed570
extern "C" void NuLightSpotFadeSet(u32) {}

// FUNCTION: LEGOBATMAN 0x006ed580
void Unk_006ed580(void) {}

// FUNCTION: LEGOBATMAN 0x006ed590
void Unk_006ed590(void) {}

// FUNCTION: LEGOBATMAN 0x006ed5a0
void Unk_006ed5a0(void) {}

// FUNCTION: LEGOBATMAN 0x006ed5b0
i32 Unk_006ed5b0(void) { return 1; }

void FUN_0071b710(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1,
                  u32 colour, void *material, i32 z);
// GLOBAL: LEGOBATMAN 0x029dcd04
static void *g_unk029dcd04;
// GLOBAL: LEGOBATMAN 0x029dcd08
void (*g_unk029dcd08)(void);

// FUNCTION: LEGOBATMAN 0x006ed5c0
void NuRndrRectHook(i32, i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0,
                    f32 u1, f32 v1, i32 colour, i32 z) {
  FUN_0071b710(x, y, width, height, u0, v0, u1, v1, colour, g_unk029dcd04, z);
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x006ed610
i32 NuRndrRectSetMaterial(void *stream, void *material) {
  g_unk029dcd04 = material;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006ed620
void Unk_006ed620(void) {}

// FUNCTION: LEGOBATMAN 0x006ed630
void Unk_006ed630(void) {}

// FUNCTION: LEGOBATMAN 0x006ed640
i32 Unk_006ed640(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x006ed650
void Unk_006ed650(SCREENGRAB_TILE_PARAMS *, i32, f32, f32, f32) {}

// FUNCTION: LEGOBATMAN 0x006ed660
void Unk_006ed660(SCREENGRAB_TILE_PARAMS *) {}

// FUNCTION: LEGOBATMAN 0x006ed670
void Unk_ClearOut_006ed670(i32 *out) { *out = 0; }

// FUNCTION: LEGOBATMAN 0x006ed680
void Unk_006ed680(i32 *) {}

struct VpDevView {
  i32 x, y, width, height, min_z, max_z;
  f32 unk18, unk1c;
  f32 clip_min_x, clip_min_y, clip_max_x, clip_max_y;
  f32 projection_scale_x, projection_scale_y;
  f32 scissor_scale_x, scissor_scale_y;
};

struct VpRestoreViewport {
  i32 x, y;
  u32 width, height;
  i32 min_z, max_z;
};

struct VpDevViewF;
struct VpDevViewF;

struct VpDevViewF {
  i32 x, y, width, height;
  f32 f[12];
};

// GLOBAL: LEGOBATMAN 0x029edbb0
VpDevViewF vpDevice_29edbb0;
extern VpDevViewF vpDevice_29edbb0;
// GLOBAL: LEGOBATMAN 0x029de424
i32 vport_inval;
extern i32 vport_inval;
// GLOBAL: LEGOBATMAN 0x029e3ae0
vpCurrent_vars vpCurrent;

// FUNCTION: LEGOBATMAN 0x006ed690
void NuVpRestore(void) {
  VpRestoreViewport viewport;
  (*(VpDevView *)&vpCurrent) = (*(VpDevView *)&vpDevice_29edbb0);
  viewport.x = (*(VpDevView *)&vpDevice_29edbb0).x;
  viewport.y = (*(VpDevView *)&vpDevice_29edbb0).y;
  viewport.width = (*(VpDevView *)&vpDevice_29edbb0).width;
  viewport.height = (*(VpDevView *)&vpDevice_29edbb0).height;
  viewport.min_z = (*(VpDevView *)&vpDevice_29edbb0).min_z;
  viewport.max_z = (*(VpDevView *)&vpDevice_29edbb0).max_z;
  viewport.width >>= 4;
  viewport.height >>= 4;
  NuVpSubmit(&viewport);
  vport_inval = 1;
}

#define VP_MIN(a, b) ((a) < (b) ? (a) : (b))
#define VP_MAX(a, b) ((a) > (b) ? (a) : (b))

// FUNCTION: LEGOBATMAN 0x006ed710
void NuVpSetClipRect(f32 min_x, f32 min_y, f32 max_x, f32 max_y) {
  f32 left = (f32)(*(VpDevView *)&vpCurrent).x;
  f32 top;
  (*(VpDevView *)&vpCurrent).clip_min_x = VP_MIN(
      VP_MAX(min_x, left), left + (*(VpDevView *)&vpCurrent).width * 0.0625);
  top = (f32)(*(VpDevView *)&vpCurrent).y;
  (*(VpDevView *)&vpCurrent).clip_min_y = VP_MIN(
      VP_MAX(min_y, top), top + (*(VpDevView *)&vpCurrent).height * 0.0625);
  (*(VpDevView *)&vpCurrent).clip_max_x = VP_MIN(
      VP_MAX(max_x, left), left + (*(VpDevView *)&vpCurrent).width * 0.0625);
  (*(VpDevView *)&vpCurrent).clip_max_y = VP_MIN(
      VP_MAX(max_y, top), top + (*(VpDevView *)&vpCurrent).height * 0.0625);
  vport_inval = 1;
}

// FUNCTION: LEGOBATMAN 0x006ed8d0
void Unk_006ed8d0(void) { NuMtxSetIdentity(&(*(numtx_s *)&g_unk009a7220)); }

// FUNCTION: LEGOBATMAN 0x006ed8e0
void NuVpBuildScalingTemplate(void) {
  f32 width = (f32)PS2_REZ_W;
  f32 height = (f32)PS2_REZ_H;
  f32 min_z = vpCurrent.vpCurrentMinZ;
  NuCameraScalingTemplate.m00 = width * 0.5;
  NuCameraScalingTemplate.m01 = 0.0f;
  NuCameraScalingTemplate.m02 = 0.0f;
  NuCameraScalingTemplate.m03 = 0.0f;
  NuCameraScalingTemplate.m10 = 0.0f;
  NuCameraScalingTemplate.m11 = (f32)(-height * 0.5);
  NuCameraScalingTemplate.m12 = 0.0f;
  NuCameraScalingTemplate.m13 = 0.0f;
  NuCameraScalingTemplate.m20 = 0.0f;
  NuCameraScalingTemplate.m21 = 0.0f;
  NuCameraScalingTemplate.m22 = (f32)(16777215.0 - (f64)min_z);
  NuCameraScalingTemplate.m23 = 0.0f;
  NuCameraScalingTemplate.m30 = width * 0.5 + 0.0;
  NuCameraScalingTemplate.m31 = (f32)(0.0 + (f64)height * 0.5);
  NuCameraScalingTemplate.m32 = min_z;
  NuCameraScalingTemplate.m33 = 1.0f;
}

// GLOBAL: LEGOBATMAN 0x029d1278
static f32 g_unk029d1278;
// GLOBAL: LEGOBATMAN 0x00b0bab0
extern f32 g_unk00b0bab0;
// GLOBAL: LEGOBATMAN 0x00b0baf8
extern f32 g_unk00b0baf8;
// GLOBAL: LEGOBATMAN 0x00b1bf6c
extern f32 g_unk00b1bf6c;

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuVpUpdate)
// FUNCTION: LEGOBATMAN 0x006ed9a0
extern "C" void NuVpUpdate(void) {
  VpRestoreViewport viewport;
  i32 x;
  i32 y;
  i32 width;
  i32 height;
  i32 right;
  i32 bottom;
  i32 limit_x;
  i32 limit_y;
  i32 clipped_left;
  i32 clipped_top;
  f32 rounded_width;
  f32 rounded_height;
  f32 reciprocal;
  switch (vport_inval) {
  case 0: {
    return;
  }
  }

  viewport = *(VpRestoreViewport *)&(*(VpDevView *)&vpCurrent);
  clipped_left = 0;
  clipped_top = 0;
  g_unk029d1278 = 1.0f;
  g_unk00b1bf6c = 0.0f;
  g_unk00b0baf8 = 0.0f;
  g_unk00b0bab0 = 1.0f;
  height = (*(VpDevView *)&vpCurrent).height;
  width = (*(VpDevView *)&vpCurrent).width;

  x = (*(VpDevView *)&vpCurrent).x;
  y = (*(VpDevView *)&vpCurrent).y;
  limit_x = (i32)((u32)PS2_REZ_W << 4);
  limit_y = (i32)((u32)PS2_REZ_H << 4);
  right = (i32)((u32)x + (u32)width);
  bottom = (i32)((u32)y + (u32)height);
  if (right < 0 || x >= limit_x || bottom < 0 || y >= limit_y) {
    x = y = width = height = 0;
  } else {
    if (x < 0) {
      width = right;
      x = 0;
      clipped_left = 1;
    }
    if (right > limit_x) {
      width = (i32)((u32)width + (u32)limit_x - (u32)right);
    }
    if (y < 0) {
      height = bottom;
      y = 0;
      clipped_top = 1;
    }
    if (bottom > limit_y) {
      height = (i32)((u32)height + (u32)limit_y - (u32)bottom);
    }
    if (width <= 0 || height <= 0) {
      x = y = width = height = 0;
    } else {
      rounded_width = (f32)width;
      g_unk029d1278 = (f64)(*(VpDevView *)&vpCurrent).width / rounded_width;
      rounded_height = (f32)height;
      g_unk00b0bab0 = (f64)(*(VpDevView *)&vpCurrent).height / rounded_height;
      g_unk00b1bf6c =
          (f64)(i32)((u32)(*(VpDevView *)&vpCurrent).width - (u32)width) /
          rounded_width;
      g_unk00b0baf8 =
          -(f32)(i32)((u32)(*(VpDevView *)&vpCurrent).height - (u32)height) /
          rounded_height;
      if (clipped_left != 0) {
        g_unk00b1bf6c = -g_unk00b1bf6c;
      }
      if (clipped_top != 0) {
        g_unk00b0baf8 = -g_unk00b0baf8;
      }
    }
  }
  viewport.x = (u32)(x >> 4);
  viewport.y = (u32)(y >> 4);
  viewport.width = (u32)(width >> 4);
  viewport.height = (u32)(height >> 4);
  vport_inval = 0;
  NudxFw_D3DBeginCriticalSection();
  NuVpSubmit(&viewport);
  NudxFw_D3DEndCriticalSection();
  NuMtxSetIdentity(&(*(numtx_s *)&g_unk009a7220));
  NuVpBuildScalingTemplate();
  if ((*(VpDevView *)&vpCurrent).clip_min_x == 0.0f &&
      (*(VpDevView *)&vpCurrent).clip_max_x == 1.0f) {
    (*(VpDevView *)&vpCurrent).projection_scale_x = 1.0f;
    (*(VpDevView *)&vpCurrent).scissor_scale_x =
        (f64)(*(VpDevView *)&vpCurrent).width * (1.0 / 65536.0);
  } else {
    reciprocal = (f32)(1.0 / ((f64)(*(VpDevView *)&vpCurrent).clip_max_x -
                              (f64)(*(VpDevView *)&vpCurrent).clip_min_x));
    (*(VpDevView *)&vpCurrent).scissor_scale_x = reciprocal;
    (*(VpDevView *)&vpCurrent).projection_scale_x =
        (*(VpDevView *)&vpCurrent).scissor_scale_x;
  }
  if ((*(VpDevView *)&vpCurrent).clip_min_y == 0.0f &&
      (*(VpDevView *)&vpCurrent).clip_max_y == 1.0f) {
    (*(VpDevView *)&vpCurrent).projection_scale_y = 1.0f;
    (*(VpDevView *)&vpCurrent).scissor_scale_y =
        (f64)(*(VpDevView *)&vpCurrent).height * (1.0 / 65536.0);
  } else {
    reciprocal = (f32)(1.0 / ((f64)(*(VpDevView *)&vpCurrent).clip_max_y -
                              (f64)(*(VpDevView *)&vpCurrent).clip_min_y));
    (*(VpDevView *)&vpCurrent).scissor_scale_y = reciprocal;
    (*(VpDevView *)&vpCurrent).projection_scale_y =
        (*(VpDevView *)&vpCurrent).scissor_scale_y;
  }
}

struct RPV_PREFIX {
  f32 source_x, source_y, source_right, source_bottom;
  f32 dest_x, dest_y, dest_right, dest_bottom;
  f32 width_scale, height_scale, x_offset, y_offset;
  struct {
    f32 x_scale, y_scale, x_offset, y_offset;
  } projection_adjust;
};

// GLOBAL: LEGOBATMAN 0x009a1e40
i32 PS2_VREZ_W = 640;
extern i32 PS2_VREZ_W;
// GLOBAL: LEGOBATMAN 0x009a1e44
i32 PS2_VREZ_H = 224;
extern i32 PS2_VREZ_H;

// FUNCTION: LEGOBATMAN 0x006edc80
void NuVpSetRegions(f32 source_x, f32 source_y, f32 source_right,
                    f32 source_bottom, f32 dest_x, f32 dest_y, f32 dest_right,
                    f32 dest_bottom) {
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).source_x = source_x;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).source_y = source_y;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).source_right = source_right;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).source_bottom = source_bottom;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).dest_x = dest_x;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).dest_y = dest_y;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).dest_right = dest_right;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).dest_bottom = dest_bottom;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).x_offset = dest_x;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).y_offset = dest_y;
  f32 width = (f32)PS2_VREZ_W;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).width_scale =
      (dest_right - dest_x) / width;
  f32 height = (f32)PS2_VREZ_H;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).height_scale =
      (dest_bottom - dest_y) / height;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).projection_adjust.x_scale =
      width / (source_right - source_x);
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).projection_adjust.y_scale =
      height / (source_bottom - source_y);
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).projection_adjust.x_offset =
      ((width - source_right) - source_x) * 2.0f / width;
  (*(RPV_PREFIX *)&RenderPostViewportPrefix).projection_adjust.y_offset =
      ((height - source_bottom) - source_y) * -2.0f / height;
}

typedef struct debris_particle_chunk_s {
  u8 command;
  u8 pad[3];
  debris_particle_chunk_s *next;
} DEBRIS_PARTICLE_CHUNK;

struct DEBRISPARTICLE {
  struct {
    f32 x, y, z;
  } position;
  f32 start_time;
  struct {
    f32 x, y, z;
  } momentum;
  f32 inverse_lifetime;
};

struct DEBRIS_PARTICLE_FRAME { // 0x28
  struct {
    f32 x, y, z;
  } position; // 0x00
  struct {
    f32 x, y, z;
  } texture_offset; // 0x0c
  struct {
    f32 x, y, z;
  } extent;   // 0x18
  u32 colour; // 0x24
};

struct debris_part_header_s {       // 0xa4c
  u8 fields_000[16];                // 0x000
  f32 gravity;                      // 0x010
  f32 last_render_time;             // 0x014
  u8 fields_018[16];                // 0x018
  f32 texture_u0;                   // 0x028
  f32 texture_v0;                   // 0x02c
  f32 texture_u1;                   // 0x030
  f32 texture_v1;                   // 0x034
  u8 fields_038[20];                // 0x038
  DEBRIS_PARTICLE_FRAME frames[64]; // 0x04c
};

void NuSpecialConstAlpha(int enabled, f32 alpha);

// FUNCTION: LEGOBATMAN 0x006edd70
extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix,
                                    f32 alpha) {
  i32 result;
  if (handle->scene == NULL) {
    return 0;
  }
  if (alpha <= 0.0f) {
    return 0;
  }
  if (alpha < 1.0f) {
    NuSpecialConstAlpha(1, alpha);
    result = NuDisplayListRndrSpecial(handle, matrix, 0, NULL, NULL);
    NuSpecialConstAlpha(0, 0.0f);
  } else {
    result = NuDisplayListRndrSpecial(handle, matrix, 0, NULL, NULL);
  }
  return result;
}

struct Unk006eddf0 {
  i32 field00;
  u8 pad04[0x80];
  i32 field84;
};

// FUNCTION: LEGOBATMAN 0x006eddf0
i32 __fastcall Unk_006eddf0(Unk006eddf0 *object) {
  return object->field00 == 0 && object->field84 == 0;
}

struct Unk6ede20Slot {
  i32 active;
  u32 pad04;
  u32 pad08;
  u32 pad0c;
  i32 flag10;
  void *items;
  i32 count;
  u32 rest[144];
};

// GLOBAL: LEGOBATMAN 0x029dcb28
static u32 g_unk029dcb28[32];
// GLOBAL: LEGOBATMAN 0x029df988
i32 g_unk029df988;
// GLOBAL: LEGOBATMAN 0x029df988
extern i32 g_unk029df988;
// GLOBAL: LEGOBATMAN 0x029dcc12
static u8 g_unk029dcc12;
// GLOBAL: LEGOBATMAN 0x029dcc13
u8 g_NuPrim_NeedsOverbrightening;
// GLOBAL: LEGOBATMAN 0x009a2344
f32 g_unk009a2344 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a2344
extern f32 g_unk009a2344;

// FUNCTION: LEGOBATMAN 0x006ede10
f32 Unk_006ede10(void) { return g_unk009a2344; }

// FUNCTION: LEGOBATMAN 0x006ede20
void Unk_006ede20(void) {
  i32 idx;
  i32 i;
  i32 n;
  u32 *mem;
  u32 extra;

  *((u32 *)NuDisplayListStreamCursor) =
      (*((u32 *)NuDisplayListStreamCursor) + 0xf) & 0xfffffff0;
  mem = ((u32 *)NuDisplayListStreamCursor);
  extra = ((u32)g_unk029ee87c);
  idx = -1;
  for (i = 0; i != g_unk029df988; i++) {
    if (((Unk6ede20Slot *)((u8 *)g_unk029e3dc0 + 0x3c))[i].active) {
      idx = i;
      break;
    }
  }
  if (idx == -1 && g_PCSettings.dynamic_light_quality < 2) {
    idx = 0;
  }
  if (idx != -1) {
    i32 any = g_unk029e6380.nuspecial_shadow_manager_2 != 0 ||
              g_unk029e6380.f_84 != 0;
    if (any) {
      n = 0;
      for (i = 0; i != g_unk029e6380.f_84; i++) {
        i32 count = 0;
        FUN_0073a5e0((Unk73a5e0Light *)g_unk029e6380.f_4[i], (char **)mem,
                     extra, (void **)&g_unk029dcb28[n], &count);
        n += count;
      }
      if (g_unk029e6380.nuspecial_shadow_manager_2 &&
          g_PCSettings.shadows_enabled && g_PCSettings.shadow_method == 2) {
        i32 count = 0;
        FUN_0073a5e0(
            (Unk73a5e0Light *)g_unk029e6380.nuspecial_shadow_manager_2,
            (char **)mem, extra,
            (void **)&((Unk6ede20Slot *)((u8 *)g_unk029e3dc0 + 0x3c))[idx]
                .flag10,
            &count);
        if (count == 0) {
          ((Unk6ede20Slot *)((u8 *)g_unk029e3dc0 + 0x3c))[idx].flag10 = 0;
        }
      } else {
        ((Unk6ede20Slot *)((u8 *)g_unk029e3dc0 + 0x3c))[idx].flag10 = 0;
      }
      ((Unk6ede20Slot *)((u8 *)g_unk029e3dc0 + 0x3c))[idx].items =
          g_unk029dcb28;
      ((Unk6ede20Slot *)((u8 *)g_unk029e3dc0 + 0x3c))[idx].count = n;
      ((Unk6ede20Slot *)((u8 *)g_unk029e3dc0 + 0x3c))[idx].active =
          (n > 0 ||
           ((Unk6ede20Slot *)((u8 *)g_unk029e3dc0 + 0x3c))[idx].flag10 != 0)
              ? 1
              : 0;
    } else {
      ((Unk6ede20Slot *)((u8 *)g_unk029e3dc0 + 0x3c))[idx].active = 0;
    }
  }
  if (g_PCSettings.dynamic_light_quality == 1 && idx != -1 &&
      (g_unk029dcc12 = 1,
       ((Unk6ede20Slot *)((u8 *)g_unk029e3dc0 + 0x3c))[idx].count > 0)) {
    return;
  }
  g_unk029dcc12 = 0;
}

// FUNCTION: LEGOBATMAN 0x006edfd0
int Unk_ReturnZero_006edfd0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006edfe0
void Unk_006edfe0(void) {}

// GLOBAL: LEGOBATMAN 0x029dcd0c
static numtx_s *g_unk_029dcd0c;
void NuVecInvMtxRotate(NUVEC *out, NUVEC *v, NUMTX *m);
void NuVecLerp(NUVEC *out, NUVEC *left, NUVEC *right, f32 t);
f32 NuVecDot(NUVEC *a, NUVEC *b);
void NuRndrStateSetSpecularLightEx(const NUVEC *direction, const NUMTX *m,
                                   const NUVEC *intensity);

// FUNCTION: LEGOBATMAN 0x006edff0
extern "C" i32 NuRndrSetSpecularLightPS(const NUVEC *direction,
                                        const NUVEC4 *intensity) {
  static NUVEC rndrstream_specular_dir = {0.0f, 0.0f, 1.0f};
  static NUVEC4 rndrstream_specular_intensity = {1.0f, 1.0f, 1.0f, 1.0f};
  static NUVEC camvec = {0.0f, 0.0f, -1.0f};
  NUVEC view_direction;
  NUVEC half_direction;
  NUVEC light_direction;
  NUVEC eye_direction;
  NUVEC axis;
  NUMTX matrix;
  f32 horizontal;
  f32 facing;
  f32 weight;
  f32 remainder;
  if (direction != NULL) {
    rndrstream_specular_dir = *direction;
  }
  if (intensity != NULL) {
    rndrstream_specular_intensity = *intensity;
  }
  NuVecInvMtxRotate(&view_direction, &rndrstream_specular_dir,
                    &global_camera.mtx);
  NuVecLerp(&half_direction, &view_direction, &camvec, 0.5f);
  NuVecMtxRotate(&half_direction, &half_direction, &global_camera.mtx);
  NuVecNorm(&half_direction, &half_direction);
  NuVecNorm(&light_direction, &rndrstream_specular_dir);
  eye_direction.x = -global_camera.mtx.m20;
  eye_direction.y = -global_camera.mtx.m21;
  eye_direction.z = -global_camera.mtx.m22;
  facing = NuVecDot(&eye_direction, &light_direction);
  axis = half_direction;
  matrix = numtx_identity;
  horizontal = NuFsqrt(axis.x * axis.x + axis.z * axis.z);
  if (horizontal > 1.1754943508222875e-38f) {
    matrix.m00 = axis.z / horizontal;
    matrix.m10 = (axis.x * axis.y) / horizontal;
    matrix.m20 = -axis.x;
    matrix.m01 = 0.0f;
    matrix.m11 = horizontal;
    matrix.m21 = axis.y;
    matrix.m02 = axis.x / horizontal;
    matrix.m12 = (axis.z * -axis.y) / horizontal;
    matrix.m22 = axis.z;
  } else {
    matrix.m11 = matrix.m22 = 0.0f;
    matrix.m21 = axis.y;
    matrix.m12 = -axis.y;
  }
  matrix.m31 = matrix.m30 = 0.5f;
  if (facing < 0.0f) {
    weight = facing * facing;
    weight *= weight;
    weight *= weight;
    weight *= weight;
    weight *= weight;
    remainder = 1.0f - weight;
    if (matrix.m00 * light_direction.x + matrix.m10 * light_direction.y +
            matrix.m20 * light_direction.z >=
        0.0f) {
      matrix.m00 = matrix.m00 * remainder + light_direction.x * weight;
      matrix.m10 = matrix.m10 * remainder + light_direction.y * weight;
      matrix.m20 = matrix.m20 * remainder + light_direction.z * weight;
    } else {
      matrix.m00 = matrix.m00 * remainder - light_direction.x * weight;
      matrix.m10 = matrix.m10 * remainder - light_direction.y * weight;
      matrix.m20 = matrix.m20 * remainder - light_direction.z * weight;
    }
    if (matrix.m01 * light_direction.x + matrix.m11 * light_direction.y +
            matrix.m21 * light_direction.z >=
        0.0f) {
      matrix.m01 = matrix.m01 * remainder + light_direction.x * weight;
      matrix.m11 = matrix.m11 * remainder + light_direction.y * weight;
      matrix.m21 = matrix.m21 * remainder + light_direction.z * weight;
    } else {
      matrix.m01 = matrix.m01 * remainder - light_direction.x * weight;
      matrix.m11 = matrix.m11 * remainder - light_direction.y * weight;
      matrix.m21 = matrix.m21 * remainder - light_direction.z * weight;
    }
  }
  NuVecNeg(&view_direction, &view_direction);
  NuRndrStateSetSpecularLightEx(&view_direction, &matrix,
                                (NUVEC *)&rndrstream_specular_intensity);
  return 1;
}

// GLOBAL: LEGOBATMAN 0x029dcd10
static u32 NuDebrisCurrentBufferIndex;
// GLOBAL: LEGOBATMAN 0x029dcd18
static u32 NuDebrisCurrentVertexCount = 0;
struct DebrisPartHeader;

struct DebrisFrame { // 0x28
  NUVEC position;    // 0x00
  NUVEC corner2;     // 0x0c
  NUVEC corner1;     // 0x18
  u32 colour;        // 0x24
};

struct DebrisPartHeader {
  u8 pad0[0x10];
  f32 gravity;          // 0x10
  f32 last_render_time; // 0x14
  u8 pad18[0x28 - 0x18];
  f32 u0; // 0x28
  f32 v0; // 0x2c
  f32 u1; // 0x30
  f32 v1; // 0x34
  u8 pad38[0x4c - 0x38];
  DebrisFrame frames[1]; // 0x4c
};

// GLOBAL: LEGOBATMAN 0x029dcd2c
static DebrisPartHeader *NuDebrisLastHeader;
// GLOBAL: LEGOBATMAN 0x029dcd2c
extern DebrisPartHeader *NuDebrisLastHeader;
// GLOBAL: LEGOBATMAN 0x029dcd14
static i32 NuDebrisUseSystemMemory = 0;
i32 NuDebrisVertexBufferSize;
extern i32 NuDebrisVertexBufferSize;
Unk_VtObj2 *NuDebrisVertexBuffers[260];
// GLOBAL: LEGOBATMAN 0x02996158
extern Unk_VtObj2 *NuDebrisVertexBuffers[];
struct DebrisVertex;

struct DebrisVertex { // 0x18
  NUVEC position;
  u32 colour;
  f32 u;
  f32 v;
};

// GLOBAL: LEGOBATMAN 0x029dcd24
static DebrisVertex *NuDebrisVertexData;
// GLOBAL: LEGOBATMAN 0x029dcd24
extern DebrisVertex *NuDebrisVertexData;

// FUNCTION: LEGOBATMAN 0x006ee350
void FUN_006ee350(void) {
  NuDebrisUseSystemMemory = 0;
  NuDebrisCurrentBufferIndex = 0;
  NuDebrisCurrentVertexCount = 0;
  (*(i32 *)&NuDebrisLastHeader) = 0;
  NudxFw_D3DBeginCriticalSection();
  for (void **p = ((void **)&NuDebrisVertexBuffers);
       p != ((void **)&NuDebrisVertexBuffers) + 4; p++) {
    PCDeviceCreateVertexBuffer(NuDebrisVertexBufferSize, 0x208, 0, 0, p);
  }
  FUN_005314f0(
      0, NuDebrisVertexBufferSize, (i32)(i32 *)&NuDebrisVertexData, 0x2000,
      (Unk_VtObj2 *)((void **)&NuDebrisVertexBuffers)[NuDebrisUseSystemMemory]);
  NudxFw_D3DEndCriticalSection();
}

struct DebrisVertex;
struct DebrisPartHeader;

// FUNCTION: LEGOBATMAN 0x006ee3d0
void NuRndrReleaseTextures(void) {
  for (void **p = ((void **)&NuDebrisVertexBuffers);
       p != ((void **)&NuDebrisVertexBuffers) + 4; p++) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture((IDirect3DBaseTexture9 **)p);
    NudxFw_D3DEndCriticalSection();
  }
}

// GLOBAL: LEGOBATMAN 0x029dcd30
i32 NuDebrisFrameVertexCount;

// FUNCTION: LEGOBATMAN 0x006ee400
void Unk_ResetRndrState(void) {
  if (NuDebrisCurrentBufferIndex == 0 && ((i32)NuDebrisVertexData) != 0) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520((
        Unk_VtObj *)((void **)&NuDebrisVertexBuffers)[NuDebrisUseSystemMemory]);
    NudxFw_D3DEndCriticalSection();
  }
  (*(i32 *)&NuDebrisVertexData) = 0;
  NuDebrisUseSystemMemory = 0;
  NuDebrisCurrentBufferIndex = 0;
  NuDebrisCurrentVertexCount = 0;
  (*(i32 *)&NuDebrisLastHeader) = 0;
  NuDebrisFrameVertexCount = 0;
}

unsigned int NuDebrisSystemBuffers[8];
extern unsigned int NuDebrisSystemBuffers[8];

// FUNCTION: LEGOBATMAN 0x006ee460
i32 FUN_006ee460(void) {
  i32 flag = NuDebrisCurrentBufferIndex;
  u32 idx;
  if (flag == 0 && ((i32)NuDebrisVertexData) != 0) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520((
        Unk_VtObj *)((void **)&NuDebrisVertexBuffers)[NuDebrisUseSystemMemory]);
    NudxFw_D3DEndCriticalSection();
    flag = NuDebrisCurrentBufferIndex;
  }
  if (flag != 0) {
    idx = NuDebrisUseSystemMemory + 1;
    if (idx >= 8) {
      NuErrorUnk006e40d0("");
      return 0;
    }
    idx &= 7;
  } else {
    idx = NuDebrisUseSystemMemory + 1;
    if (idx >= 4) {
      flag = 1;
      idx = 0;
      NuDebrisCurrentBufferIndex = flag;
    } else {
      idx &= 3;
    }
  }
  NuDebrisUseSystemMemory = idx;
  NuDebrisCurrentVertexCount = 0;
  if (flag != 0) {
    (*(i32 *)&NuDebrisVertexData) = NuDebrisSystemBuffers[idx];
    return 1;
  }
  NudxFw_D3DBeginCriticalSection();
  FUN_005314f0(
      0, NuDebrisVertexBufferSize, (i32)(i32 *)&NuDebrisVertexData, 0x2000,
      (Unk_VtObj2 *)((void **)&NuDebrisVertexBuffers)[NuDebrisUseSystemMemory]);
  NudxFw_D3DEndCriticalSection();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006ee540
void Unk_SetGlobal_006ee540(i32 value) { (*(i32 *)&g_unk_029dcd0c) = value; }

struct PC_DL_DEBRIS_DRAW_PACKET {
  u8 buffer_index;
  i32 use_system_buffer;
  u32 first_vertex;
  u32 vertex_count;
};

// FUNCTION: LEGOBATMAN 0x006ee550
void NuDisplayListDrawDebris(void *arg) {
  PC_DL_DEBRIS_DRAW_PACKET *packet = (PC_DL_DEBRIS_DRAW_PACKET *)arg;
  if (packet->vertex_count == 0) {
    return;
  }
  if (packet->use_system_buffer != 0) {
    const void *vertices = (u8 *)NuDebrisSystemBuffers[packet->buffer_index] +
                           packet->first_vertex * 24;
    PCDeviceDrawPrimitiveUPPc(4, packet->vertex_count / 3u, vertices, 24);
  } else {
    PCDeviceSetStreamSource(
        0, (void *)((void **)&NuDebrisVertexBuffers)[packet->buffer_index], 0,
        24);
    PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)4, packet->first_vertex,
                          packet->vertex_count / 3u);
  }
}

// FUNCTION: LEGOBATMAN 0x006ee5c0
DEBRIS_PARTICLE_CHUNK *CreateDmaParticleSet(void *memory, i32 *size) {
  u8 *cursor = (u8 *)memory;
  u8 *start = cursor;
  DEBRIS_PARTICLE_CHUNK *chunk = (DEBRIS_PARTICLE_CHUNK *)cursor;
  DEBRISPARTICLE *particle;
  i32 i;
  chunk->command = 0x52;
  chunk->next = NULL;
  cursor += 0x10;
  ((u32 *)cursor)[1] = 0;
  ((u32 *)cursor)[2] = 0;
  ((u32 *)cursor)[3] = 0;
  ((u32 *)cursor)[4] = 0;
  cursor += 0x10;
  for (i = 0; i < 32; ++i) {
    particle = (DEBRISPARTICLE *)cursor;
    particle->position.x = 1.0f;
    particle->position.y = 2.0f;
    particle->position.z = 3.0f;
    particle->momentum.x = 4.0f;
    particle->momentum.y = 5.0f;
    particle->momentum.z = 6.0f;
    particle->start_time = -1.0f;
    particle->inverse_lifetime = 128.0f;
    cursor += sizeof(DEBRISPARTICLE);
  }
  *(u32 *)cursor = 0;
  cursor += sizeof(u32);
  *size = cursor - start;
  return (DEBRIS_PARTICLE_CHUNK *)start;
}

// FUNCTION: LEGOBATMAN 0x006ee670
DEBRIS_PARTICLE_CHUNK *CreateDmaParticleSetGlass(void *memory, i32 *size) {
  return CreateDmaParticleSet(memory, size);
}

// FUNCTION: LEGOBATMAN 0x006ee680
// from saga-pc nu2api/nu3d_pc_includes.cpp
debris_part_header_s *CreateDmaPartEffectList(void *memory, i32 *size) {
  u8 *cursor = (u8 *)(((u32)memory + 0xf) & ~0xf);
  u8 *start = cursor;
  debris_part_header_s *header = (debris_part_header_s *)cursor;
  cursor = (u8 *)&header->frames[64];
  *size = cursor - start;
  return (debris_part_header_s *)start;
}

// FUNCTION: LEGOBATMAN 0x006ee6a0
// from saga-pc nu2api/nu3d_pc_includes.cpp
void LinkDmaParticalSets(DEBRIS_PARTICLE_CHUNK **chunks, i32 count) {
  DEBRIS_PARTICLE_CHUNK *chunk = chunks[count - 1];
  i32 i;
  chunk->command = 0x52;
  chunk->next = NULL;
  for (i = count - 2; i >= 0; --i) {
    chunk = chunks[i];
    chunk->command = 0x4e;
    chunk->next = chunks[i + 1];
  }
}

// GLOBAL: LEGOBATMAN 0x029edc78
NUVEC NuRndrDebBase;
extern NUVEC NuRndrDebBase;
// GLOBAL: LEGOBATMAN 0x029f1aa0
NUVEC NuRndrDebRange;
extern NUVEC NuRndrDebRange;

// FUNCTION: LEGOBATMAN 0x006ee6e0
void NuRndrParticleSetRepeat(NUVEC *position) {
  NUVEC repeat;
  repeat.x = (position->x - NuRndrDebBase.x) / NuRndrDebRange.x;
  repeat.y = (position->y - NuRndrDebBase.y) / NuRndrDebRange.y;
  repeat.z = (position->z - NuRndrDebBase.z) / NuRndrDebRange.z;
  repeat.x -= (f32)((i32)(repeat.x + 65536.0) - 65536);
  repeat.y -= (f32)((i32)(repeat.y + 65536.0) - 65536);
  repeat.z -= (f32)((i32)(repeat.z + 65536.0) - 65536);
  position->x = NuRndrDebBase.x + repeat.x * NuRndrDebRange.x;
  position->y = NuRndrDebBase.y + repeat.y * NuRndrDebRange.y;
  position->z = NuRndrDebBase.z + repeat.z * NuRndrDebRange.z;
}

struct PC_PARTICLE_SHAPE_KEY {
  NUVEC position;
  NUVEC texture_offset;
  NUVEC extent;
  u32 unk24;
};

struct PC_PARTICLE_SHAPE {
  char unk00[0x10];
  f32 gravity;
  char unk14[0x38];
  PC_PARTICLE_SHAPE_KEY keys[64];
};

struct PC_PARTICLE_LAUNCH {
  NUVEC position;
  f32 start_time;
  NUVEC velocity;
  f32 key_rate;
};

struct DebrisPlane {
  f32 x, y, z, w;
};

// GLOBAL: LEGOBATMAN 0x00b097c8
static NUMTX NuRndr_DebrisMtx;
// GLOBAL: LEGOBATMAN 0x00b097c8
extern NUMTX NuRndr_DebrisMtx;
// GLOBAL: LEGOBATMAN 0x00b111d8
Unk_00b111d8_s g_unk00b111d8;

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuRndrParticleDraw)
// FUNCTION: LEGOBATMAN 0x006ee7d0
void NuRndrParticleDraw(i32 unused0, PC_PARTICLE_SHAPE *shape,
                        PC_PARTICLE_LAUNCH *launches, f32 time, NUMTX *matrix,
                        i32 unused1, f32 plane_limit, i32 type) {
  PC_PARTICLE_LAUNCH *launch = &launches[1];
  PC_PARTICLE_SHAPE_KEY *frames = shape->keys;
  i32 count = 32;
  for (i32 i = 0; i != count; i++, ++launch) {
    f32 age = time - launch->start_time;
    u32 key = (u32)(age * launch->key_rate);
    if (key < 0x3f) {
      f32 blend = age * launch->key_rate - key;
      PC_PARTICLE_SHAPE_KEY *first = &frames[key];
      NUVEC position;
      NUVEC rotated;
      position.x = launch->velocity.x * age + launch->position.x;
      position.y = launch->velocity.y * age + launch->position.y +
                   shape->gravity * age * age * 0.945f;
      position.z = launch->velocity.z * age + launch->position.z;
      rotated.x = matrix->m00 * position.x + matrix->m10 * position.y +
                  matrix->m20 * position.z;
      rotated.y = matrix->m01 * position.x + matrix->m11 * position.y +
                  matrix->m21 * position.z;
      rotated.z = matrix->m02 * position.x + matrix->m12 * position.y +
                  matrix->m22 * position.z;
      NuRndr_DebrisMtx.m30 = matrix->m30 + rotated.x;
      NuRndr_DebrisMtx.m31 = matrix->m31 + rotated.y;
      NuRndr_DebrisMtx.m32 = matrix->m32 + rotated.z;
      if (type == 6 || type == 7) {
        NuRndrParticleSetRepeat((NUVEC *)&NuRndr_DebrisMtx.m30);
      }
      f32 distance = (*(DebrisPlane *)&g_unk00b111d8).y * NuRndr_DebrisMtx.m31 +
                     (*(DebrisPlane *)&g_unk00b111d8).x * NuRndr_DebrisMtx.m30 +
                     (*(DebrisPlane *)&g_unk00b111d8).z * NuRndr_DebrisMtx.m32 +
                     (*(DebrisPlane *)&g_unk00b111d8).w;
      if (distance < plane_limit) {
        continue;
      }
      NUVEC offset;
      NUVEC extent;
      NUVEC texture_offset;
      offset.x =
          first[1].position.x * blend + first->position.x * (1.0f - blend);
      offset.y =
          first[1].position.y * blend + first->position.y * (1.0f - blend);
      offset.z =
          first[1].position.z * blend + first->position.z * (1.0f - blend);
      extent.x = first[1].extent.x * blend + first->extent.x * (1.0f - blend);
      extent.y = first[1].extent.y * blend + first->extent.y * (1.0f - blend);
      extent.z = first[1].extent.z * blend + first->extent.z * (1.0f - blend);
      texture_offset.x = first[1].texture_offset.x * blend +
                         first->texture_offset.x * (1.0f - blend);
      texture_offset.y = first[1].texture_offset.y * blend +
                         first->texture_offset.y * (1.0f - blend);
      texture_offset.z = first[1].texture_offset.z * blend +
                         first->texture_offset.z * (1.0f - blend);
      NuVecMtxTransform(&offset, &offset, &NuRndr_DebrisMtx);
      NuVecMtxTransform(&extent, &extent, &NuRndr_DebrisMtx);
      NuVecMtxTransform(&texture_offset, &texture_offset, &NuRndr_DebrisMtx);
    }
  }
}

struct DEBRIS_KEY {
  f32 time;
  f32 value;
};

struct DEBRIS_COLOUR_KEY {
  f32 time;
  u8 red, green, blue, pad;
};

typedef struct debris_info_s {
  u8 fields_000[0xa0];
  f32 gravity;                       // 0x0a0
  u8 fields_0a4[0xb0 - 0xa4];        // 0x0a4
  f32 jib_x_frequency;               // 0x0b0
  f32 jib_x_amplitude;               // 0x0b4
  f32 jib_y_frequency;               // 0x0b8
  f32 jib_y_amplitude;               // 0x0bc
  DEBRIS_COLOUR_KEY colour_keys[8];  // 0x0c0
  DEBRIS_KEY alpha_keys[8];          // 0x100
  u8 fields_140[0x150 - 0x140];      // 0x140
  DEBRIS_KEY height_keys[8];         // 0x150
  DEBRIS_KEY width_keys[8];          // 0x190
  u8 fields_1d0[0x1d8 - 0x1d0];      // 0x1d0
  DEBRIS_KEY rotation_keys[8];       // 0x1d8
  u8 fields_218[0x298 - 0x218];      // 0x218
  f32 texture_u0;                    // 0x298
  f32 texture_v0;                    // 0x29c
  f32 texture_u1;                    // 0x2a0
  f32 texture_v1;                    // 0x2a4
  debris_part_header_s *native_data; // 0x2a8
} DEBRIS_INFO;

// GLOBAL: LEGOBATMAN 0x00a28cac
extern debris_part_header_s **DmaDebTypes;
// GLOBAL: LEGOBATMAN 0x0095ded8
extern i32 EDPP_MAX_DMADEBTYPES;
// GLOBAL: LEGOBATMAN 0x009eaeec
extern i32 freeDmaDebType;

// from saga-pc nu2api/nu3d_pc_includes.cpp (GenericDebinfoDmaTypeUpdate)
// FUNCTION: LEGOBATMAN 0x006eea60
void FUN_006eea60(DEBRIS_INFO *effect) {
  if (effect->native_data == NULL) {
    if (freeDmaDebType >= EDPP_MAX_DMADEBTYPES) {
      NuErrorUnk006e40e0("");
      return;
    }
    effect->native_data = DmaDebTypes[freeDmaDebType++];
  }

  debris_part_header_s *header = effect->native_data;
  header->gravity = effect->gravity;
  header->texture_u0 =
      (f32)((u32)effect->texture_u0 & 0x1ff) * (f64)(1.0f / 255.0f);
  header->texture_v0 =
      (f32)((u32)effect->texture_v0 & 0x1ff) * (f64)(1.0f / 255.0f);
  header->texture_u1 =
      (f32)((u32)effect->texture_u1 & 0x1ff) * (f64)(1.0f / 255.0f);
  header->texture_v1 =
      (f32)((u32)effect->texture_v1 & 0x1ff) * (f64)(1.0f / 255.0f);

  f32 width;
  f32 height;
  f32 rotation;
  f32 alpha;
  f32 red;
  f32 green;
  f32 blue;
  f32 time;
  f32 duration;
  f32 elapsed;
  f32 wave_x;
  f32 wave_y;
  f32 position_x;
  f32 position_y;
  f32 texture_x;
  f32 texture_y;
  f32 edge_x;
  f32 edge_y;
  i32 i;
  for (i32 frame_index = 0; frame_index < 64; ++frame_index) {
    rotation = height = width = 0.0f;
    red = green = blue = alpha = 0.0f;
    time = (f32)frame_index / 64.0f;
    for (i = 0; i < 7; ++i) {
      if (effect->height_keys[i].time <= time &&
          time <= effect->height_keys[i + 1].time) {
        duration =
            effect->height_keys[i + 1].time - effect->height_keys[i].time;
        elapsed = time - effect->height_keys[i].time;
        if (elapsed == 0.0f) {
          height = effect->height_keys[i].value;
        } else {
          height =
              effect->height_keys[i].value + (effect->height_keys[i + 1].value -
                                              effect->height_keys[i].value) *
                                                 (elapsed / duration);
        }
        break;
      }
    }
    for (i = 0; i < 7; ++i) {
      if (effect->width_keys[i].time <= time &&
          time <= effect->width_keys[i + 1].time) {
        duration = effect->width_keys[i + 1].time - effect->width_keys[i].time;
        elapsed = time - effect->width_keys[i].time;
        if (elapsed == 0.0f) {
          width = effect->width_keys[i].value;
        } else {
          width =
              effect->width_keys[i].value +
              (effect->width_keys[i + 1].value - effect->width_keys[i].value) *
                  (elapsed / duration);
        }
        break;
      }
    }
    for (i = 0; i < 7; ++i) {
      if (effect->rotation_keys[i].time <= time &&
          time <= effect->rotation_keys[i + 1].time) {
        duration =
            effect->rotation_keys[i + 1].time - effect->rotation_keys[i].time;
        elapsed = time - effect->rotation_keys[i].time;
        if (elapsed == 0.0f) {
          rotation = effect->rotation_keys[i].value;
        } else {
          rotation = effect->rotation_keys[i].value +
                     (effect->rotation_keys[i + 1].value -
                      effect->rotation_keys[i].value) *
                         (elapsed / duration);
        }
        break;
      }
    }
    wave_x = NuSinApprox((i32)(effect->jib_x_frequency * time * 65536.0)) *
             effect->jib_x_amplitude;
    wave_y = NuSinApprox((i32)(effect->jib_y_frequency * time * 65536.0)) *
             effect->jib_y_amplitude;
    DEBRIS_PARTICLE_FRAME *frame = &effect->native_data->frames[frame_index];
    rotation -= 16384.0;
    f32 cosine = NuSinApprox((i32)rotation + 0x4000);
    f64 width_cosine = (width * 0.25) * cosine;
    f32 sine = NuSinApprox((i32)rotation);
    position_x = wave_x - ((height * 0.25) * sine + width_cosine);
    position_y = (width * 0.25) * sine - (height * 0.25) * cosine + wave_y;
    texture_x = width_cosine - (height * 0.25) * sine + wave_x;
    texture_y = wave_y - ((width * 0.25) * sine + (height * 0.25) * cosine);
    edge_x = (height * 0.5) * sine;
    edge_y = (height * 0.5) * cosine;
    frame->position.x = texture_x * (1.0 / 2048.0);
    frame->position.y = texture_y * (1.0 / 2048.0);
    frame->position.z = 0.0f;
    frame->texture_offset.x = position_x * (1.0 / 2048.0);
    frame->texture_offset.y = position_y * (1.0 / 2048.0);
    frame->texture_offset.z = 0.0f;
    frame->extent.x = (position_x + edge_x) * (1.0 / 2048.0);
    frame->extent.y = (position_y + edge_y) * (1.0 / 2048.0);
    frame->extent.z = 0.0f;
    for (i = 0; i < 7; ++i) {
      if (effect->colour_keys[i].time <= time &&
          time <= effect->colour_keys[i + 1].time) {
        duration =
            effect->colour_keys[i + 1].time - effect->colour_keys[i].time;
        elapsed = time - effect->colour_keys[i].time;
        if (elapsed == 0.0f) {
          red = effect->colour_keys[i].red;
          green = effect->colour_keys[i].green;
          blue = effect->colour_keys[i].blue;
        } else {
          red = effect->colour_keys[i].red +
                (effect->colour_keys[i + 1].red - effect->colour_keys[i].red) *
                    (elapsed / duration);
          green =
              effect->colour_keys[i].green + (effect->colour_keys[i + 1].green -
                                              effect->colour_keys[i].green) *
                                                 (elapsed / duration);
          blue =
              effect->colour_keys[i].blue +
              (effect->colour_keys[i + 1].blue - effect->colour_keys[i].blue) *
                  (elapsed / duration);
        }
        break;
      }
    }
    for (i = 0; i < 7; ++i) {
      if (effect->alpha_keys[i].time <= time &&
          time <= effect->alpha_keys[i + 1].time) {
        duration = effect->alpha_keys[i + 1].time - effect->alpha_keys[i].time;
        elapsed = time - effect->alpha_keys[i].time;
        alpha = elapsed == 0.0f ? effect->alpha_keys[i].value
                                : effect->alpha_keys[i].value +
                                      (effect->alpha_keys[i + 1].value -
                                       effect->alpha_keys[i].value) *
                                          (elapsed / duration);
        break;
      }
    }
    alpha += alpha;
    alpha = alpha < 255.0 ? alpha : 255.0f;
    frame->colour =
        ((((u32)alpha << 8 | (u32)red) << 8 | (u32)green) << 8) | (u32)blue;
  }
}

NUPRIMVTX *g_NuPrimVertexBufferPtr;
extern void *g_NuPrimVertexBuffer;
// GLOBAL: LEGOBATMAN 0x029dcd34
NUPRIMVTX **g_NuPrim_StreamBufferPtr;
// GLOBAL: LEGOBATMAN 0x029dcd54
i32 g_unk029dcd54;

// FUNCTION: LEGOBATMAN 0x006ef190
void Unk_006ef190(void) {
  if (g_NuPrimVertexBufferPtr == 0) {
    g_unk029dcd54 = 0;
    NudxFw_D3DBeginCriticalSection();
    FUN_005314f0(0, 0, (i32)&g_NuPrimVertexBufferPtr, 0x2000,
                 (Unk_VtObj2 *)g_NuPrimVertexBuffer);
    NudxFw_D3DEndCriticalSection();
    g_NuPrim_StreamBufferPtr = &g_NuPrimVertexBufferPtr;
  }
}

// FUNCTION: LEGOBATMAN 0x006ef1e0
void Unk_006ef1e0(void) {
  if (g_NuPrimVertexBufferPtr != 0) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520((Unk_VtObj *)g_NuPrimVertexBuffer);
    NudxFw_D3DEndCriticalSection();
    g_NuPrimVertexBufferPtr = 0;
  }
}

struct DLCtx71ff40;
struct DLMtl71ff40;
void FUN_0071ff40(DLCtx71ff40 *ctx, DLMtl71ff40 *mtl);
struct PartList_s;


struct PrimPacket { // 0x38
  u32 primitive_type;
  u8 pad4[0x14 - 4];
  u32 buffer_offset; // 0x14
  i32 vertex_count;  // 0x18
  u8 pad1c[0x24 - 0x1c];
  void *vertex_buffer; // 0x24
  u8 pad28[0x38 - 0x28];
};

// GLOBAL: LEGOBATMAN 0x029d1040
extern NUPRIMVTX *g_NuPrimVertexBufferPtr;
// GLOBAL: LEGOBATMAN 0x029edb64
numtl_s *g_unk029edb64;
// GLOBAL: LEGOBATMAN 0x029de420
numtl_s *g_unk029de420;
// GLOBAL: LEGOBATMAN 0x029dcc13
extern u8 g_NuPrim_NeedsOverbrightening;
// GLOBAL: LEGOBATMAN 0x029dcd38
i32 g_NuPrim_VertexCount;
// GLOBAL: LEGOBATMAN 0x029dcd3c
static i32 *g_unk029dcd3c = 0;
// GLOBAL: LEGOBATMAN 0x029dcd40
i32 NuPrimCSPos;
// GLOBAL: LEGOBATMAN 0x009a1a2c
static u32 g_unk009a1a2c = 10000;
// GLOBAL: LEGOBATMAN 0x009a1e48
i32 g_unk009a1e48 = 4096;
// GLOBAL: LEGOBATMAN 0x009a1e4c
i32 g_unk009a1e4c = 4096;

struct NULGTVERTEX {
  f32 x, y, z;
  u32 colour;
  f32 u, v;
};

union NUPRIM_SBP {
  NULGTVERTEX *vertex_ptr;
  u32 addr;
  void *void_ptr;
};

f32 NuPrimXScale = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a1a74
f32 NuPrimYScale = 1.0f;
f32 NuPrimXBias;
// GLOBAL: LEGOBATMAN 0x029dcd48
f32 NuPrimYBias;

// 0x006ef210 to 0x006ef800 are here, not with their neighbours in
// nu3d_pc_includes.cpp: they share the two statics above with the
// functions below (one unit in the original).
// FUNCTION: LEGOBATMAN 0x006ef210
void NuPrimFlushCount(void) {
  *g_unk029dcd3c = g_NuPrim_VertexCount;
  (*(u32 *)&g_unk029dcd54) += g_NuPrim_VertexCount;
  g_NuPrim_VertexCount = 0;
}

// FUNCTION: LEGOBATMAN 0x006ef240
void NuPrimFlushCount2(void) {
  *g_unk029dcd3c = g_NuPrim_VertexCount;
  (*(u32 *)&g_unk029dcd54) += g_NuPrim_VertexCount;
  g_NuPrim_VertexCount = 0;
}

// FUNCTION: LEGOBATMAN 0x006ef270
// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z) {
  (*g_NuPrim_StreamBufferPtr)->x = NuPrimXScale * x + NuPrimXBias;
  (*g_NuPrim_StreamBufferPtr)->y = NuPrimYScale * y + NuPrimYBias;
  (*g_NuPrim_StreamBufferPtr)->z = z;
  (*g_NuPrim_StreamBufferPtr)++;
  g_NuPrim_VertexCount++;

  if (g_unk009a1a2c == 0x10 && (g_NuPrim_VertexCount & 1) == 0) {
    /* Expand the two sprite corners just written into two triangles. */
    NUPRIMVTX *next = *g_NuPrim_StreamBufferPtr;
    *g_NuPrim_StreamBufferPtr = next + 4;
    g_NuPrim_VertexCount += 4;
    next[0] = next[-1];
    next[1] = next[-1];
    next[2].x = next[-2].x;
    next[2].y = next[-1].y;
    next[2].z = next[-1].z;
    next[2].colour = next[-1].colour;
    next[2].u = next[-2].u;
    next[2].v = next[-1].v;
    next[-1].x = next[0].x;
    next[-1].y = next[-2].y;
    next[-1].z = next[-2].z;
    next[-1].colour = next[-2].colour;
    next[-1].u = next[0].u;
    next[-1].v = next[-2].v;
    next[3] = next[-2];
  }
}

u32 g_unk029dcd4c;
u32 g_unk009a1a78 = 0x80000;
u32 g_unk029dcd50;

// FUNCTION: LEGOBATMAN 0x006ef3a0
void NuRndrRoundDownTo24(u32 *, i32) {
  u32 q = g_unk009a1a78 / 24;
  g_unk029dcd50 = q;
  g_unk029dcd4c = q * 24;
}

// FUNCTION: LEGOBATMAN 0x006ef3d0
void FUN_006ef3d0(i32 mode) {
  NuPrimCoordSystemStack[NuPrimCSPos] = mode;
  switch (mode) {
  case 0:
    NuPrimXScale = 0.003125f;
    NuPrimYScale = -0.008928571827709675f;
    NuPrimXBias = -1.0f;
    NuPrimYBias = 1.0f;
    break;
  case 1:
    NuPrimYScale = NuPrimXScale = 1.0f;
    NuPrimYBias = NuPrimXBias = 0.0f;
    break;
  case 2:
    NuPrimXScale = 2.0f;
    NuPrimYScale = -2.0f;
    NuPrimXBias = -1.0f;
    NuPrimYBias = 1.0f;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x006ef450
void NuRndrReleaseVertexBuffer(void) {
  if (g_NuPrimVertexBufferPtr != 0) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520((Unk_VtObj *)g_NuPrimVertexBuffer);
    NudxFw_D3DEndCriticalSection();
    g_NuPrimVertexBufferPtr = 0;
  }
  PCDeviceReleaseTexture((IDirect3DBaseTexture9 **)&g_NuPrimVertexBuffer);
}

// FUNCTION: LEGOBATMAN 0x006ef490
void FUN_006ef490(void) {
  PCDeviceCreateVertexBuffer(g_unk029dcd4c, 0x208, 0, 0, &g_NuPrimVertexBuffer);
}

u8 NuPortalVisibilityBits[632];

// FUNCTION: LEGOBATMAN 0x006ef4b0
extern "C" void Initialise_PS(void *state) {
  ((NUGSCN_s *)state)->visibility.portal_bits = NuPortalVisibilityBits;
}

struct PFR_ROOM {
  i16 *indices;
  char pad4[8];
  i16 count;
};

struct PFR_INST {
  char pad0[0x44];
  u32 flags;
  char pad48[8];
};

struct PFR_SCN {
  char pad0[0x20];
  PFR_INST *instances;
  char pad24[0xec];
  void *display_list;
};

extern u8 NuPortalVisibilityBits[];

// FUNCTION: LEGOBATMAN 0x006ef4c0
void PortalFlagRoomVisible(PFR_ROOM *room, PFR_SCN *scene) {
  i32 i;
  if (scene->display_list != NULL) {
    for (i = 0; i < room->count; ++i) {
      i32 index = room->indices[i];
      NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
    }
  } else {
    for (i = 0; i < room->count; ++i) {
      scene->instances[room->indices[i]].flags |= 4;
    }
  }
}

struct SAIV_SCN {
  char pad0[0x1c];
  i32 num_instances;
  PFR_INST *instances;
  char pad24[0xec];
  void *display_list;
};

// FUNCTION: LEGOBATMAN 0x006ef540
void SetAllInstancesVisible(SAIV_SCN *scene) {
  i32 i;
  if (scene->display_list != NULL) {
    memset(NuPortalVisibilityBits, 255, 0x271);
  } else {
    for (i = 0; i < scene->num_instances; ++i) {
      scene->instances[i].flags |= 4;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006ef590
void SetAllInstancesHidden(SAIV_SCN *scene) {
  i32 i;
  if (scene->display_list != NULL) {
    memset(NuPortalVisibilityBits, 0, 0x271);
  } else {
    for (i = 0; i < scene->num_instances; ++i) {
      scene->instances[i].flags &= ~4U;
    }
  }
}

struct NUPORTALSPHERE {
  char pad0[0x10];
};

typedef struct NUGSCNROOM_s { // size 0x18
  i16 *instance_indices;      // 0x00
  NUPLANE *planes;            // 0x04
  i16 *portal_indices;        // 0x08
  i16 instance_count;         // 0x0c
} NUGSCNROOM;

typedef struct NUPORTAL_FRUSTUM {
  f32 transposed_planes[32]; // 0x00
  NUPLANE *planes;           // 0x80
  char pad84[0x9c - 0x84];
  i16 plane_count; // 0x9c
} NUPORTAL_FRUSTUM;

struct PortalBox {
  f32 center[4];
  f32 extent[4];
};

struct PortalDisplayList {
  char pad0[0x48];
  u8 *visibility_flags; // 0x48
  char pad4c[0x74 - 0x4c];
  u32 render_flags; // 0x74
  char pad78[0x88 - 0x78];
  u8 *portal_visibility_overrides; // 0x88
};

struct PortalScene {
  char pad0[0xf8];
  NUPORTALSPHERE *portal_spheres; // 0xf8
  PortalBox *portal_boxes;        // 0xfc
  char pad100[0x110 - 0x100];
  PortalDisplayList *display_list; // 0x110
};

struct Unk718ba0Obj;
i32 FUN_00718ba0(f32 *center, f32 *extent, Unk718ba0Obj *frustum);
i32 clipTestSphere(NUPORTALSPHERE *sphere, NUPORTAL_FRUSTUM *frustum);

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006ef5e0
void FUN_006ef5e0(PortalScene *scene, NUGSCNROOM *room,
                  NUPORTAL_FRUSTUM *frustum) {
  PortalDisplayList *display = scene->display_list;
  i16 i;
  if (display != NULL && (display->render_flags & 0x4000) != 0) {
    for (i = 0; i < room->instance_count; ++i) {
      u32 index = (u32)(i32)room->instance_indices[i];
      if (((NuPortalVisibilityBits[index >> 3] >> (index & 7)) & 1) == 0) {
        if (((scene->display_list->portal_visibility_overrides[index >> 3] >>
              (index & 7)) &
             1) != 0) {
          NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
        } else if ((scene->display_list->visibility_flags[index] & 1) != 0) {
          if ((scene->display_list->visibility_flags[index] & 8) != 0) {
            NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
          } else if (FUN_00718ba0(scene->portal_boxes[index].center,
                                  scene->portal_boxes[index].extent,
                                  (Unk718ba0Obj *)frustum) != 0) {
            NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
          }
        }
      }
    }
  } else {
    for (i = 0; i < room->instance_count; ++i) {
      u32 index = (u32)(i32)room->instance_indices[i];
      u32 byte_index = index >> 3;
      u32 bit = index & 7;
      u8 bits = NuPortalVisibilityBits[byte_index];
      if (((bits >> bit) & 1) != 0) {
        continue;
      }
      display = scene->display_list;
      if (((display->portal_visibility_overrides[byte_index] >> bit) & 1) !=
          0) {
        NuPortalVisibilityBits[byte_index] = bits | (u8)(1 << bit);
        continue;
      }
      if ((display->visibility_flags[index] & 8) != 0) {
        NuPortalVisibilityBits[byte_index] = bits | (u8)(1 << bit);
        continue;
      }
      switch (clipTestSphere(&scene->portal_spheres[index], frustum)) {
      case 1:
        NuPortalVisibilityBits[byte_index] |= (u8)(1 << bit);
        break;
      case 2:
        if (clipTestBox((NUVEC *)scene->portal_boxes[index].center,
                        (NUVEC *)scene->portal_boxes[index].extent,
                        (nuplane_s *)frustum->planes,
                        frustum->plane_count) != 0) {
          NuPortalVisibilityBits[byte_index] |= (u8)(1 << bit);
        }
        break;
      }
    }
  }
}

typedef struct numtl_s NUMTL;

// FUNCTION: LEGOBATMAN 0x006ef800
extern "C" void NuMtlCreatePS(NUMTL *mtl, i32 is_3d) {
  NuShaderMtlDescInit(&mtl->shader);
  if (mtl->tex_id > 0) {
    mtl->shader.tids[0] = mtl->tex_id;
    if (mtl->shader.texture_unit_count <= 0) {
      mtl->shader.texture_unit_count = 1;
    }
    if ((mtl->shader.vertex_format & 0x3800) <= 0) {
      mtl->shader.vertex_format =
          (mtl->shader.vertex_format & 0xffffcfff) | 0x800;
    }
  } else {
    u32 colour = static_cast<u8>(mtl->diffuse_b * 255.0) | 0xffffff00;
    colour = (colour << 8) | static_cast<u8>(mtl->diffuse_g * 255.0);
    colour = (colour << 8) | static_cast<u8>(mtl->diffuse_r * 255.0);
    mtl->shader.diffuse_colours[0] = colour;
  }
  if (is_3d == 0) {
    mtl->shader.vertex_format |= 0x40000;
  }
}

// FUNCTION: LEGOBATMAN 0x006ef910
extern "C" void NuMtlUpdatePS(NUMTL *mtl) {
  if (mtl->tex_id > 0) {
    if (mtl->shader.texture_unit_count <= 0) {
      mtl->shader.texture_unit_count = 1;
    }
    if (mtl->shader.tex_units <= 0) {
      mtl->shader.tex_units = 1;
    }
  }
  if ((mtl->attribs.word2 & 0x800000) && mtl->display_list == 0) {
    mtl->shader.is_2d = 1;
  }
  if (mtl->shader.shader_id > 0) {
    NuShaderManagerReleaseShader(
        (Unk00693010Shader *)Unk_006930b0(mtl->shader.shader_id));
  }
  if (mtl->shader.shader_variant_id > 0) {
    NuShaderManagerReleaseShader(
        (Unk00693010Shader *)Unk_006930b0(mtl->shader.shader_variant_id));
  }
  if (mtl->shader.flags1bc & 0x2000) {
    mtl->attribs.word &= 0xffff3fff;
  }
  if ((mtl->attribs.word2 & 0x800000) && mtl->display_list == 0) {
    mtl->shader.shader_id =
        *(i16 *)NuShaderManagerRetrieveShader(&mtl->shader, mtl);
  } else {
    i16 *a = (i16 *)NuShaderManagerRetrieveShaderVariant(
        &mtl->shader, mtl, d3dCore.FUN_0052bac0());
    i16 *b = (i16 *)NuShaderManagerRetrieveShaderVariant(
        &mtl->shader, mtl, d3dCore.FUN_0052bae0());
    mtl->shader.shader_id = *a;
    mtl->shader.shader_variant_id = *b;
  }
  mtl->unk2bc = FUN_007a46d0((i32)mtl->shader.vertex_format, 0);
}

void NuMtlAnimateShaderMtlTextures(f32 frame_time);
extern f32 FrameMaterialAnimationSpeed;

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006efa40
void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v) {
  mtl->shader.animation_offsets[layer][0] = u;
  mtl->shader.animation_offsets[layer][1] = v;
}

// GLOBAL: LEGOBATMAN 0x029de340
f32 FrameShaderMaterialAnimationTime;
extern f32 FrameShaderMaterialAnimationTime;
// GLOBAL: LEGOBATMAN 0x009a21c0
i32 FrameShaderMaterialFirstCall = 1;
extern i32 FrameShaderMaterialFirstCall;

struct UnkAnimGScene {
  char pad[0x158];
  i32 shader_texture_animation_enabled;
};

struct UnkAnimDisplay {
  char pad[0x4c];
  i32 material_count;
  NUMTL **display_materials;
  char pad2[0x24];
  UnkAnimGScene *gscene;
};

struct UnkAnimSceneList {
  i32 count;
  UnkAnimDisplay *scenes[1];
};

// FUNCTION: LEGOBATMAN 0x006efa60
void NuMtlSetShaderDesc(NUMTL *mtl, NUMTLSHADER *src) {
  mtl->shader = *src;
  f64 k = 255.0;
  f64 r = mtl->shader.diffuse_colours[0] & 0xff;
  f64 g = (mtl->shader.diffuse_colours[0] >> 8) & 0xff;
  f64 b = (mtl->shader.diffuse_colours[0] >> 16) & 0xff;
  mtl->diffuse_r = (f32)(r / k);
  mtl->diffuse_g = (f32)(g / k);
  mtl->diffuse_b = (f32)(b / k);
}

// FUNCTION: LEGOBATMAN 0x006efac0
void NuMtlAnimateShaderMtlTextures(f32 frame_time) {
  i32 i;
  FrameShaderMaterialAnimationTime += frame_time;
  if (FrameShaderMaterialFirstCall != 0) {
    for (i = 0; i < (*(UnkAnimSceneList *)&g_unk029f4018).count; ++i) {
      UnkAnimDisplay *scene = (*(UnkAnimSceneList *)&g_unk029f4018).scenes[i];
      if (scene->gscene->shader_texture_animation_enabled != 0) {
        i32 j;
        for (j = 0; j < scene->material_count; ++j) {
          NUMTL *material = scene->display_materials[j];
          i32 layer;
          for (layer = 0; layer < 4; ++layer) {
            material->shader.animation_offsets[layer][0] = 0.0f;
            material->shader.animation_offsets[layer][1] = 0.0f;
          }
        }
      }
    }
    FrameShaderMaterialFirstCall = 0;
  }
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006efb50
void NuMtlAnimate(f32 frame_time) {
  NuDisplayListAnimateMtls(frame_time * FrameMaterialAnimationSpeed);
  NuMtlAnimateShaderMtlTextures(frame_time);
}

struct PS {
  u32 d[9];
};

struct MtlView {
  union {
    u16 flags;
    struct {
      i16 in_use : 1;
      i16 flag_02 : 1;
      i16 flag_04 : 1;
      i16 flag_08 : 1;
      i16 sort_layer : 8;
    };
  };
  u16 unknown_002;
  PS print_stream;
  u32 r28, r2c;
  MtlView *next;
  u32 r34, r38;
  void *display_list;
  char pad[0x2c4 - 0x40];
};

struct Unk006efb80Obj {
  char pad0[0x3c];
  i32 f3c;
  u32 f40;
  char pad44[0x74 - 0x44];
  i16 f74;
  char pad76[0x80 - 0x76];
  f32 f80;
  f32 f84;
  f32 f88;
  f32 f8c;
  char pad90[0x99 - 0x90];
  u8 f99;
  char pad9a[0xb8 - 0x9a];
  i32 fb8;
  i32 fbc;
  i32 fc0;
  char padc4[0xe8 - 0xc4];
  i32 fe8;
  char padec[0x1f0 - 0xec];
  u32 f1f0;
  i16 f1f4;
  char pad1f6[0x268 - 0x1f6];
  u32 f268;
  u32 f26c;
  u32 f270;
  char pad274[0x2bc - 0x274];
  i32 f2bc;
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006efb80
i32 Unk006efb80Obj::Get() {
  if (f74 != 0)
    return f74;
  return fb8;
}

extern i32 g_unk_depth_mode;

static void FUN_006e5b20(i32 mode) {
  g_unk_depth_mode = mode;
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

// GLOBAL: LEGOBATMAN 0x009a21c4
u32 g_unk009a21c4[4] = {0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000};
extern u32 g_unk009a21c4[4];
// GLOBAL: LEGOBATMAN 0x029dcd9c
i32 g_unk029dcd9c;
extern i32 g_unk029dcd9c;
extern f32 g_unk009a195c;

struct Unk006efba0Mtl {
  char pad0[0x40];
  u32 attribs;
  char pad44[0x1f0 - 0x44];
  u32 f1f0;
};

// FUNCTION: LEGOBATMAN 0x006efba0
void FUN_006efba0(Unk006efba0Mtl *m) {
  FUN_006e5b20((m->attribs >> 14) & 3);
  if (m->f1f0 & 0x100000) {
    PCDeviceSetRenderState(0xf, 1);
    PCDeviceSetRenderState(0x18, 2);
    PCDeviceSetRenderState(0x19, 5);
  } else {
    switch ((m->attribs >> 20) & 7) {
    case 5: {
      PCDeviceSetRenderState(0xf, 1);
      u32 a = ((m->attribs >> 23) & 0xff) * 2;
      if (a >= 0xff) {
        a = 0xff;
      }
      PCDeviceSetRenderState(0x18, a);
      PCDeviceSetRenderState(0x19, 7);
      break;
    }
    case 0:
    case 1:
      PCDeviceSetRenderState(0xf, 0);
      break;
    default:
      PCDeviceSetRenderState(0xf, 1);
      PCDeviceSetRenderState(0x18, 0);
      PCDeviceSetRenderState(0x19, 5);
      break;
    }
  }
  u32 flags = m->attribs;
  FUN_006e5bb0(flags & 0xf, (flags >> 23) & 0xff);
  switch ((m->attribs >> 12) & 3) {
  case 2:
    PCDeviceSetRenderState(0x16, 1);
    break;
  case 1:
    if (g_unk029dcd9c != 0) {
      PCDeviceSetRenderState(0x16, 3);
    } else {
      PCDeviceSetRenderState(0x16, 2);
    }
    break;
  case 0:
    if (g_unk029dcd9c != 0) {
      PCDeviceSetRenderState(0x16, 2);
    } else {
      PCDeviceSetRenderState(0x16, 3);
    }
    break;
  }
  g_unk00b109c0.f_0_2[0] = g_unk009a21c4[0];
  g_unk00b109c0.f_0_2[1] = g_unk009a21c4[1];
  g_unk00b109c0.f_0_2[2] = g_unk009a21c4[2];
  g_unk00b109c0.f_0_2[3] = g_unk009a21c4[3];
  FUN_00692d10(0x37, g_unk009a21c4);
  g_unk009a195c = -1.0f;
}

struct Unk006efcf0Obj {
  u8 pad0[0x40];
  u8 f40; // 0x40
  u8 pad41[0x9c - 0x41];
  u32 f9c; // 0x9c
  u8 pada0[0x130 - 0xa0];
  f32 f130; // 0x130
  u8 pad134[0x1b4 - 0x134];
  f32 f1b4; // 0x1b4
  u8 pad1b8[0x1f4 - 0x1b8];
  i16 f1f4; // 0x1f4
  u8 pad1f6[0x26e - 0x1f6];
  u8 f26e; // 0x26e
  u8 pad26f;
  u32 f270; // 0x270
};

struct Unk006efcf0Mtl {
  u8 pad[0x5ac];
  i32 b0 : 1;
  i32 b1 : 1;
  i32 b2 : 1;
  i32 b3 : 1;
  i32 b4 : 1;
  i32 b5 : 1;
};

// FUNCTION: LEGOBATMAN 0x006efcf0
void FUN_006efcf0(Unk006efcf0Obj *obj) {
  Unk006efcf0Mtl *mtl = (Unk006efcf0Mtl *)Unk_006930b0(obj->f1f4);
  char a = (obj->f9c & 0xffffff) != 0;

  if ((obj->f270 & 0x2000) != 0) {
    d3dCore.FUN_0052bb00(1, 1, 0);
    d3dCore.FUN_0052bb00(1, 1, 1);
    d3dCore.FUN_0052bb00(1, 1, 3);
    d3dCore.FUN_0052bb00(1, 1, 4);
  } else if ((obj->f40 & 0xf) == 0) {
    d3dCore.FUN_0052bb00(a, 0, 0);
    d3dCore.FUN_0052bb00(!mtl->b1, 0, 1);
    d3dCore.FUN_0052bb00(!mtl->b3, !mtl->b3, 3);
    d3dCore.FUN_0052bb00(mtl->b5 != 0, mtl->b5 != 0, 4);
  } else if ((obj->f26e & 1) != 0) {
    d3dCore.FUN_0052bb00(a, 1, 0);
    d3dCore.FUN_0052bb00(1, 0, 1);
    d3dCore.FUN_0052bb00(1, 1, 3);
    d3dCore.FUN_0052bb00(1, 1, 4);
  } else {
    d3dCore.FUN_0052bb00(a, 1, 0);
    d3dCore.FUN_0052bb00(!mtl->b1, 0, 1);
    d3dCore.FUN_0052bb00(!mtl->b3, 1, 3);
    d3dCore.FUN_0052bb00(mtl->b5 != 0, 1, 4);
  }
  if (g_PCSettings.use_hires != 0) {
    u32 f = obj->f270;
    if ((f & 0x100000) != 0) {
      PCDeviceSetRenderState(0x34, 0);
      return;
    }
    i32 v = (i32)(obj->f130 / 100.0 * 15.0 + 0.5);
    u32 lvl = 0;
    if (v > 0xf) {
      v = 0xf;
    }
    lvl |= v;
    if (obj->f1b4 > 0.0f) {
      if (obj->f1b4 > 0.6666667f) {
        lvl |= 0x30;
      } else if (obj->f1b4 > 1.0f / 3.0f) {
        lvl |= 0x20;
      } else {
        lvl |= 0x10;
      }
    }
    u32 y = (f >> 0x16) & 1;
    if (y != 0) {
      lvl |= 0x40;
    }
    if ((f & 0x100) != 0) {
      lvl |= 0x80;
    }
    if ((obj->f40 & 0xf) != 0 && y == 0) {
      PCDeviceSetRenderState(0x34, 0);
      return;
    }
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(0x38, 8);
    PCDeviceSetRenderState(0x37, 3);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x39, lvl);
    PCDeviceSetRenderState(0x3a, -1);
    PCDeviceSetRenderState(0x3b, -1);
  } else {
    PCDeviceSetRenderState(0x34, 0);
    if ((obj->f270 & 0x100) != 0) {
      d3dCore.FUN_0052bb00(0, 0, 0);
    } else {
      d3dCore.FUN_0052bb00(0, 1, 0);
    }
  }
}

struct Unk006effa0Dev {
  char pad0[0x40];
  u32 f40; // 0x40
  char pad44[0x270 - 0x44];
  u32 f270; // 0x270
};

// GLOBAL: LEGOBATMAN 0x009a1e20
char g_unk009a1e20[16] = {0, 0, -128, 63, 0, 0, -128, 63,
                          0, 0, -128, 63, 0, 0, -128, 63};
// GLOBAL: LEGOBATMAN 0x009a1e20
extern char g_unk009a1e20[];
// GLOBAL: LEGOBATMAN 0x009a1e30
static char g_unk009a1e30[16] = {0, 0, -128, 63, 0, 0, -128, -65,
                                 0, 0, -128, 63, 0, 0, -128, 63};

// FUNCTION: LEGOBATMAN 0x006effa0
void FUN_006effa0(i32 *p) {
  g_unk029dcd9c = *p;
  Unk006effa0Dev *dev = ((Unk006effa0Dev *)g_unk029dcbf4);
  if (dev != NULL) {
    switch ((dev->f40 >> 12) & 3) {
    case 0:
      if (g_unk029dcd9c) {
        PCDeviceSetRenderState(0x16, 2);
      } else {
        PCDeviceSetRenderState(0x16, 3);
      }
      break;
    case 1:
      if (!g_unk029dcd9c) {
        PCDeviceSetRenderState(0x16, 2);
      } else {
        PCDeviceSetRenderState(0x16, 3);
      }
      break;
    }
    if (g_PCSettings.use_hires && !g_unk029dcd9c && !(dev->f270 & 0x100000) &&
        (!(dev->f40 & 0xf) || (dev->f270 & 0x400000))) {
      PCDeviceSetRenderState(0x34, 1);
    } else {
      PCDeviceSetRenderState(0x34, 0);
    }
    FUN_00692d10(0x49, g_unk029dcd9c == 1 ? g_unk009a1e30 : g_unk009a1e20);
  }
}

// FUNCTION: LEGOBATMAN 0x006f0050
void fun_00601630(MtlView *material, MtlView *source) {
  u16 in_use = material->in_use;
  u16 flag_02 = material->flag_02;
  u16 flag_04 = material->flag_04;
  u16 flag_08 = material->flag_08;
  u16 sort_layer = material->sort_layer;
  u16 unknown_002 = material->unknown_002;
  PS print_stream = material->print_stream;
  u32 r28 = material->r28;
  u32 r2c = material->r2c;
  MtlView *next = material->next;
  u32 r34 = material->r34;
  u32 r38 = material->r38;
  void *display_list = material->display_list;
  *material = *source;
  material->in_use = in_use;
  material->flag_02 = flag_02;
  material->flag_04 = flag_04;
  material->flag_08 = flag_08;
  material->sort_layer = sort_layer;
  material->unknown_002 = unknown_002;
  material->print_stream = print_stream;
  material->r28 = r28;
  material->r2c = r2c;
  material->next = next;
  material->r34 = r34;
  material->r38 = r38;
  material->display_list = display_list;
}

// FUNCTION: LEGOBATMAN 0x006f0190
void Unk_006f0190(void) {}

// FUNCTION: LEGOBATMAN 0x006f01a0
void Unk_006f01a0(void) {}

// FUNCTION: LEGOBATMAN 0x006f01b0
void Unk_006f01b0(void) {}

// FUNCTION: LEGOBATMAN 0x006f01c0
void Unk_006f01c0(void) {}

// FUNCTION: LEGOBATMAN 0x006f01d0
void Unk_006f01d0(void) {}

// FUNCTION: LEGOBATMAN 0x006f01e0
void Unk_006f01e0(NUMTL *, i32) {}

// The fog part of the render state that starts at render_state.global_id.
struct RenderStateFogView {
  i32 global_id; // 0x00
  u8 pad04[0x0e - 4];
  u16 fog_id; // 0x0e
  u8 pad10[0x240 - 0x10];
  i32 fog_packet;    // 0x240
  i32 fog_enabled;   // 0x244
  f32 fog_near;      // 0x248
  f32 fog_far;       // 0x24c
  i32 fog_colour;    // 0x250
  f32 fog_density;   // 0x254
  f32 fog_value_258; // 0x258
  f32 fog_value_25c; // 0x25c
};

static inline void NuRndrStateSetFogEnabled(i32 enabled) {
  (*(RenderStateFogView *)&render_state.global_id).fog_enabled = enabled;
  ++(*(RenderStateFogView *)&render_state.global_id).global_id;
  ++(*(RenderStateFogView *)&render_state.global_id).fog_id;
  (*(RenderStateFogView *)&render_state.global_id).fog_packet = 0;
}

// FUNCTION: LEGOBATMAN 0x006f01f0
void Unk_006f01f0(void) {}

// FUNCTION: LEGOBATMAN 0x006f0200
void Unk_006f0200(void) {}

// FUNCTION: LEGOBATMAN 0x006f0210
void Unk_006f0210(void) {}

// FUNCTION: LEGOBATMAN 0x006f0220
void FUN_006f0220(f32 a, f32 b, i32 c, i32 d, i32 e, i32 f, f32 g, f32 h,
                  f32 i) {
  NuRndrStateSetFogEnabled(1);
  NuRndrStateSetFogState(a, b, c, g, h, i);
}

NUMTL *PCStartupMaterial1;
NUMTL *PCStartupMaterial2;

// FUNCTION: LEGOBATMAN 0x006f02a0
void Unk_006f02a0(void) {}

// FUNCTION: LEGOBATMAN 0x006f02b0
void Unk_006f02b0(void) {}

// FUNCTION: LEGOBATMAN 0x006f02c0
void Unk_006f02c0(void) {}

// GLOBAL: LEGOBATMAN 0x00b097c0
static f32 g_unk00b097c0;
// GLOBAL: LEGOBATMAN 0x02995e4c
extern f32 g_unk02995e4c;

// FUNCTION: LEGOBATMAN 0x006f02d0
void Unk_006f02d0(f32 a, f32 b) {
  g_unk00b097c0 = a;
  g_unk02995e4c = b;
}

// GLOBAL: LEGOBATMAN 0x029dcdbc
i32 g_unk029dcdbc;
// GLOBAL: LEGOBATMAN 0x029dcdbc
extern i32 g_unk029dcdbc;
// GLOBAL: LEGOBATMAN 0x029dcdb8
i32 g_unk029dcdb8;
// GLOBAL: LEGOBATMAN 0x029dcdb8
extern i32 g_unk029dcdb8;

// FUNCTION: LEGOBATMAN 0x006f02f0
void Unk_006f02f0(void) {
  g_unk029dcdbc = 0;
  g_unk029dcdb8 = 0;
}

// FUNCTION: LEGOBATMAN 0x006f0300
void NuRndrInitStartupMaterials(void) {
  PCStartupMaterial1 = NuMtlCreate(1);
  PCStartupMaterial1->diffuse_b = PCStartupMaterial1->diffuse_g =
      PCStartupMaterial1->diffuse_r = 1.0f;
  PCStartupMaterial1->attribs.word =
      (PCStartupMaterial1->attribs.word & ~0x1000u) | 0x2000u;
  PCStartupMaterial1->attribs.word =
      (PCStartupMaterial1->attribs.word & ~0x8000u) | 0x4000u;
  PCStartupMaterial1->opacity = 0.999f;
  PCStartupMaterial1->attribs.word =
      (PCStartupMaterial1->attribs.word & 0xfffffff1u) | 1u;
  PCStartupMaterial1->attribs.word2 =
      (PCStartupMaterial1->attribs.word2 & ~2u) | 1u;
  PCStartupMaterial1->attribs.word =
      (PCStartupMaterial1->attribs.word & ~0x200u) | 0x100u;
  PCStartupMaterial1->attribs.word =
      (PCStartupMaterial1->attribs.word & ~0x800u) | 0x400u;
  PCStartupMaterial1->attribs.word =
      (PCStartupMaterial1->attribs.word & ~0x10000u) | 0x20000u;
  PCStartupMaterial1->tex_id = 0;
  PCStartupMaterial1->sort_priority = 0x100;
  NuMtlUpdate(PCStartupMaterial1);

  PCStartupMaterial2 = NuMtlCreate(1);
  PCStartupMaterial2->diffuse_b = PCStartupMaterial2->diffuse_g =
      PCStartupMaterial2->diffuse_r = 1.0f;
  PCStartupMaterial2->attribs.word =
      (PCStartupMaterial2->attribs.word & ~0x1000u) | 0x2000u;
  PCStartupMaterial2->attribs.word =
      (PCStartupMaterial2->attribs.word & ~0x8000u) | 0x4000u;
  PCStartupMaterial2->opacity = 0.999f;
  PCStartupMaterial2->attribs.word =
      (PCStartupMaterial2->attribs.word & 0xfffffff2u) | 2u;
  PCStartupMaterial2->attribs.word2 =
      (PCStartupMaterial2->attribs.word2 & ~2u) | 1u;
  PCStartupMaterial2->attribs.word =
      (PCStartupMaterial2->attribs.word & ~0x200u) | 0x100u;
  PCStartupMaterial2->attribs.word =
      (PCStartupMaterial2->attribs.word & ~0x800u) | 0x400u;
  PCStartupMaterial2->attribs.word =
      (PCStartupMaterial2->attribs.word & ~0x10000u) | 0x20000u;
  PCStartupMaterial2->tex_id = 0;
  PCStartupMaterial2->sort_priority = 0x100;
  NuMtlUpdate(PCStartupMaterial2);
}

// FUNCTION: LEGOBATMAN 0x006f04e0
i32 Unk_006f04e0(i32, i32) { return 0; }

static inline nueffecttex_s *NuEffectTexAlloc() {
  for (i32 i = 0; i != 32; i++) {
    if (!g_unk0299656c[i]) {
      g_unk0299656c[i] = 1;
      return &g_unk00b10ad8[i];
    }
  }
  NuErrorUnk006e40d0("");
  return 0;
}

struct NUGSCN_s *PCRegisteredNativeScenes[100];

struct Unk006f0bb0Item {
  char pad0[0x74];
  i32 f74;
  i32 f78;
  i32 f7c;
};

struct Unk006f0bb0Obj {
  char pad0[4];
  u32 count;
  Unk006f0bb0Item **items;
};

// FUNCTION: LEGOBATMAN 0x006f04f0
void FUN_006f04f0(NUGSCN_s *scene) { NuGScnRndr(scene); }

// GLOBAL: LEGOBATMAN 0x029dcdd8
u8 *g_unk029dcdd8;
// Scene upload buffer (nugscn_dlist.cpp): start / cursor / end of the
// temporary read buffer.
// GLOBAL: LEGOBATMAN 0x029dcdd8
extern u8 *g_unk029dcdd8;
// GLOBAL: LEGOBATMAN 0x029dcddc
u8 *g_unk029dcddc;
// GLOBAL: LEGOBATMAN 0x029dcddc
extern u8 *g_unk029dcddc;
// GLOBAL: LEGOBATMAN 0x029dcde0
u8 *g_unk029dcde0;
// GLOBAL: LEGOBATMAN 0x029dcde0
extern u8 *g_unk029dcde0;
// GLOBAL: LEGOBATMAN 0x009a1e70
i32 g_unk009a1e70 = 0x2800000;
// GLOBAL: LEGOBATMAN 0x00b109a8
Unk_00b109a8_s g_unk00b109a8;
struct Unk6f0520Buf;
struct Unk6f0520Buf;
struct Unk6f0520BufVtbl;
struct Unk6f0520BufVtbl;

struct Unk6f0520Buf {
  Unk6f0520BufVtbl *vtbl;
};

struct Unk6f0520BufVtbl {
  void *pad0[11];
  i32(__stdcall *Lock)(Unk6f0520Buf *self, u32 offset, u32 size, void **data,
                       u32 flags);
  i32(__stdcall *Unlock)(Unk6f0520Buf *self);
};

struct Unk6f0520Entry {
  u8 pad0[0x2c];
  u32 flags; // 0x2c
  u8 pad30[0x44 - 0x30];
  u32 size; // 0x44
};

struct Unk6f0520Scene {
  u8 pad0[4];
  u32 count;              // 0x04
  Unk6f0520Entry **items; // 0x08
};

struct Unk6f0520Hdr {
  i32 width;
  u32 words[4];
  u32 size; // 0x14
};

struct Unk6e6920Info;
struct Unk6e6920Tex;
void FUN_006e6920(Unk6e6920Info *info, Unk6e6920Tex *tex, u32 size,
                  IDirect3DTexture9 **out);

// FUNCTION: LEGOBATMAN 0x006f0500
void Unk_006f0500(void) {}

// FUNCTION: LEGOBATMAN 0x006f0510
void Unk_006f0510(void) {}

// Table counts and pointers of the scene being uploaded, cleared as one block.
struct SceneVideoResources {
  u16 vertex_buffer_count;
  void **vertex_buffers; // 0x04
  u16 index_buffer_count;
  void **index_buffers; // 0x0c
  u16 texture_count;
  void **textures; // 0x14
};

// FUNCTION: LEGOBATMAN 0x006f0520
i32 FUN_006f0520(VARIPTR *cursor, VARIPTR end, i32 file, void *a4,
                 Unk6f0520Scene *scene) {
  i32 section_size;
  i32 bytes_read;
  u32 i;
  u8 *data;
  i32 total_size;
  section_size = 0;
  // Exact, but this spelling is a guess: the last error path (the index data
  // does not fit) jumps back to a block up here. Written in place like the
  // other six, the merged error tail ends up in the middle of the function
  // instead of at its end.
  if (false) {
  fail:
    NuErrorUnk006e40c0("", a4);
    return -1;
  }
  if (g_unk029dcdd8 == 0) {
    g_unk029dcdd8 =
        (u8 *)NuMemAllocFn(g_unk009a1e70,
                           "c:\\tt\\legobatman1_clean\\batman_"
                           "resub2\\nu2api\\nu3d\\pc\\nugscn_dlist.cpp",
                           0x49);
    g_unk029dcde0 = g_unk029dcdd8 + g_unk009a1e70;
  }
  g_unk029dcddc = g_unk029dcdd8;
  memset(&(*(SceneVideoResources *)&g_unk00b109a8), 0,
         sizeof((*(SceneVideoResources *)&g_unk00b109a8)));
  bytes_read = NuFileRead(file, &section_size, 4);
  if (scene != 0) {
    (*(SceneVideoResources *)&g_unk00b109a8).texture_count = (u16)scene->count;
    (*(SceneVideoResources *)&g_unk00b109a8).textures = (void **)g_unk029dcddc;
    g_unk029dcddc += scene->count * 4;
    memset((*(SceneVideoResources *)&g_unk00b109a8).textures, 0,
           scene->count * 4);
    for (i = 0; i != scene->count; i++) {
      Unk6f0520Entry *entry = scene->items[i];
      data = g_unk029dcddc;
      g_unk029dcddc += entry->size;
      bytes_read += NuFileRead(file, data, entry->size);
      if (entry->flags & 8) {
        (*(SceneVideoResources *)&g_unk00b109a8).textures[i] = 0;
        NudxFw_D3DBeginCriticalSection();
        PCDeviceUnk005313f0(
            data, entry->size,
            (IDirect3DCubeTexture9 **)&(*(SceneVideoResources *)&g_unk00b109a8)
                .textures[i]);
        NudxFw_D3DEndCriticalSection();
        i += 5;
      } else {
        (*(SceneVideoResources *)&g_unk00b109a8).textures[i] = 0;
        FUN_006e6920(
            (Unk6e6920Info *)entry, (Unk6e6920Tex *)data, entry->size,
            (IDirect3DTexture9 **)&(*(SceneVideoResources *)&g_unk00b109a8)
                .textures[i]);
      }
      g_unk029dcddc -= entry->size;
    }
  } else {
    bytes_read += NuFileRead(
        file, &(*(SceneVideoResources *)&g_unk00b109a8).texture_count, 2);
    (*(SceneVideoResources *)&g_unk00b109a8).textures = (void **)g_unk029dcddc;
    g_unk029dcddc += (*(SceneVideoResources *)&g_unk00b109a8).texture_count * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      NuErrorUnk006e40c0("", a4);
      return -1;
    }
    memset((*(SceneVideoResources *)&g_unk00b109a8).textures, 0,
           (*(SceneVideoResources *)&g_unk00b109a8).texture_count * 4);
    for (i = 0; i != (*(SceneVideoResources *)&g_unk00b109a8).texture_count;
         i++) {
      Unk6f0520Hdr hdr;
      bytes_read += NuFileRead(file, &hdr, 0x18);
      if (hdr.size == 0) {
        (*(SceneVideoResources *)&g_unk00b109a8).textures[i] = 0;
        if (hdr.width < 0) {
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 1] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 2] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 3] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 4] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 5] = 0;
          i += 5;
        }
      } else if (hdr.width == 0) {
        NuErrorUnk006e40e0("");
        (*(SceneVideoResources *)&g_unk00b109a8).textures[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += hdr.size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          NuErrorUnk006e40c0("", a4);
          return -1;
        }
        bytes_read += NuFileRead(file, data, hdr.size);
        if (hdr.width < 0) {
          hdr.width = -hdr.width;
          NudxFw_D3DBeginCriticalSection();
          PCDeviceUnk005313f0(data, hdr.size,
                              (IDirect3DCubeTexture9 **)&(
                                  *(SceneVideoResources *)&g_unk00b109a8)
                                  .textures[i]);
          NudxFw_D3DEndCriticalSection();
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 1] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 2] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 3] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 4] = 0;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i + 5] = 0;
          i += 5;
        } else {
          i32 skip = 0;
          if (g_PCSettings.texture_quality == 0)
            skip = 1;
          (*(SceneVideoResources *)&g_unk00b109a8).textures[i] = 0;
          NudxFw_D3DBeginCriticalSection();
          PCDeviceCreateTextureFromMemoryEx(
              data, hdr.size, -3, -3, -1, 0, 0, 1, -1,
              ((skip & 0x1f) << 26) | 5, 0, 0, 0,
              &(*(SceneVideoResources *)&g_unk00b109a8).textures[i]);
          NudxFw_D3DEndCriticalSection();
          if ((*(SceneVideoResources *)&g_unk00b109a8).textures[i] == 0) {
            NuErrorUnk006e40c0("", a4);
            return -1;
          }
        }
        g_unk029dcddc -= hdr.size;
      }
    }
  }
  {
    void *locked = 0;
    bytes_read += NuFileRead(
        file, &(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffer_count, 2);
    (*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers =
        (void **)g_unk029dcddc;
    g_unk029dcddc +=
        (*(SceneVideoResources *)&g_unk00b109a8).vertex_buffer_count * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      NuErrorUnk006e40c0("", a4);
      return -1;
    }
    for (i = 0;
         i != (*(SceneVideoResources *)&g_unk00b109a8).vertex_buffer_count;
         i++) {
      u32 size = 0;
      bytes_read += NuFileRead(file, &size, 4);
      if (size == 0) {
        NuErrorUnk006e40e0("");
        (*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          NuErrorUnk006e40c0("", a4);
          return -1;
        }
        bytes_read += NuFileRead(file, data, size);
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreateVertexBuffer(
            size, 0, 0, 1,
            &(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i]);
        ((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8)
             .vertex_buffers[i])
            ->vtbl->Lock(
                (Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8)
                    .vertex_buffers[i],
                0, 0, &locked, 0);
        memcpy(locked, data, size);
        ((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8)
             .vertex_buffers[i])
            ->vtbl->Unlock(
                (Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8)
                    .vertex_buffers[i]);
        NudxFw_D3DEndCriticalSection();
        g_unk029dcddc -= size;
      }
    }
  }
  {
    void *locked = 0;
    bytes_read += NuFileRead(
        file, &(*(SceneVideoResources *)&g_unk00b109a8).index_buffer_count, 2);
    (*(SceneVideoResources *)&g_unk00b109a8).index_buffers =
        (void **)g_unk029dcddc;
    g_unk029dcddc +=
        (*(SceneVideoResources *)&g_unk00b109a8).index_buffer_count * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      NuErrorUnk006e40c0("", a4);
      return -1;
    }
    for (i = 0;
         i != (*(SceneVideoResources *)&g_unk00b109a8).index_buffer_count;
         i++) {
      u32 size = 0;
      bytes_read += NuFileRead(file, &size, 4);
      if (size == 0) {
        NuErrorUnk006e40e0("");
        (*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          goto fail;
        }
        bytes_read += NuFileRead(file, data, size);
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreateIndexBuffer(
            size, 0, 0x65, 1,
            &(*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i], 0);
        ((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8)
             .index_buffers[i])
            ->vtbl->Lock(
                (Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8)
                    .index_buffers[i],
                0, 0, &locked, 0);
        memcpy(locked, data, size);
        ((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8)
             .index_buffers[i])
            ->vtbl->Unlock(
                (Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8)
                    .index_buffers[i]);
        NudxFw_D3DEndCriticalSection();
        g_unk029dcddc -= size;
      }
    }
  }
  total_size = section_size + 4;
  if (bytes_read < total_size) {
    for (i32 n = 0; n != total_size - bytes_read; n++) {
      u8 padding;
      NuFileRead(file, &padding, 1);
    }
  }
  return total_size;
}

void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v);

struct Unk00723da0Entry {
  NUVEC a;
  NUVEC b;
  NUVEC c;
  f32 f4, f5, f6, f7;
  u8 t;
  char pad35[3];
  u32 color;
  u32 k9;
  i32 rnd;
};

extern Unk00723da0Entry g_unk029e6520[16];

// FUNCTION: LEGOBATMAN 0x006f0bb0
i32 NuInitItemLinks(Unk006f0bb0Obj *obj, u32 *, u32, char *) {
  u32 i;
  for (i = 0; i != obj->count; ++i) {
    obj->items[i]->f7c = g_unk00b109a8.f_14[i];
    obj->items[i]->f74 = 0;
    obj->items[i]->f78 = 0;
  }
  return 1;
}

struct Unk006f0cd0Item {
  u8 type;
  void *next;
  char pad8[8];
};

struct Unk006f0cd0PacketB0 {
  i32 kind;
  i32 texture_id;
  i32 extra_texture_ids[3];
};

struct Unk006f0cd0PacketAE {
  i32 texture_ids[3];
};

struct Unk006f0cd0Arr {
  i32 pad0;
  i32 count;
  Unk006f0cd0Item *items;
};

struct Unk006f0cd0Obj {
  char pad0[0x110];
  Unk006f0cd0Arr *arr;
};

// FUNCTION: LEGOBATMAN 0x006f0c00
void FUN_006f0c00(Unk006f0cd0Obj *scene) {
  i32 i;
  i32 j;
  if (scene->arr == 0) {
    return;
  }
  for (i = 0; i < scene->arr->count; ++i) {
    if (scene->arr->items[i].type == 0xb0) {
      Unk006f0cd0PacketB0 *packet =
          (Unk006f0cd0PacketB0 *)scene->arr->items[i].next;
      if (packet->kind == 2 || packet->kind == 4) {
        for (j = 0; j < 3; ++j) {
          packet->extra_texture_ids[j] = FUN_00731760(
              (Unk00731760Scene *)scene, packet->extra_texture_ids[j]);
        }
      }
      packet->texture_id =
          FUN_00731760((Unk00731760Scene *)scene, packet->texture_id);
    } else if (scene->arr->items[i].type == 0xae ||
               scene->arr->items[i].type == 0xaf) {
      Unk006f0cd0PacketAE *packet =
          (Unk006f0cd0PacketAE *)scene->arr->items[i].next;
      if (packet != 0) {
        for (j = 0; j < 3; ++j) {
          packet->texture_ids[j] =
              FUN_00731760((Unk00731760Scene *)scene, packet->texture_ids[j]);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f0cd0
void Unk_006f0cd0(Unk006f0cd0Obj *scene) {
  i32 i;
  i32 j;
  if (scene->arr == 0) {
    return;
  }
  for (i = 0; i < scene->arr->count; ++i) {
    if (scene->arr->items[i].type == 0xb0) {
      Unk006f0cd0PacketB0 *packet =
          (Unk006f0cd0PacketB0 *)scene->arr->items[i].next;
      if (packet->kind == 2 || packet->kind == 4) {
        for (j = 0; j < 3; ++j) {
          packet->extra_texture_ids[j] = FUN_00731950(
              (Unk00731950List *)scene, packet->extra_texture_ids[j]);
        }
      }
      packet->texture_id =
          FUN_00731950((Unk00731950List *)scene, packet->texture_id);
    } else if (scene->arr->items[i].type == 0xae ||
               scene->arr->items[i].type == 0xaf) {
      Unk006f0cd0PacketAE *packet =
          (Unk006f0cd0PacketAE *)scene->arr->items[i].next;
      if (packet != 0) {
        for (j = 0; j < 3; ++j) {
          packet->texture_ids[j] =
              FUN_00731950((Unk00731950List *)scene, packet->texture_ids[j]);
        }
      }
    }
  }
}

struct Unk006f0da0Geom {
  char pad0[8];
  u16 vertex_count;
  char pad1[0x0e];
  u32 vertex_stride;
  u32 padg1c;
  void **index_buffer;
  void **vertex_buffer;
  u32 vertex_format;
  u32 *remap;
  void *dynamic_buffer;
};

struct Unk006f0da0Stream {
  char pad0[8];
  void *vertex_buffer;
};

struct Unk006f0da0Native {
  u16 vertex_buffer_count;
  char pad2[2];
  void **vertex_buffers;
  u16 index_buffer_count;
  char pad6[2];
  void **index_buffers;
  Unk006f0da0Geom **geometries;
  u32 geometry_count;
  Unk006f0da0Stream **streams;
  u32 stream_count;
};


struct Unk6f0f50Arg;
struct Unk6f0f50Arg;

// FUNCTION: LEGOBATMAN 0x006f0da0
void FUN_006f0da0(NUGSCN_s *scene) {
  Unk006f0da0Native *native = scene->native;
  u8 dynamic = 0;
  for (u32 i = 0; i != native->geometry_count; ++i) {
    Unk006f0da0Geom *geometry = native->geometries[i];
    geometry->index_buffer =
        (void **)g_unk00b109a8.f_c[(u32)geometry->index_buffer];
    geometry->vertex_buffer =
        (void **)g_unk00b109a8.f_4[(u32)geometry->vertex_buffer];
    if (geometry->vertex_format != 0 &&
        (geometry->vertex_format & 0xf000) != 0) {
      for (u32 k = 0; k != (geometry->vertex_format & 0xfff); ++k) {
        u32 *slot = &geometry->remap[k];
        if (*slot != 0xffffffff) {
          *slot = (u32)g_unk00b109a8.f_4[*slot];
        } else {
          *slot = 0;
        }
      }
    } else if (geometry->vertex_format != 0) {
      dynamic = 1;
      NudxFw_D3DBeginCriticalSection();
      PCDeviceCreateVertexBuffer(geometry->vertex_stride *
                                     geometry->vertex_count,
                                 0x208, 0, 0, &geometry->dynamic_buffer);
      NudxFw_D3DEndCriticalSection();
    }
  }
  if (dynamic != 0) {
    i32 r = 0;
    do {
      if (PCRegisteredNativeScenes[r] == 0) {
        PCRegisteredNativeScenes[r] = (NUGSCN_s *)scene;
        break;
      }
      ++r;
    } while (r != 100);
  }
  for (u32 i = 0; i != (native->stream_count & ~0x80u); ++i) {
    Unk006f0da0Stream *stream = native->streams[i];
    stream->vertex_buffer = g_unk00b109a8.f_4[(u32)stream->vertex_buffer];
  }
  native->vertex_buffer_count = g_unk00b109a8.SceneVideoResourcesPC;
  native->index_buffer_count = g_unk00b109a8.f_8;
  memcpy(native->vertex_buffers, g_unk00b109a8.f_4,
         g_unk00b109a8.SceneVideoResourcesPC * 4);
  memcpy(native->index_buffers, g_unk00b109a8.f_c, g_unk00b109a8.f_8 * 4);
  for (i32 m = 0; m < scene->material_count; ++m) {
    NuMtlUpdate((numtl_s *)scene->materials_c[m]);
  }
  NuPortalMaxDepth((NUGSCN_s *)scene, scene->max_portals);
}

struct Unk6f0f50Item;

struct Unk6f0f50Sub {
  u16 count0;
  u8 pad2[2];
  void **tex0;
  u16 count1;
  u8 pad6[2];
  void **tex1;
  struct Unk6f0f50Item **items;
  u32 item_count;
};

struct Unk6f0f50Cnt {
  i32 a;
  i32 b;
};

struct Unk6f0f50Item {
  u8 pad0[0x28];
  u32 flags;
  u8 pad2c[4];
  struct Unk6f0f50Com {
    struct Vt {
      void *p0, *p1;
      u32(__stdcall *Release)(Unk6f0f50Com *);
    } *vtbl;
  } *com;
};

struct Unk6f0f50Arg {
  u8 pad0[4];
  i32 count;
  u8 **textures;
  u8 **p0c;
  i32 count10;
  u8 pad14[0x1d0 - 0x14];
  Unk6f0f50Sub *sub;
};

// FUNCTION: LEGOBATMAN 0x006f0f50
void FUN_006f0f50(Unk6f0f50Arg *arg) {
  Unk6f0f50Sub *sub = arg->sub;
  u32 i;
  for (i = 0; i != sub->count0; i++) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture((IDirect3DBaseTexture9 **)&sub->tex0[i]);
    NudxFw_D3DEndCriticalSection();
  }
  for (i = 0; i != sub->count1; i++) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture((IDirect3DBaseTexture9 **)&sub->tex1[i]);
    NudxFw_D3DEndCriticalSection();
  }
  for (i = 0; i != (u32)arg->count; i++) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture((IDirect3DBaseTexture9 **)(arg->textures[i] + 0x7c));
    NudxFw_D3DEndCriticalSection();
  }
  u32 j;
  bool any = false;
  for (j = 0; j != sub->item_count; j++) {
    Unk6f0f50Item *it = sub->items[j];
    if (it->flags != 0 && (it->flags & 0xf000) == 0) {
      any = true;
      NudxFw_D3DBeginCriticalSection();
      it->com->vtbl->Release(it->com);
      NudxFw_D3DEndCriticalSection();
    }
  }
  if (any) {
    for (i32 k = 0; k != 100; k++) {
      if (PCRegisteredNativeScenes[k] == (NUGSCN_s *)arg) {
        PCRegisteredNativeScenes[k] = 0;
        break;
      }
    }
  }
  char *base = (char *)*arg->p0c;
  for (i32 n = 0; n < arg->count10; n++) {
    u16 *q = (u16 *)(base + 0x1f4 + n * 0x2c4);
    for (i32 m = 2; m != 0; m--) {
      u16 v = *q;
      if ((i16)v > 0) {
        Unk6f0f50Cnt *c = (Unk6f0f50Cnt *)Unk_006930b0((i16)v);
        c->b--;
      }
      q++;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f10b0
void Unk_006f10b0(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f10c0
void PCRebaseNativeScene(NUGSCN *scene, u32 delta, u32 *, u32) {
  VARIPTR old_scene;
  i32 i;
  old_scene.void_ptr = scene;
  old_scene.addr -= delta;
  for (i = 0; i != 100; ++i) {
    if (PCRegisteredNativeScenes[i] == old_scene.void_ptr) {
      PCRegisteredNativeScenes[i] = scene;
      return;
    }
  }
}

struct Unk006f10f0Vtbl;
struct Unk006f10f0Vtbl;

struct Unk006f10f0Buf {
  Unk006f10f0Vtbl *vt;
};

struct Unk006f10f0Vtbl {
  void *s0;
  void *s1;
  void(__stdcall *release)(Unk006f10f0Buf *);
};

struct Unk006f10f0Geom {
  char pad0[8];
  u16 vertex_count;
  char pad1[0x0e];
  u32 vertex_stride;
  char pad2[0x0c];
  u32 vertex_format;
  char pad3[4];
  Unk006f10f0Buf *buf;
};

struct Unk006f10f0Native {
  char pad0[0x10];
  Unk006f10f0Geom **geometries;
  u32 geometry_count;
};

struct Unk006f10f0Scene {
  char pad0[0x1d0];
  Unk006f10f0Native *native_scene;
};

// FUNCTION: LEGOBATMAN 0x006f10f0
void NuGScnReleaseDynamicBuffers(void) {
  i32 i;
  u32 j;
  for (i = 0; i != 100; ++i) {
    Unk006f10f0Scene *scene = (Unk006f10f0Scene *)PCRegisteredNativeScenes[i];
    if (scene != 0) {
      Unk006f10f0Native *native = scene->native_scene;
      for (j = 0; j != native->geometry_count; ++j) {
        Unk006f10f0Geom *geometry = native->geometries[j];
        if (geometry->vertex_format != 0 &&
            (geometry->vertex_format & 0xf000) == 0) {
          NudxFw_D3DBeginCriticalSection();
          geometry->buf->vt->release(geometry->buf);
          NudxFw_D3DEndCriticalSection();
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f1160
void NuGScnRestoreDynamicBuffers(void) {
  i32 i;
  u32 j;
  for (i = 0; i != 100; ++i) {
    Unk006f10f0Scene *scene = (Unk006f10f0Scene *)PCRegisteredNativeScenes[i];
    if (scene != 0) {
      Unk006f10f0Native *native = scene->native_scene;
      for (j = 0; j != native->geometry_count; ++j) {
        Unk006f10f0Geom *geometry = native->geometries[j];
        if (geometry->vertex_format != 0 &&
            (geometry->vertex_format & 0xf000) == 0) {
          NudxFw_D3DBeginCriticalSection();
          PCDeviceCreateVertexBuffer(geometry->vertex_stride *
                                         geometry->vertex_count,
                                     0x208, 0, 0, (void **)&geometry->buf);
          NudxFw_D3DEndCriticalSection();
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f11e0
void Unk_006f11e0(f32, f32, i32) {}

// FUNCTION: LEGOBATMAN 0x006f11f0
void Unk_006f11f0(void) {}

// FUNCTION: LEGOBATMAN 0x006f1200
void Unk_006f1200(void) {}

// FUNCTION: LEGOBATMAN 0x006f1210
void Unk_006f1210(void) {}

// FUNCTION: LEGOBATMAN 0x006f1220
void Unk_006f1220(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f1230
void PCSetGammaRamp(f32 gamma) {
  u16 ramp[3][256];
  for (i32 i = 0; i < 256; ++i) {
    i32 value = i * gamma * 255.0;
    i32 entry = 0;
    if (value > 0x7fff) {
      value -= 0x7fff;
      entry = 1;
      if (value > 0x7fff) {
        value = 0x7fff;
      }
    }
    entry = entry * -0x8000 | value;
    ramp[0][i] = entry;
    ramp[1][i] = entry;
    ramp[2][i] = entry;
  }
  PCDeviceSetGammaRamp((const _D3DGAMMARAMP *)ramp);
}

// FUNCTION: LEGOBATMAN 0x006f12e0
void Unk_006f12e0(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f12f0
void PCApplyGammaTable(u8 *colour, const u8 *table, i32 offset) {
  i32 r;
  i32 g;
  i32 b;
  if (colour[0] == 0 && colour[1] == 0 && colour[2] == 0) {
    b = g = r = table[0];
  } else {
    r = table[colour[0]] + offset;
    g = table[colour[1]] + offset;
    b = table[colour[2]] + offset;
  }
  if (r > 255) {
    r = 255;
  }
  if (g > 255) {
    g = 255;
  }
  if (b > 255) {
    b = 255;
  }
  if (r < 0) {
    r = 0;
  }
  if (g < 0) {
    g = 0;
  }
  if (b < 0) {
    b = 0;
  }
  colour[0] = r;
  colour[1] = g;
  colour[2] = b;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f1380
void PCBuildGammaTable(f32 exponent, f32 scale, u8 *table) {
  f32 factor = scale * 255.0f / NuPow(255.0f, exponent);
  for (i32 i = 0; i < 256; i++) {
    f32 value = NuPow(i, exponent) * factor;
    if (value > 255.0f) {
      value = 255.0f;
    }
    table[i] = value;
  }
}

extern void (**CurrentItemTable)(void *);
void FUN_006eb8c0(void);
void FUN_00732a40(int a, int b);
void FUN_00733f50(void);
void FUN_007216d0(void);
struct nudisplaysortnode_s;
// GLOBAL: LEGOBATMAN 0x029f45f8
extern u8 *g_unk029f45f8;
// GLOBAL: LEGOBATMAN 0x029f45f4
extern int g_unk029f45f4;

struct Unk006f16d0Cursor {
  u8 *p;
};

// FUNCTION: LEGOBATMAN 0x006f1440
void FUN_006f1440(int a, int b) {
  FUN_006eb8c0();
  g_unk029f4018.PCDisplaySceneList = 0;
  g_unk029f4018.default_sort_flags = 0;
  (*(i32 *)&g_unk029f4018.sort_list) = 0;
  (*(i32 *)&g_unk029f45f8) = 0;
  (*(void **)&g_unk029f4018.f_4b8.f_10) = g_unk029f4018.f_4fc;
  FUN_00732a40(a, b);
  g_unk029f4018.f_404.f_74 |= 0x10;
  g_unk029f4018.f_404.f_7c = 0;
  (*(Unk006f16d0Cursor **)&NuDisplayListStreamCursor) =
      (Unk006f16d0Cursor *)g_unk00b05ffc;
  g_unk029ee87c = g_unk029dcac4;
  FUN_00733f50();
  FUN_007216d0();
  g_unk029f45f4 = NuThreadCreateCriticalSection();
}

// FUNCTION: LEGOBATMAN 0x006f14c0
void NuDisplayListDrawItems(void *items) {
  NuDisplayListExecute((nudisplaylistitem_s *)items, CurrentItemTable);
}

struct Unk006f14e0SortPri {
  u32 f0;
  void *items;
  char pad8[0x1c];
};

struct Unk006f14e0List {
  char pad0[0x60];
  i32 sort_count;
  Unk006f14e0SortPri *sort_pris;
};

// FUNCTION: LEGOBATMAN 0x006f14e0
void NuDisplayListDrawSortPris(Unk006f14e0List *display) {
  for (i32 i = 0; i < display->sort_count; ++i) {
    NuDisplayListExecute((nudisplaylistitem_s *)display->sort_pris[i].items,
                         CurrentItemTable);
  }
}

struct Unk006f1520Data {
  i32 type;
  i32 lightmap;
  i32 id0;
  i32 id1;
  i32 id2;
  f32 uv[4];
};

struct Unk006f1520Cmd {
  u8 op;
  char pad1[3];
  Unk006f1520Data *data;
};

// FUNCTION: LEGOBATMAN 0x006f1520
i32 _DisplayListDebugPS(Unk006f1520Cmd *cmd, char *out) {
  if (cmd->op == 0xb0) {
    Unk006f1520Data *data = cmd->data;
    if (data->type == 1 || data->type == 3) {
      sprintf(out, "LIGHTMAP (%d - %.2f %.2f %.2f %.2f) ", data->lightmap,
              data->uv[0], data->uv[1], data->uv[2], data->uv[3]);
    } else if (data->type == 2 || data->type == 4) {
      sprintf(out, "LIGHTMAP (%d %d %d - %.2f %.2f %.2f %.2f) ", data->id0,
              data->id1, data->id2, data->uv[0], data->uv[1], data->uv[2],
              data->uv[3]);
      return 0;
    } else {
      sprintf(out, "LIGHTMAP (unknown ) ");
      return 0;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006f15e0
void NuDisplayListAddCmd87(void *state, i32) {
  u8 *ptr = (u8 *)state;
  ptr[0] = 0x87;
  *(u32 *)(ptr + 4) = 0;
  ptr[1] = 0;
}

// FUNCTION: LEGOBATMAN 0x006f15f0
void NuDisplayListAddCmd87b(void *state, i32) {
  u8 *ptr = (u8 *)state;
  ptr[0] = 0x87;
  *(u32 *)(ptr + 4) = 0;
  ptr[1] = 0;
}

// FUNCTION: LEGOBATMAN 0x006f1600
extern "C" void NuDisplayListAddMaterialState(void *state, u32 value) {
  u8 *ptr = (u8 *)state;
  ptr[0] = 0x80;
  *(u32 *)(ptr + 4) = value;
  ptr[1] = 3;
}

struct NuDisplaySceneEntry {
  u8 cmd;
  u8 pad[15];
};

struct NuDisplayScene {
  u32 pad0;
  i32 count;                // 0x04
  NuDisplaySceneEntry *ent; // 0x08
};

struct Unk006f16d0Cmd {
  u8 pad0[4];
  u8 *next; // 0x04
};

struct Unk006f16d0Item {
  u8 pad0[0x14];
  Unk006f16d0Cmd *first; // 0x14
  u8 *tail_next;         // 0x18
  u8 pad1[0x24 - 0x1c];
  u8 *start; // 0x24
};

struct Unk006f5070State;
struct Unk006f1650List {
  u8 pad_0[0x8 - 0x0];
  Unk006f5070State *state; // 0x8
  u8 pad_c[0x14 - 0xc];
  Unk006f16d0Cmd *mtl_last; // 0x14
  u8 *dynamic_geometry; // 0x18
};

// FUNCTION: LEGOBATMAN 0x006f1620
void NuDisplayListAddCmd87c(void *state, void *) {
  u8 *ptr = (u8 *)state;
  ptr[0] = 0x87;
  *(u32 *)(ptr + 4) = 0;
  ptr[1] = 0;
}

// FUNCTION: LEGOBATMAN 0x006f1630
void NuDisplayListAddCmd87d(void *state, void *) {
  u8 *ptr = (u8 *)state;
  ptr[0] = 0x87;
  *(u32 *)(ptr + 4) = 0;
  ptr[1] = 0;
}

// FUNCTION: LEGOBATMAN 0x006f1640
void Unk_006f1640(void) {}

// FUNCTION: LEGOBATMAN 0x006f1650
Unk006f16d0Cursor *NuDisplayListLinkItem(Unk006f1650List *list, u8 type,
                                         void *target) {
  Unk006f16d0Cursor *cursor;
  ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 0xf) &
             ~0xfU);
  cursor = ((Unk006f16d0Cursor *)NuDisplayListStreamCursor);
  list->mtl_last->next = cursor->p;
  cursor->p[0] = type;
  cursor->p[1] = 3;
  if (target != 0) {
    *(void **)(cursor->p + 4) = target;
  } else {
    *(u8 **)(cursor->p + 4) = cursor->p + 0x20;
  }
  cursor->p[0x10] = 0x8d;
  cursor->p[0x11] = 1;
  *(u8 **)(cursor->p + 0x14) = list->dynamic_geometry + 0x10;
  list->mtl_last = (Unk006f16d0Cmd *)(cursor->p + 0x10);
  cursor->p += 0x20;
  return target != 0 ? 0 : cursor;
}

// FUNCTION: LEGOBATMAN 0x006f16d0
extern "C" Unk006f16d0Cursor *NuDisplayListLinkItems(Unk006f16d0Item *item,
                                                     i32 count) {
  ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) &
             ~15);
  Unk006f16d0Cursor *c = ((Unk006f16d0Cursor *)NuDisplayListStreamCursor);
  item->first->next = c->p;
  item->start = c->p;
  c->p += count << 4;
  c->p[0] = 0x8d;
  c->p[1] = 1;
  *(u8 **)(c->p + 4) = item->tail_next + 0x10;
  item->first = (Unk006f16d0Cmd *)c->p;
  c->p += 0x10;
  return c;
}

struct DLVec {
  f32 x, y, z;
};

struct DLVari {
  DLMtx *p;
};

// GLOBAL: LEGOBATMAN 0x029de388
DLMtx g_unk029de348, g_unk029de388;

// FUNCTION: LEGOBATMAN 0x006f1720
void *DisplayListCreateGeomTransformPS(DLVari *buffer, DLMtx *matrix,
                                       void *material, void *geometry,
                                       void *existing) {
  DLVec translation;
  DLVec scale;
  DLMtx *result;
  NuCameraGetScissorMtx();
  NuCameraGetViewportMtx();
  scale.z = 1.0f;
  translation.z = translation.y = translation.x = 0.0f;
  scale.x = RenderPostViewportPrefix.f_30;
  scale.y = RenderPostViewportPrefix.f_34;
  NuMtxSetScale((numtx_s *)&g_unk029de388, (nuvec_s *)&scale);
  translation.x = RenderPostViewportPrefix.f_38;
  translation.y = RenderPostViewportPrefix.f_3c;
  NuMtxSetTranslation((numtx_s *)&g_unk029de348, (nuvec_s *)&translation);
  buffer->p = (DLMtx *)(((u32)buffer->p + 3) & ~3u);
  result = buffer->p;
  PCSpecialTransposeMatrix((NUMTX *)result, (NUMTX *)matrix);
  buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
  return result;
}

union SkinCursor {
  u32 addr;
  i32 *i32_ptr;
  NUMTX *mtx_ptr;
};

struct SkinGeometry { // 0x38
  u8 pad0[8];
  u16 vertex_stride;            // 0x08
  u8 joint_indices[0x14 - 0xa]; // 0x0a
  u32 base_vertex;              // 0x14
  u32 vertex_count;             // 0x18
  u8 pad1c[0x24 - 0x1c];
  void *vertex_buffer;  // 0x24
  u32 morph_count;      // 0x28
  NUVEC **morph_deltas; // 0x2c
  u8 pad30[4];
  u8 *dynamic_vertices; // 0x34
};

struct SkinWeights {
  u8 pad0[8];
  f32 weights[1]; // 0x08
};

// FUNCTION: LEGOBATMAN 0x006f18c0
void *FUN_006f18c0(SkinCursor *buffer, NUMTX *skin, SkinWeights *weights,
                   SkinGeometry *geometry_in, void **render_geometry,
                   void *unused) {
  i32 *matrix_count;
  u32 vertex;
  u32 morph;
  u8 *destination;
  SkinGeometry *geometry = geometry_in;
  void *locked;
  SkinGeometry *copy;
  i32 i;
  if (weights != 0 && geometry->morph_count != 0) {
    *render_geometry = (void *)((buffer->addr + 31) & ~31u);
    buffer->addr = ((buffer->addr + 31) & ~31u) + sizeof(*copy);
    copy = (SkinGeometry *)*render_geometry;
    *copy = *geometry;
    locked = 0;
    NudxFw_D3DBeginCriticalSection();
    FUN_005314f0(geometry->base_vertex * geometry->vertex_stride,
                 geometry->vertex_count * geometry->vertex_stride, (i32)&locked,
                 0x10, (Unk_VtObj2 *)geometry->vertex_buffer);
    NudxFw_D3DEndCriticalSection();
    copy->dynamic_vertices = (u8 *)((buffer->addr + 31) & ~31u);
    buffer->addr = (buffer->addr + 31) & ~31u;
    buffer->addr += geometry->vertex_stride * geometry->vertex_count;
    destination = copy->dynamic_vertices;
    NuMemCpy(destination, locked,
             geometry->vertex_stride * geometry->vertex_count);
    for (vertex = 0; vertex != geometry->vertex_count; ++vertex) {
      for (morph = 0; morph != geometry->morph_count; ++morph) {
        f32 weight = weights->weights[morph];
        if (geometry->morph_deltas[morph] != 0 && weight != 0.0f) {
          ((NUVEC *)destination)->x +=
              geometry->morph_deltas[morph][vertex].x * weight;
          ((NUVEC *)destination)->y +=
              geometry->morph_deltas[morph][vertex].y * weight;
          ((NUVEC *)destination)->z +=
              geometry->morph_deltas[morph][vertex].z * weight;
        }
      }
      locked = (u8 *)locked + geometry->vertex_stride;
      destination += geometry->vertex_stride;
    }
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520((Unk_VtObj *)geometry->vertex_buffer);
    NudxFw_D3DEndCriticalSection();
  } else {
    geometry->dynamic_vertices = 0;
    *render_geometry = geometry;
  }
  matrix_count = buffer->i32_ptr;
  buffer->addr += sizeof(*matrix_count);
  *matrix_count = 0;
  for (i = 0; geometry->joint_indices[i] != 255 && i < 8; ++i) {
    *buffer->mtx_ptr = skin[geometry->joint_indices[i]];
    buffer->addr += sizeof(NUMTX);
    ++*matrix_count;
  }
  return matrix_count;
}

// FUNCTION: LEGOBATMAN 0x006f17b0
DLMtx *FUN_006f17b0(DLVari *buffer, DLMtx *matrix, DLVec *vec, i32 *flag) {
  DLVec dir;
  DLMtx *result;
  f64 sum;
  buffer->p = (DLMtx *)(((u32)buffer->p + 3) & ~3u);
  result = buffer->p;
  *result = *matrix;
  sum = NuVecMagSqr((nuvec_s *)&buffer->p->m[4]);
  sum = NuVecMagSqr((nuvec_s *)buffer->p) + sum;
  sum = NuVecMagSqr((nuvec_s *)&buffer->p->m[8]) + sum;
  f32 radius = NuFsqrt((f32)(sum * 0.3333333432674408));
  buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
  *(f32 *)buffer->p = radius;
  buffer->p = (DLMtx *)&buffer->p->m[1];
  if (*flag == 0) {
    dir.x = dir.y = dir.z = 0.0f;
    NuMtxTranspose((numtx_s *)buffer->p,
                   (numtx_s *)(DLMtx *)NuCameraGetViewportMtx());
    ((f32 *)buffer->p)[3] = ((f32 *)buffer->p)[7] = ((f32 *)buffer->p)[0xb] =
        0.0f;
    buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
    return result;
  }
  DLMtx *next = buffer->p;
  dir.x = ((f32 *)matrix)[4];
  dir.y = ((f32 *)matrix)[5];
  dir.z = ((f32 *)matrix)[6];
  buffer->p = (DLMtx *)((u8 *)next + 0x40);
  FUN_00730730((f32 *)next, (nuvec_s *)&dir);
  return result;
}

// FUNCTION: LEGOBATMAN 0x006f18b0
i32 Unk_006f18b0(i32 a, i32 b, i32) { return b; }

// FUNCTION: LEGOBATMAN 0x006f1ac0
i32 Unk_006f1ac0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006f1ad0
i32 Unk_006f1ad0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006f1ae0
void Unk_006f1ae0(void) {}

// FUNCTION: LEGOBATMAN 0x006f1af0
void Unk_006f1af0(void) {}

// FUNCTION: LEGOBATMAN 0x006f1b00
void Unk_006f1b00(void *) {}

// FUNCTION: LEGOBATMAN 0x006f1b10
i32 Unk_006f1b10(i32 a, i32 b, i32) { return b; }

// FUNCTION: LEGOBATMAN 0x006f1b20
void NuDisplaySceneAddPS(NuDisplayScene *scene) {
  for (i32 i = 0; i < scene->count; i++) {
    NuDisplaySceneEntry *e = &scene->ent[i];
    if (e->cmd == 0x82) {
      e->cmd = 0x82;
    }
  }
}

struct Unk006f1c80Inner {
  char pad0[0x3c];
  f32 value;
};

struct Unk006f1c80Obj {
  char pad0[4];
  Unk006f1c80Inner *inner;
};

// FUNCTION: LEGOBATMAN 0x006f1b50
void Unk_006f1b50(void *) {}

struct Unk006efb80Obj;
void FUN_006f1bd0(void *arg);
void FUN_006f1c10(void *arg);
struct Unk006f1cf0Obj;
void Unk_006f1cf0(Unk006f1cf0Obj *obj);
struct Unk006f50d0Item;
void Unk_006f50d0(Unk006f50d0Item *item);
void FUN_006f5e60(Unk006efb80Obj *o);
// GLOBAL: LEGOBATMAN 0x009a1e78
void (*PCDisplayItemHandlerPrefix[50])(void *) = {
    (void (*)(void *))FUN_006f5e60,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))Unk_006ec180,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuRndrSetFaceOnState,
    0,
    0,
    (void (*)(void *))NuDisplayListDrawFaceOn,
    (void (*)(void *))NuDisplayListFaceOnTransform,
    0,
    0,
    (void (*)(void *))Unk_006ebd10,
    (void (*)(void *))FUN_006ec540,
    0,
    0,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuDisplayListSkinPalette,
    (void (*)(void *))Unk_006f1cf0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))NuRndrSetVec006ec7f0,
    (void (*)(void *))Unk_006ec850,
    (void (*)(void *))NuDisplayListDrawDebris,
    0,
    (void (*)(void *))FUN_006f1bd0,
    (void (*)(void *))FUN_006f1c10,
    (void (*)(void *))FUN_006effa0,
    0,
    (void (*)(void *))Unk_006ecb10,
    (void (*)(void *))RndrSetTextures006eca10,
    (void (*)(void *))RndrSetTextures006eca90,
    (void (*)(void *))Unk_006ec880,
    (void (*)(void *))NuRndrSetSize};
void FUN_006f6410(Unk006f6410Obj *o);
// GLOBAL: LEGOBATMAN 0x009a1f40
void (*PCDisplayShadowItemHandlers[50])(void *) = {
    (void (*)(void *))FUN_006f6410,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuDisplayListShadowTransform,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuDisplayListShadowTransformTranspose,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))Unk_006f50d0,
    (void (*)(void *))NuDisplayListSkinPalette,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))FUN_006f1bd0,
    (void (*)(void *))FUN_006f1c10,
    0,
    0,
    0,
    0,
    0,
    0,
    (void (*)(void *))NuRndrSetSize};

struct Unk006f1b70Obj {
  char pad0[0x7c];
  u32 **p7c;
};

// FUNCTION: LEGOBATMAN 0x006f1b60
i32 Unk_006f1b60(void) { return 1; }

// FUNCTION: LEGOBATMAN 0x006f1b70
i32 Unk006f1b70(Unk006f1b70Obj *a, Unk006f1b70Obj *b, u32 *cursor, u32 limit) {
  if (a->p7c) {
    b->p7c = (u32 **)((*cursor + 3) & ~3);
  }
  u32 end = ((*cursor + 3) & ~3) + 4;
  *cursor = end;
  if (end > limit) {
    return 0;
  }
  if (b->p7c) {
    *b->p7c = *a->p7c;
  }
  return 1;
}

struct Unk006f1c10Packet {
  i32 count;
  NUVEC4 values[1];
};

extern void FUN_00692d30(i32 a, i32 b, i32 c);
struct Unk720f40Special;

// FUNCTION: LEGOBATMAN 0x006f1bc0
void FUN_006f1bc0(Unk720f40Special *special, NUMTX *m) {
  NuErrorUnk006e40d0("", special, m);
}

struct Unk006f1bd0Packet {
  i32 count;
  i32 pad4;
  NUVEC4 values[1];
};

// FUNCTION: LEGOBATMAN 0x006f1bd0
void FUN_006f1bd0(void *arg) {
  Unk006f1bd0Packet *packet = (Unk006f1bd0Packet *)arg;
  NUVEC4 *values = packet->values;
  i32 groups = (i32)((u32)packet->count + 3u) / 4;
  for (i32 i = 0; i < groups && i < 32; ++i, ++values) {
    FUN_00692d30(0x4e, i, (i32)values);
  }
}

// FUNCTION: LEGOBATMAN 0x006f1c10
void FUN_006f1c10(void *arg) {
  Unk006f1c10Packet *packet = (Unk006f1c10Packet *)arg;
  i32 count = packet->count;
  i32 i;
  NUVEC4 *values = packet->values;
  for (i = 0; i < count && i < 8; ++i, ++values) {
    FUN_00692d30(0x4d, i, (i32)&values->x);
  }
}

// FUNCTION: LEGOBATMAN 0x006f1c50
void PostShadowSelectHandlers(i32 mode) {
  switch (mode) {
  case 0:
    CurrentItemTable = PCDisplayItemHandlerPrefix;
    break;
  case 1:
    CurrentItemTable = PCDisplayShadowItemHandlers;
    break;
  default:
    NuErrorUnk006e40d0("");
    break;
  }
}

static inline f32 Unk006f1c80Clamp(f32 x, f32 lo, f32 hi) {
  if (x < lo) {
    return lo;
  }
  if (x > hi) {
    return hi;
  }
  return x;
}

// FUNCTION: LEGOBATMAN 0x006f1c80
void NuSetInnerClamped(Unk006f1c80Obj *obj, i32, f32 v) {
  Unk006f1c80Inner *in = obj->inner;
  if (in != 0) {
    in->value = Unk006f1c80Clamp(v, 0.0f, 1.0f);
  }
}

struct Unk006f1cd0Inner {
  char pad[0x38];
  f32 f38;
};

struct Unk006f1cd0Obj {
  i32 f0;
  Unk006f1cd0Inner *inner;
};

// FUNCTION: LEGOBATMAN 0x006f1cd0
void Unk_006f1cd0(Unk006f1cd0Obj *obj, i32 b, i32 c) {
  Unk006f1cd0Inner *p = obj->inner;
  if (p != 0) {
    p->f38 = (f32)(c + 1);
  }
}

struct Unk006f1cf0Obj {
  i32 id;
  NUMTX view;
  NUMTX projection;
  f32 viewport[4];
};

// GLOBAL: LEGOBATMAN 0x009a21d4
static i32 g_unk009a21d4 = -1;
i32 NuMotionAccum_Process();
// GLOBAL: LEGOBATMAN 0x00b0ba90
extern D3DVIEWPORT9 g_nutex_viewport;

static __inline void SetVp6f1cf0(i32 x, i32 y, i32 w, i32 h) {
  g_nutex_viewport.X = x;
  g_nutex_viewport.Y = y;
  g_nutex_viewport.Width = w;
  g_nutex_viewport.Height = h;
  g_nutex_viewport.MinZ = 0.0f;
  g_nutex_viewport.MaxZ = 1.0f;
  NuVpSubmit(&g_nutex_viewport);
}

// FUNCTION: LEGOBATMAN 0x006f1cf0
void Unk_006f1cf0(Unk006f1cf0Obj *obj) {
  if (obj->id == g_unk009a21d4) {
    return;
  }
  NUMTX *view = &obj->view;
  NUMTX *projection = view + 1;
  g_unk009a21d4 = obj->id;
  NUMTX *jitter = (NUMTX *)NuMotionAccum_Process();
  if (jitter != 0) {
    NUMTX jittered;
    NuMtxMulH(&jittered, projection, jitter);
    FUN_006e7280(view, &jittered);
  } else {
    FUN_006e7280(view, projection);
  }
  f32 *viewport = (f32 *)(projection + 1);
  SetVp6f1cf0((i32)viewport[0], (i32)viewport[1], (i32)viewport[2],
              (i32)viewport[3]);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f1db0
extern "C" void NuCameraLookAt(NUMTX *camera, NUVEC *target) {
  NUVEC up = {0.0f, 1.0f, 0.0f};
  if (camera != NULL) {
    NUVEC position;
    NUMTX positioned;
    NUVEC at;
    NUVEC eye;
    NUMTX view;
    NUMTX result;

    NuMtxGetTranslation(camera, &position);
    NuMtxSetTranslation(&positioned, &position);
    at.x = target->x;
    at.y = target->y;
    at.z = target->z;
    eye.x = position.x;
    eye.y = position.y;
    eye.z = position.z;
    D3DXMatrixLookAtLH((D3DXMATRIX *)&view, (D3DXVECTOR3 *)&eye,
                       (D3DXVECTOR3 *)&at, (D3DXVECTOR3 *)&up);
    memcpy(&result, &view, sizeof(result));
    NuMtxInv(&result, &result);
    *camera = result;
  }
}

struct Unk6f1e80Vp {
  char pad[0x80];
};

// GLOBAL: LEGOBATMAN 0x009a7010
extern numtx_s vpc_sci_mtx;
// GLOBAL: LEGOBATMAN 0x009a7050
extern numtx_s vpc_vport_mtx;
extern NUMTX g_unk009a6fd0;

// FUNCTION: LEGOBATMAN 0x006f1e80
extern "C" void NuCameraSet(nucamera_s *a) {
  FUN_0072ffc0(a, 0);
  FUN_0071a710((nuvpcurrent_s *)&(*(Unk6f1e80Vp *)&g_unk009a6f50));
  NuMtxMulH(&vpc_vport_mtx, &g_unk009a6fd0,
            (NUMTX *)&(*(Unk6f1e80Vp *)&g_unk009a6f50));
  vpc_sci_mtx = vpc_vport_mtx;
}

// GLOBAL: LEGOBATMAN 0x009a6f10
extern NUMTX g_unk009a6f10;

// FUNCTION: LEGOBATMAN 0x006f1ed0
void FUN_006f1ed0(NUMTX *m, f32 a, f32 b, f32 c, f32 d, f32 e) {
  NUCAMERA cam;
  cam.mtx = *m;
  cam.fov = a;
  cam.aspect = b;
  cam.near_clip = c;
  cam.far_clip = d;
  cam.portal_nearclip = e;
  FUN_0072ffc0(&cam, 0);
  FUN_0071a710((nuvpcurrent_s *)&(*(Unk6f1e80Vp *)&g_unk009a6f50));
  NuMtxMulH(&vpc_vport_mtx, &g_unk009a6fd0,
            (NUMTX *)&(*(Unk6f1e80Vp *)&g_unk009a6f50));
  vpc_sci_mtx = vpc_vport_mtx;
  PCDeviceSetTransform((_D3DTRANSFORMSTATETYPE)2,
                       (const _D3DMATRIX *)&(*(NUMTX *)&g_unk009a6ed0));
  PCDeviceSetTransform((_D3DTRANSFORMSTATETYPE)3,
                       (const _D3DMATRIX *)&g_unk009a6f10);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f1f80
void NuCameraGetGlobalParameters(NUMTX *mtx, f32 *fov, f32 *aspect,
                                 f32 *near_clip, f32 *far_clip,
                                 f32 *portal_nearclip) {
  *mtx = global_camera.mtx;
  *fov = global_camera.fov;
  *aspect = global_camera.aspect;
  *near_clip = global_camera.near_clip;
  *far_clip = global_camera.far_clip;
  *portal_nearclip = global_camera.portal_nearclip;
}

struct Unk006f1ff0Entry {
  NUCAMERA camera;
  i32 camera_id;
};

// GLOBAL: LEGOBATMAN 0x029941f8
static Unk006f1ff0Entry g_unk029941f8[64];
// GLOBAL: LEGOBATMAN 0x009a2010
Unk006f1ff0Entry *g_unk009a2010 = (Unk006f1ff0Entry *)&g_unk029941f8;
extern Unk006f1ff0Entry *g_unk009a2010;

// FUNCTION: LEGOBATMAN 0x006f1fe0
void FUN_006f1fe0(void) { g_unk009a2010 = g_unk029941f8; }

// FUNCTION: LEGOBATMAN 0x006f1ff0
void FUN_006f1ff0(void) {
  if (g_unk009a2010 != g_unk029941f8 + 64) {
    g_unk009a2010->camera = global_camera;
    g_unk009a2010->camera_id = ((i16)render_state.camera_id);
    g_unk009a2010++;
  } else {
    NuErrorUnk006e40d0("");
  }
}

// FUNCTION: LEGOBATMAN 0x006f2030
void FUN_006f2030(void) {
  if (g_unk009a2010 != g_unk029941f8) {
    g_unk009a2010--;
    if (g_unk009a2010->camera_id != ((i16)render_state.camera_id)) {
      FUN_0072ffc0(&g_unk009a2010->camera, 0);
      (*(i16 *)&render_state.camera_id) = g_unk009a2010->camera_id;
    }
  } else {
    NuErrorUnk006e40d0("");
  }
}

// FUNCTION: LEGOBATMAN 0x006f2080
NUMTX *FUN_006f2080(NUMTX *m) {
  *m = (*(NUMTX *)&g_unk009a6ed0);
  return m;
}

// FUNCTION: LEGOBATMAN 0x006f20a0
NUMTX *FUN_006f20a0(NUMTX *m) {
  *m = g_unk009a6f10;
  return m;
}

struct NUVEC4BLOCK {
  f32 x[4];
  f32 y[4];
  f32 z[4];
};

// GLOBAL: LEGOBATMAN 0x009a2008
static i32 PCClipExtentsEnabled = 1;
// GLOBAL: LEGOBATMAN 0x009d6c68
extern u32 CpuHasSse;
// GLOBAL: LEGOBATMAN 0x009a2020
static __declspec(align(16)) u32 ClipOutcodeMask32[4] = {32, 32, 32, 32};
// GLOBAL: LEGOBATMAN 0x009a2030
static __declspec(align(16)) u32 ClipOutcodeMask16[4] = {16, 16, 16, 16};
// GLOBAL: LEGOBATMAN 0x009a2040
static __declspec(align(16)) u32 ClipOutcodeMask1[4] = {1, 1, 1, 1};
// GLOBAL: LEGOBATMAN 0x009a2050
static __declspec(align(16)) u32 ClipOutcodeMask2[4] = {2, 2, 2, 2};
// GLOBAL: LEGOBATMAN 0x009a2060
static __declspec(align(16)) u32 ClipOutcodeMask8[4] = {8, 8, 8, 8};
// GLOBAL: LEGOBATMAN 0x009a2070
static __declspec(align(16)) u32 ClipOutcodeMask4[4] = {4, 4, 4, 4};
// GLOBAL: LEGOBATMAN 0x009a2080
__declspec(align(16)) f32 ClipOutcodeMinusOne[4] = {-1.0f, -1.0f, -1.0f, -1.0f};
// GLOBAL: LEGOBATMAN 0x009a20a0
__declspec(align(16)) f32 ClipFarLimits[4] = {1.0f, 1.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x029e640c
f32 zx;
// GLOBAL: LEGOBATMAN 0x029f3414
extern f32 zy;
// GLOBAL: LEGOBATMAN 0x02995e00
extern NUMTX clip_test_mtx;
// GLOBAL: LEGOBATMAN 0x029dcf80
static __declspec(align(16)) NUVEC4BLOCK ClipCornerBlocks[2];
// GLOBAL: LEGOBATMAN 0x029dd000
static __declspec(align(16)) NUVEC4BLOCK ClipTransformedBlocks[2];
// GLOBAL: LEGOBATMAN 0x00b06000
static __declspec(align(16)) u32 clip_outcode_workspace_prefix[8];

// FUNCTION: LEGOBATMAN 0x006f20c0
void NuVecMtxTransformBlock(NUVEC *out, NUVEC *vectors, NUMTX *matrix,
                            i32 count) {
  i32 index;

  for (index = 0; index < count; ++index) {
    out->x = (vectors->x * matrix->m00) + (vectors->y * matrix->m10) +
             (vectors->z * matrix->m20) + matrix->m30;
    out->y = (vectors->x * matrix->m01) + (vectors->y * matrix->m11) +
             (vectors->z * matrix->m21) + matrix->m31;
    out->z = (vectors->x * matrix->m02) + (vectors->y * matrix->m12) +
             (vectors->z * matrix->m22) + matrix->m32;
    out++;
    vectors++;
  }
}

// from saga-pc nu2api/nu3d_pc_includes.cpp; asm there too
// FUNCTION: LEGOBATMAN 0x006f22c0
void PCVecMtxTransformClipBlocks(NUVEC4BLOCK *destination, NUVEC4BLOCK *source,
                                 NUMTX *matrix, i32 count, u32 *outcodes) {
  count = (count + 3) >> 2;
  if (count <= 0) {
    return;
  }
  __asm {
    push esi
    push edi
    push ebx
    push ecx
    push edx
    mov edi, destination
    mov esi, source
    mov ebx, outcodes
    mov ecx, matrix
    mov edx, count
    movaps xmm4, [ecx]
    movaps xmm5, [ecx + 0x10]
    movaps xmm6, [ecx + 0x20]
    movaps xmm7, [ecx + 0x30]
  next_block:
    movaps xmm0, [esi]
    movaps xmm1, xmm4
    shufps xmm1, xmm1, 0x0
    mulps xmm1, xmm0
    movaps xmm0, [esi + 0x10]
    movaps xmm2, xmm5
    shufps xmm2, xmm2, 0x0
    mulps xmm2, xmm0
    movaps xmm0, [esi + 0x20]
    movaps xmm3, xmm6
    shufps xmm3, xmm3, 0x0
    mulps xmm3, xmm0
    movaps xmm0, xmm7
    shufps xmm0, xmm0, 0x0
    addps xmm0, xmm1
    addps xmm0, xmm2
    addps xmm0, xmm3
    movaps [edi], xmm0
    add edi, 0x10
    movaps xmm0, [esi]
    movaps xmm1, xmm4
    shufps xmm1, xmm1, 0x55
    mulps xmm1, xmm0
    movaps xmm0, [esi + 0x10]
    movaps xmm2, xmm5
    shufps xmm2, xmm2, 0x55
    mulps xmm2, xmm0
    movaps xmm0, [esi + 0x20]
    movaps xmm3, xmm6
    shufps xmm3, xmm3, 0x55
    mulps xmm3, xmm0
    movaps xmm0, xmm7
    shufps xmm0, xmm0, 0x55
    addps xmm0, xmm1
    addps xmm0, xmm2
    addps xmm0, xmm3
    movaps [edi], xmm0
    add edi, 0x10
    movaps xmm0, [esi]
    movaps xmm1, xmm4
    shufps xmm1, xmm1, 0xaa
    mulps xmm1, xmm0
    movaps xmm0, [esi + 0x10]
    movaps xmm2, xmm5
    shufps xmm2, xmm2, 0xaa
    mulps xmm2, xmm0
    movaps xmm0, [esi + 0x20]
    movaps xmm3, xmm6
    shufps xmm3, xmm3, 0xaa
    mulps xmm3, xmm0
    movaps xmm0, xmm7
    shufps xmm0, xmm0, 0xaa
    addps xmm0, xmm1
    addps xmm0, xmm2
    addps xmm0, xmm3
    movaps [edi], xmm0
    add edi, 0x10
    movaps xmm3, xmm0
    movss xmm1, global_camera.near_clip
    shufps xmm1, xmm1, 0x0
    cmpltps xmm0, xmm1
    andps xmm0, ClipOutcodeMask32
    movaps xmm2, xmm0
    movaps xmm0, xmm3
    cmpnleps xmm0, ClipFarLimits
    andps xmm0, ClipOutcodeMask16
    orps xmm2, xmm0
    movss xmm1, zx
    shufps xmm1, xmm1, 0x0
    mulps xmm1, xmm3
    mulps xmm1, ClipOutcodeMinusOne
    movaps xmm0, [edi - 0x30]
    cmpltps xmm0, xmm1
    andps xmm0, ClipOutcodeMask1
    orps xmm2, xmm0
    mulps xmm1, ClipOutcodeMinusOne
    movaps xmm0, [edi - 0x30]
    cmpnleps xmm0, xmm1
    andps xmm0, ClipOutcodeMask2
    orps xmm2, xmm0
    movss xmm1, zy
    shufps xmm1, xmm1, 0x0
    mulps xmm1, xmm3
    mulps xmm1, ClipOutcodeMinusOne
    movaps xmm0, [edi - 0x20]
    cmpltps xmm0, xmm1
    andps xmm0, ClipOutcodeMask8
    orps xmm2, xmm0
    mulps xmm1, ClipOutcodeMinusOne
    movaps xmm0, [edi - 0x20]
    cmpnleps xmm0, xmm1
    andps xmm0, ClipOutcodeMask4
    orps xmm2, xmm0
    movaps [ebx], xmm2
    add ebx, 0x10
    add esi, 0x30
    dec edx
    jne next_block
    pop edx
    pop ecx
    pop ebx
    pop edi
    pop esi
  }
}

#define CLIP_CODE(code, v, far_clip)                                           \
  {                                                                            \
    if ((v).z < global_camera.near_clip)                                       \
      (code) |= 0x20;                                                          \
    if ((v).z > (far_clip))                                                    \
      (code) |= 0x10;                                                          \
    if ((v).x < -(v).z * zx)                                                   \
      (code) |= 1;                                                             \
    if ((v).x > (v).z * zx)                                                    \
      (code) |= 2;                                                             \
    if ((v).y < -(v).z * zy)                                                   \
      (code) |= 8;                                                             \
    if ((v).y > (v).z * zy)                                                    \
      (code) |= 4;                                                             \
  }

// FUNCTION: LEGOBATMAN 0x006f2490
extern "C" i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world,
                                       f32 far_clip, i32 clip_screen) {
  NUVEC corners[8];
  NUVEC transformed[8];
  u8 codes[8];
  i32 i;

  if (PCClipExtentsEnabled == 0) {
    return 1;
  }
  if (clip_screen != 0) {
    NuErrorUnk006e40d0("");
    for (;;) {
    }
  }
  if (far_clip == 0.0f) {
    far_clip = global_camera.far_clip_override != 0.0f
                   ? global_camera.far_clip_override
                   : global_camera.far_clip;
  }
  if (world == 0 || world == &numtx_identity) {
    clip_test_mtx = (*(NUMTX *)&g_unk009a6ed0);
  } else {
    NuMtxMul(&clip_test_mtx, world, &(*(NUMTX *)&g_unk009a6ed0));
  }

  ClipFarLimits[3] = far_clip;
  ClipFarLimits[2] = far_clip;
  ClipFarLimits[1] = far_clip;
  ClipFarLimits[0] = far_clip;
  if (CpuHasSse == 0) {
    corners[0].x = min->x;
    corners[0].y = min->y;
    corners[0].z = min->z;
    corners[1].x = max->x;
    corners[1].y = max->y;
    corners[1].z = max->z;
    corners[2].x = min->x;
    corners[2].y = min->y;
    corners[2].z = max->z;
    corners[3].x = max->x;
    corners[3].y = max->y;
    corners[3].z = min->z;
    corners[4].x = min->x;
    corners[4].y = max->y;
    corners[4].z = min->z;
    corners[5].x = min->x;
    corners[5].y = max->y;
    corners[5].z = max->z;
    corners[6].x = max->x;
    corners[6].y = min->y;
    corners[6].z = min->z;
    corners[7].x = max->x;
    corners[7].y = min->y;
    corners[7].z = max->z;
    NuVecMtxTransformBlock(transformed, corners, &clip_test_mtx, 8);
    memset(codes, 0, sizeof(codes));
    for (i = 0; i < 8; i++) {
      CLIP_CODE(codes[i], transformed[i], far_clip);
    }
    if ((codes[0] & codes[1] & codes[2] & codes[3] & codes[4] & codes[5] &
         codes[6] & codes[7]) != 0) {
      return 0;
    }
    return (codes[0] | codes[1] | codes[2] | codes[3] | codes[4] | codes[5] |
            codes[6] | codes[7]) != 0
               ? 2
               : 1;
  } else {
    u32 *outcode = clip_outcode_workspace_prefix;
    ClipCornerBlocks[0].x[0] = min->x;
    ClipCornerBlocks[0].y[0] = min->y;
    ClipCornerBlocks[0].z[0] = min->z;
    ClipCornerBlocks[0].x[1] = max->x;
    ClipCornerBlocks[0].y[1] = max->y;
    ClipCornerBlocks[0].z[1] = max->z;
    ClipCornerBlocks[0].x[2] = min->x;
    ClipCornerBlocks[0].y[2] = min->y;
    ClipCornerBlocks[0].z[2] = max->z;
    ClipCornerBlocks[0].x[3] = max->x;
    ClipCornerBlocks[0].y[3] = max->y;
    ClipCornerBlocks[0].z[3] = min->z;
    ClipCornerBlocks[1].x[0] = min->x;
    ClipCornerBlocks[1].y[0] = max->y;
    ClipCornerBlocks[1].z[0] = min->z;
    ClipCornerBlocks[1].x[1] = min->x;
    ClipCornerBlocks[1].y[1] = max->y;
    ClipCornerBlocks[1].z[1] = max->z;
    ClipCornerBlocks[1].x[2] = max->x;
    ClipCornerBlocks[1].y[2] = min->y;
    ClipCornerBlocks[1].z[2] = min->z;
    ClipCornerBlocks[1].x[3] = max->x;
    ClipCornerBlocks[1].y[3] = min->y;
    ClipCornerBlocks[1].z[3] = max->z;
    PCVecMtxTransformClipBlocks(ClipTransformedBlocks, ClipCornerBlocks,
                                &clip_test_mtx, 8, outcode);
    if ((clip_outcode_workspace_prefix[0] & clip_outcode_workspace_prefix[1] &
         clip_outcode_workspace_prefix[2] & clip_outcode_workspace_prefix[3] &
         clip_outcode_workspace_prefix[4] & clip_outcode_workspace_prefix[5] &
         clip_outcode_workspace_prefix[6] & clip_outcode_workspace_prefix[7]) !=
        0) {
      return 0;
    }
    return (clip_outcode_workspace_prefix[0] |
            clip_outcode_workspace_prefix[1] |
            clip_outcode_workspace_prefix[2] |
            clip_outcode_workspace_prefix[3] |
            clip_outcode_workspace_prefix[4] |
            clip_outcode_workspace_prefix[5] |
            clip_outcode_workspace_prefix[6] |
            clip_outcode_workspace_prefix[7]) != 0
               ? 2
               : 1;
  }
}

// GLOBAL: LEGOBATMAN 0x029d1278
extern f32 g_unk029d1278;

// FUNCTION: LEGOBATMAN 0x006f2ae0
void Unk_006f2ae0(i32 value) { PCClipExtentsEnabled = value; }

struct Unk006f2af0CameraState {
  NUCAMERA camera;
  NUMTX view;
  NUMTX projection;
  NUMTX screen;
  NUMTX view_projection;
  NUMTX view_projection_scissor;
  NUMTX view_projection_viewport;
  NUMTX viewport;
  NUMTX view_projection_screen;
  NUMTX projection_screen;
  i32 effects;
  f32 zx;
  f32 zy;
  f32 zxs;
  f32 zys;
  char pad2c0[0x150];
};

// GLOBAL: LEGOBATMAN 0x029df990
Unk006f2af0CameraState CameraSavedStates[16];
// GLOBAL: LEGOBATMAN 0x029f3fb4
extern i32 g_unk029f3fb4;
// GLOBAL: LEGOBATMAN 0x029f3fb0
extern i32 g_unk029f3fb0;
// GLOBAL: LEGOBATMAN 0x029e3c6c
f32 g_unk029e3c6c;
// GLOBAL: LEGOBATMAN 0x029e6408
i32 g_unk029e6408;
// GLOBAL: LEGOBATMAN 0x029e6514
int nuspecial_nshadowlights;
// GLOBAL: LEGOBATMAN 0x029edb70
NUMTX VisibilityPrimaryPlaneMatrix;
// GLOBAL: LEGOBATMAN 0x029edbf0
NUMTX VisibilityAlternateWorldMatrix;
// GLOBAL: LEGOBATMAN 0x029edc30
NUMTX VisibilityAlternatePlaneMatrix;
// GLOBAL: LEGOBATMAN 0x029edc84
nulight_s *nuspecial_shadowlights[4];
i32 NuLgtLaserCnt;
// GLOBAL: LEGOBATMAN 0x029edc9c
f32 g_unk029edc9c;
// GLOBAL: LEGOBATMAN 0x029ee7a0
unsigned char QuatPushes[4];
// GLOBAL: LEGOBATMAN 0x029ee7b0
NUMTX VisibilityPrimaryWorldMatrix;
// GLOBAL: LEGOBATMAN 0x029ee850
int nuspecial_shadowLightClipOverrides[4];
// GLOBAL: LEGOBATMAN 0x029ee860
i32 NuRndrStopUpdate;
// GLOBAL: LEGOBATMAN 0x029f1880
u32 g_unk029f1880;
// GLOBAL: LEGOBATMAN 0x029f188c
NUVEC NuRndrDebRangeInv;
u32 NuPostEffectInitialisedFlags;
// GLOBAL: LEGOBATMAN 0x029f1964
int nuspecial_shadowLightHaveClipOverrides;
// GLOBAL: LEGOBATMAN 0x029f1968
NUVEC g_NumtlUnk_29f1968[8];
// GLOBAL: LEGOBATMAN 0x029f19d4
i32 g_unk029f19d4;
i32 NuLgtArcLaserCnt;
// GLOBAL: LEGOBATMAN 0x029f1a20
NUMTX VisibilityAlternateAbsoluteMatrix;
// GLOBAL: LEGOBATMAN 0x009a7090
extern NUMTX g_unk009a7090;
// GLOBAL: LEGOBATMAN 0x009a70d0
extern NUMTX g_unk009a70d0;
// GLOBAL: LEGOBATMAN 0x009a7110
extern NUMTX g_unk009a7110;

// FUNCTION: LEGOBATMAN 0x006f2af0
void FUN_006f2af0(i32 handle) {
  i32 index = handle - 1;
  if (index < g_unk029f3fb4) {
    Unk006f2af0CameraState *state = &CameraSavedStates[index];
    global_camera = state->camera;
    (*(NUMTX *)&g_unk009a6ed0) = state->view;
    g_unk009a6f10 = state->projection;
    *(NUMTX *)((u8 *)&(*(numtx_s *)&(&g_unk009a6f50)->f_0[64])) =
        state->screen;
    g_unk009a6fd0 = state->view_projection;
    vpc_sci_mtx = state->view_projection_scissor;
    vpc_vport_mtx = state->view_projection_viewport;
    g_unk009a7090 = state->viewport;
    g_unk009a70d0 = state->view_projection_screen;
    g_unk009a7110 = state->projection_screen;
    g_unk029f3fb0 = state->effects;
    zx = state->zx;
    zy = state->zy;
    g_unk029e3c6c = state->zxs;
    g_unk029edc9c = state->zys;
    NuAtan2D(-global_camera.mtx.m20, -global_camera.mtx.m22);
  }
}

// FUNCTION: LEGOBATMAN 0x006f2c20
u8 *Unk_006f2c20(void) {
  return ((u8 *)&(*(numtx_s *)&(&g_unk009a6f50)->f_0[64]));
}

// FUNCTION: LEGOBATMAN 0x006f2c30
void NuMtxSetPerspectiveUnk(f32 *m, f32 fov, f32 aspect, f32 n, f32 f) {
  fov = (f32)((f64)fov * 0.5);
  i32 angle = (i32)((f64)fov * 10430.3779296875);
  fov = NuSinApprox(angle + 0x4000);
  fov = fov / NuSinApprox(angle);
  f = f / (f - n);
  f32 cot = fov;
  f32 q = f;
  memset(m, 0, 0x40);
  m[0] = cot * aspect;
  m[5] = cot;
  m[10] = q;
  m[11] = 1.0f;
  m[14] = -q * n;
  f32 *g = (f32 *)&g_unk009a6f10;
  g[0] *= g_unk029d1278;
  g[5] *= g_unk00b0bab0;
  g[8] = g_unk00b1bf6c;
  g[9] = g_unk00b0baf8;
}

// FUNCTION: LEGOBATMAN 0x006f2d00
void NuMtxSetOrthoUnk(f32 *m, f32 a, f32 b, f32 n, f32 f) {
  f32 r = 1.0f / (f - n);
  f32 q = n;
  n = r;
  m[0] = (f32)(2.0 / a);
  m[4] = 0.0f;
  m[8] = 0.0f;
  m[12] = 0.0f;
  m[1] = 0.0f;
  f = a * b;
  m[5] = 2.0f / f;
  m[9] = 0.0f;
  m[13] = 0.0f;
  m[2] = 0.0f;
  m[6] = 0.0f;
  m[10] = n;
  m[14] = -q * r;
  m[3] = 0.0f;
  m[7] = 0.0f;
  m[11] = 0.0f;
  m[15] = 1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2d80
i32 NuCameraClipTestExtentsDefault(NUVEC *min, NUVEC *max) {
  return NuCameraClipTestExtents(min, max, (numtx_s *)NuCameraGetClippingMtx(),
                                 0.0f, 0);
}

struct Unk006f2db0Obj {
  char pad[0x1f4];
  i32 f1f4;
  i32 pad1f8;
  i32 f1fc;
};

// FUNCTION: LEGOBATMAN 0x006f2db0
i32 Unk_006f2db0(Unk006f2db0Obj *obj) {
  if (obj->f1f4 >= 4) {
    return obj->f1fc != 0;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2dd0
NUHGOBJ_EVAL *fun_00604b80(VARIPTR *buffer, char *name) {
  VARIPTR end;
  end.addr = 0xffffffff;
  return (NUHGOBJ_EVAL *)NuGHGRead(name, buffer, end);
}

#define NUHGOBJ_POI_NO_JOINT 0xff

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2df0
void NuHGobjPOILocalMtxFromIX(NUHGOBJ_EVAL *object, u8 index, NUMTX *joints,
                              NUMTX *result) {
  NUHGOBJ_POI *poi = &object->points[index];
  if (poi->joint_index == NUHGOBJ_POI_NO_JOINT) {
    *result = poi->matrix;
  } else {
    NuMtxMulVU0(result, &poi->matrix, &joints[poi->joint_index]);
  }
}

// FUNCTION: LEGOBATMAN 0x006f2e40
void Unk_006f2e40(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2e50
extern "C" i32 NuHGobjRndr(NUHGOBJ_EVAL *object, NUMTX *matrix, i32 count,
                           i16 *layers) {
  __declspec(align(16)) NUMTX matrices[256];
  NuHGobjEval(object, 0, NULL, matrices);
  return NuHGobjRndrMtxDwa((Unk73ab20Hier *)object, matrix, count, layers,
                           matrices, NULL, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2ea0
extern "C" NUHGOBJ_POI *NuHGobjGetPOI(NUHGOBJ_EVAL *object, u8 index) {
  if (index < object->point_index_count) {
    index = object->point_index_map[index];
    if (index != 0xff) {
      return &object->points[index];
    }
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f2ee0
i32 fun_00604c90(void) { return 16; }

struct Unk006f2ef0Elem {
  char pad0[0x90];
};

struct Unk006f2ef0 {
  Unk006f2ef0Elem *At(i32 index);
};

// FUNCTION: LEGOBATMAN 0x006f2ef0
Unk006f2ef0Elem *Unk006f2ef0::At(i32 index) {
  return (Unk006f2ef0Elem *)this + index;
}

struct Unk006f2f00 {
  u32 f0;
  u32 f4;
  Unk006f2f00(u32 a, u32 b);
  bool SameF4(const Unk006f2f00 &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f2f00
Unk006f2f00::Unk006f2f00(u32 a, u32 b) {
  f0 = b;
  f4 = a;
}

// FUNCTION: LEGOBATMAN 0x006f2f20
bool Unk006f2f00::SameF4(const Unk006f2f00 &other) const {
  return f4 == other.f4;
}

struct Unk006f2f40 {
  u32 f0;
  u32 f4;
  Unk006f2f40(const Unk006f2f40 &other);
};

// FUNCTION: LEGOBATMAN 0x006f2f40
Unk006f2f40::Unk006f2f40(const Unk006f2f40 &other) {
  f0 = other.f0;
  f4 = other.f4;
}

struct Unk006f2f60 {
  u32 f0;
  u32 f4;
  Unk006f2f60(u32 a, u32 b);
  bool SameF4(const Unk006f2f60 &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f2f60
Unk006f2f60::Unk006f2f60(u32 a, u32 b) {
  f0 = b;
  f4 = a;
}

// FUNCTION: LEGOBATMAN 0x006f2f80
bool Unk006f2f60::SameF4(const Unk006f2f60 &other) const {
  return f4 == other.f4;
}

struct Unk006f2fa0 {
  u32 f0;
  u32 f4;
  Unk006f2fa0(const Unk006f2fa0 &other);
};

// FUNCTION: LEGOBATMAN 0x006f2fa0
Unk006f2fa0::Unk006f2fa0(const Unk006f2fa0 &other) {
  f0 = other.f0;
  f4 = other.f4;
}

extern "C" void _invalid_parameter_noinfo(void);
extern "C" void __cdecl _invalid_parameter_noinfo(void);
void operator delete(void *p);

namespace std {
template <class T> T *_Allocate(unsigned int n, T *);
}

struct Pair8 {
  u32 a;
  u32 b;
};

struct Unk_006fbf20_s {
  u8 unk_00[0x4];
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  i32 field_0c; // 0xc
  Unk_006fbf20_s();
};

struct Unk_006fbf30_s {
  u8 unk_00[0x4];
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  i32 field_0c; // 0xc
  Unk_006fbf30_s();
};

struct POST_SHADER_PROGRAM {
  u32 vertex_shader;
  u32 pixel_shader;
  u32 pad8[2];
};

struct POST_SHADER_PROGRAM_POOL {
  POST_SHADER_PROGRAM programs[64];
  u8 occupied[8];
  i32 cursor;
  POST_SHADER_PROGRAM *Allocate(void);
  POST_SHADER_PROGRAM_POOL *ResetPrograms();
  i32 IsProgramOccupied(i32 index);
  void SetProgramOccupied(i32 index, bool set);
};

// GLOBAL: LEGOBATMAN 0x029dd988
static POST_SHADER_PROGRAM_POOL PostShaderProgramPool;

// The shaders that the filters use, with the token stream that each was
// compiled from. Mac: POST_VERTEX_SHADER_CACHE_ENTRY; the other's name follows
// it.
struct POST_VERTEX_SHADER_CACHE_ENTRY {
  void *shader;
  const u32 *tokens;
  void *Get() const {
    if (shader) {
      return shader;
    }
    return 0;
  }
};

struct POST_PIXEL_SHADER_CACHE_ENTRY {
  void *shader;
  const u32 *tokens;
  void *Get() const {
    if (shader) {
      return shader;
    }
    return 0;
  }
};

// GLOBAL: LEGOBATMAN 0x029dddb0
static std::vector<POST_VERTEX_SHADER_CACHE_ENTRY> PostVertexShaderCache;
// GLOBAL: LEGOBATMAN 0x029dddc0
static std::vector<POST_PIXEL_SHADER_CACHE_ENTRY> PostPixelShaderCache;

// SYNTHETIC: LEGOBATMAN 0x006f2fc0 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::capacity

// SYNTHETIC: LEGOBATMAN 0x006f2fe0 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::size

// SYNTHETIC: LEGOBATMAN 0x006f3000 std::allocator<POST_VERTEX_SHADER_CACHE_ENTRY>::allocator(void)

// SYNTHETIC: LEGOBATMAN 0x006f3010 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::capacity

// SYNTHETIC: LEGOBATMAN 0x006f3030 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::size

// SYNTHETIC: LEGOBATMAN 0x006f3050 std::allocator<POST_PIXEL_SHADER_CACHE_ENTRY>::allocator(void)

// SYNTHETIC: LEGOBATMAN 0x006f3060 std::_Vector_const_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::operator*

// SYNTHETIC: LEGOBATMAN 0x006f3090 std::_Vector_const_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::operator==

// SYNTHETIC: LEGOBATMAN 0x006f30c0 std::_Vector_const_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::operator*

// SYNTHETIC: LEGOBATMAN 0x006f30f0 std::_Vector_const_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::operator==

// SYNTHETIC: LEGOBATMAN 0x006f3120 std::allocator<POST_VERTEX_SHADER_CACHE_ENTRY>::allocator(std::allocator<POST_VERTEX_SHADER_CACHE_ENTRY> const &)

// SYNTHETIC: LEGOBATMAN 0x006f3130 std::allocator<POST_VERTEX_SHADER_CACHE_ENTRY>::deallocate

// SYNTHETIC: LEGOBATMAN 0x006f3140 std::allocator<POST_PIXEL_SHADER_CACHE_ENTRY>::allocator(std::allocator<POST_PIXEL_SHADER_CACHE_ENTRY> const &)

// SYNTHETIC: LEGOBATMAN 0x006f3150 std::allocator<POST_PIXEL_SHADER_CACHE_ENTRY>::deallocate

// SYNTHETIC: LEGOBATMAN 0x006f3160 std::_Vector_const_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::operator++

// SYNTHETIC: LEGOBATMAN 0x006f3190 std::_Vector_const_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::operator++

// SYNTHETIC: LEGOBATMAN 0x006f31c0 std::_Ranit<POST_VERTEX_SHADER_CACHE_ENTRY, int, POST_VERTEX_SHADER_CACHE_ENTRY const *, POST_VERTEX_SHADER_CACHE_ENTRY const &>::_Ranit

// SYNTHETIC: LEGOBATMAN 0x006f31d0 std::_Ranit<POST_PIXEL_SHADER_CACHE_ENTRY, int, POST_PIXEL_SHADER_CACHE_ENTRY const *, POST_PIXEL_SHADER_CACHE_ENTRY const &>::_Ranit

// SYNTHETIC: LEGOBATMAN 0x006f31e0 std::allocator<POST_VERTEX_SHADER_CACHE_ENTRY>::max_size

// SYNTHETIC: LEGOBATMAN 0x006f31f0 std::allocator<POST_PIXEL_SHADER_CACHE_ENTRY>::max_size

// SYNTHETIC: LEGOBATMAN 0x006f3200 std::_Vector_const_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::operator-

// SYNTHETIC: LEGOBATMAN 0x006f3230 std::_Vector_const_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::operator-

// SYNTHETIC: LEGOBATMAN 0x006f3260 std::_Vector_const_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::operator+=

// SYNTHETIC: LEGOBATMAN 0x006f32a0 std::_Vector_const_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::operator+=

struct Unk_006f3000_s {
  Unk_006f3000_s *Get();
};

struct Unk_006f3050_s {
  Unk_006f3050_s *Get();
};

struct Unk006f32e0 {
  char pad0[0x900];
  u16 f900;
  u16 pad902;
  u32 f904;
  Unk006f32e0();
};

// FUNCTION: LEGOBATMAN 0x006f32e0
Unk006f32e0::Unk006f32e0() {
  f900 = 0;
  f904 = 0;
}

struct Unk006f3300Item {
  char pad[0x90];
};

struct Unk006f3300Pool {
  Unk006f3300Item items[16];
  i32 Contains(Unk006f3300Item *item);
};

// FUNCTION: LEGOBATMAN 0x006f3300
i32 Unk006f3300Pool::Contains(Unk006f3300Item *item) {
  return (u32)(item - items) > 15 ? 0 : 1;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f3330
POST_SHADER_PROGRAM_POOL *POST_SHADER_PROGRAM_POOL::ResetPrograms() {
  memset(occupied, 0, sizeof(occupied));
  cursor = 0;
  return this;
}

// SYNTHETIC: LEGOBATMAN 0x006f3350 std::_Allocate<POST_VERTEX_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f33b0 std::_Allocate<POST_PIXEL_SHADER_CACHE_ENTRY>

struct Unk006f3410Pool {
  char programs[0x900];
  u8 occupied[8];
  void SetProgramOccupied(i32 index, bool set);
};

// FUNCTION: LEGOBATMAN 0x006f3410
void Unk006f3410Pool::SetProgramOccupied(i32 index, bool set) {
  i32 bit = index & 7;

  if (set) {
    occupied[index >> 3] |= 1 << bit;
  } else {
    occupied[index >> 3] &= ~(1 << bit);
  }
}

// SYNTHETIC: LEGOBATMAN 0x006f3440 std::_Ptr_cat<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f3450 std::_Ptr_cat<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f3460 std::_Fill<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f3490 std::_Iter_random<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f34a0 std::_Move_cat<POST_VERTEX_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f34b0 std::_Fill<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f34e0 std::_Iter_random<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f34f0 std::_Move_cat<POST_PIXEL_SHADER_CACHE_ENTRY *>

struct Unk006f3500Pool {
  char programs[0x900];
  i8 occupied[8];
  i32 IsProgramOccupied(i32 index);
};

// FUNCTION: LEGOBATMAN 0x006f3500
i32 Unk006f3500Pool::IsProgramOccupied(i32 index) {
  return (occupied[index >> 3] >> (index & 7)) & 1;
}

// FUNCTION: LEGOBATMAN 0x006f3520
i32 POST_SHADER_PROGRAM_POOL::IsProgramOccupied(i32 index) {
  return ((i8)occupied[index >> 3] >> (index & 7)) & 1;
}

// FUNCTION: LEGOBATMAN 0x006f3540
void POST_SHADER_PROGRAM_POOL::SetProgramOccupied(i32 index, bool set) {
  i32 bit = index & 7;

  if (set) {
    occupied[index >> 3] |= 1 << bit;
  } else {
    occupied[index >> 3] &= ~(1 << bit);
  }
}

// SYNTHETIC: LEGOBATMAN 0x006f3570 std::_Checked_base<POST_VERTEX_SHADER_CACHE_ENTRY *>(POST_VERTEX_SHADER_CACHE_ENTRY *&, std::_Unchanged_checked_iterator_base_type_tag)

// SYNTHETIC: LEGOBATMAN 0x006f3580 std::_Checked_base<POST_PIXEL_SHADER_CACHE_ENTRY *>(POST_PIXEL_SHADER_CACHE_ENTRY *&, std::_Unchanged_checked_iterator_base_type_tag)

// SYNTHETIC: LEGOBATMAN 0x006f3590 std::_Construct<POST_VERTEX_SHADER_CACHE_ENTRY, POST_VERTEX_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f35b0 std::_Destroy<POST_VERTEX_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f35c0 std::_Construct<POST_PIXEL_SHADER_CACHE_ENTRY, POST_PIXEL_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f35e0 std::_Destroy<POST_PIXEL_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f35f0 std::_Copy_backward_opt<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *, std::forward_iterator_tag>

// SYNTHETIC: LEGOBATMAN 0x006f3620 std::_Copy_backward_opt<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *, std::forward_iterator_tag>

typedef struct Unk_006f3570_s {
  i32 value; // 0x0
} Unk_006f3570_t;

typedef struct Unk_006f3580_s {
  i32 value; // 0x0
} Unk_006f3580_t;

static inline void SetAmbientIntensity_006f3650(const NUVEC *colour) {
  render_state.ambient_intensity.x = colour->x;
  render_state.ambient_intensity.y = colour->y;
  render_state.ambient_intensity.z = colour->z;
  ++render_state.global_id;
  ++render_state.lights_id;
  render_state.light_packet_cache = 0;
}

// FUNCTION: LEGOBATMAN 0x006f3650
static void PcSetAmbientLight(const NUVEC *colour) {
  (*(NUVEC *)&PCGlobalLightingState) = *colour;
  SetAmbientIntensity_006f3650(colour);
}

struct Unk006f36b0 {
  f32 m[16];
  void Reset();
};

// FUNCTION: LEGOBATMAN 0x006f36b0
void Unk006f36b0::Reset() { NuMtxCopyInline(m, ((f32 *)&vumtx_identity)); }

// Keeps PcSetAmbientLight alive and static until its caller is in this file.
void Unk_InlineUser_006f3650(const NUVEC *colour) { PcSetAmbientLight(colour); }

struct Unk006f36c0 {
  char pad0[4];
  u16 m4;
  u16 m6;
  i32 Get4() const;
  i32 Get6() const;
};

// FUNCTION: LEGOBATMAN 0x006f36c0
i32 Unk006f36c0::Get4() const { return m4; }

// FUNCTION: LEGOBATMAN 0x006f36d0
i32 Unk006f36c0::Get6() const { return m6; }

struct Unk006f36e0 {
  void SetFilter(i32 first, i32 second, i32 third);
};

// FUNCTION: LEGOBATMAN 0x006f36e0
void Unk006f36e0::SetFilter(i32 first, i32 second, i32 third) {
  PCGraphicsEffectTextureSetFilterFields((nueffecttex_s *)this, first, second,
                                         third);
}

struct Unk006f3700 {
  void SetWrap(i32 first, i32 second);
};

// FUNCTION: LEGOBATMAN 0x006f3700
void Unk006f3700::SetWrap(i32 first, i32 second) {
  PCGraphicsEffectTextureSetWrapFields((nueffecttex_s *)this, first, second);
}

// FUNCTION: LEGOBATMAN 0x006f3720
void FUN_006f3720(void) {
  memset(g_unk00b10ad8, 0, sizeof(g_unk00b10ad8));
  for (int i = 0; i != 32; i++) {
    g_unk0299656c[i] = 0;
    FUN_006e4dd0(&g_unk00b10ad8[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x006f3770
void FUN_006f3770(void) {
  for (i32 i = 0; i != 32; ++i) {
    g_unk0299656c[i] = 0;
    NuEffectTexDestroy(&g_unk00b10ad8[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x006f37b0
extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage) {
  nueffecttex_s *tex = NuEffectTexAlloc();
  format &= ~0x30;
  switch (format) {
  case 0:
    break;
  case 1:
    break;
  default:
    NuErrorUnk006e40d0("");
    return 0;
  }
  FUN_006e4eb0(tex, width, height, levels, format, 0, usage);
  return tex;
}

// GLOBAL: LEGOBATMAN 0x029dd080
Unk006f6a30Pool g_Unk029dd080;

static inline i32 Contains006f3890(Unk006f6a30Item *record) {
  i32 index = record - g_Unk029dd080.items;
  return index >= 0 && index < 16;
}

// FUNCTION: LEGOBATMAN 0x006f3830
nueffecttex_s *FUN_006f3830(i32 tex_id) {
  nueffecttex_s *tex = NuEffectTexAlloc();
  FUN_006e5060(tex, tex_id);
  return tex;
}

// FUNCTION: LEGOBATMAN 0x006f3890
nueffecttex_s *FUN_006f3890(i32 tex_id) {
  Unk006f6a30Item *texture = (Unk006f6a30Item *)NuTextureGetDimensions(tex_id);
  if (!Contains006f3890(texture)) {
    return NULL;
  }
  return texture->target;
}

static __forceinline nueffecttex_s *MakeFx6f38d0(u32 div, i32 levels,
                                                 i32 usage) {
  u32 h = d3dCore.pp.BackBufferHeight / div;
  u32 w = d3dCore.pp.BackBufferWidth / div;
  nueffecttex_s *tex = NuEffectTexAlloc();
  FUN_006e4eb0(tex, w, h, levels, 1, 0, usage);
  tex->flags = (tex->flags & 0xffffdbff) | 0x1b00;
  return tex;
}

static __forceinline i32 Unk_ScreenUsage6f38d0(void) {
  i32 usage;
  i32 m = d3dCore.pp.BackBufferFormat;
  if (m == d3dCore.f744_744) {
    usage = 0xd;
  } else if (m == d3dCore.f74c) {
    usage = 0xf;
  } else {
    switch (m) {
    case 0x15:
    case 0x16:
      usage = 2;
      break;
    case 0x4b:
      usage = 4;
      break;
    default:
      NuErrorUnk006e40d0("");
      usage = 0;
      break;
    }
  }
  return usage;
}

// FUNCTION: LEGOBATMAN 0x006f38d0
nueffecttex_s *Unk006f38d0(u32 div, i32 levels) {
  return MakeFx6f38d0(div, levels, Unk_ScreenUsage6f38d0());
}

// FUNCTION: LEGOBATMAN 0x006f3990
nueffecttex_s *Unk006f3990(u32 div, i32 levels, i32 usage) {
  u32 h = d3dCore.pp.BackBufferHeight / div;
  u32 w = d3dCore.pp.BackBufferWidth / div;
  nueffecttex_s *tex = NuEffectTexAlloc();
  FUN_006e4eb0(tex, w, h, levels, 1, 0, usage);
  tex->flags = (tex->flags & 0xffffdbff) | 0x1b00;
  return tex;
}

// FUNCTION: LEGOBATMAN 0x006f3a10
nueffecttex_s *Unk006f3a10(i32 w, i32 h, i32 levels) {
  i32 usage = Unk_ScreenUsage6f38d0();
  nueffecttex_s *tex = NuEffectTexAlloc();
  FUN_006e4eb0(tex, w, h, levels, 1, 0, usage);
  tex->flags = (tex->flags & 0xffffdbff) | 0x1b00;
  return tex;
}

// FUNCTION: LEGOBATMAN 0x006f3ad0
void PCGraphicsResizeEffectTextureToScreen(nueffecttex_s *texture, u32 divisor,
                                           i32 levels) {
  PCGraphicsResizeEffectTexture(texture, d3dCore.pp.BackBufferWidth / divisor,
                                d3dCore.pp.BackBufferHeight / divisor, levels);
}

// FUNCTION: LEGOBATMAN 0x006f3b00
void Unk_006f3b00(nueffecttex_s *texture, i32 width, i32 height, i32 levels) {
  PCGraphicsResizeEffectTexture(texture, width, height, levels);
}

// FUNCTION: LEGOBATMAN 0x006f3b10
static void PCGraphicsBindStageTexture(u32 stage, nueffecttex_s *texture) {
  if (texture != 0) {
    const u32 *tuple = &texture->flags;
    if (PCDeviceSamplerInvalidation[stage][0] != tuple[0] ||
        PCDeviceSamplerInvalidation[stage][1] != tuple[1]) {
      PCGraphicsSetSamplerTuple(stage, tuple);
    }
    PCDeviceSetTexture(stage, texture->resource);
  } else {
    PCDeviceSetTexture(stage, 0);
  }
}

// Keeps PCGraphicsBindStageTexture alive, emitted out-of-line with the
// original's convention (stage->esi, texture->edi), until its real callers
// (0x6f7b30/0x6f87d0/0x6f9060/0x6f9820) are matched.
void Unk_InlineUser_006f3b10(u32 stage, nueffecttex_s *texture) {
  PCGraphicsBindStageTexture(stage, texture);
}

// Probably NuMotionAccumFilterGen's destructor.
struct Unk_006f3b60 : NuPostFilter {
  virtual ~Unk_006f3b60();
};

// FUNCTION: LEGOBATMAN 0x006f3b60
Unk_006f3b60::~Unk_006f3b60() {}

// FUNCTION: LEGOBATMAN 0x006f3b70
void NuMainFilter::initTextureResources(i32 width, i32 height) {
  if (g_PCSettings.use_hires)
    NuMainFilterGen::initTextureResources(width, height);
  attachment.AttachTex2D(g_unk029dcc08, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x006f3bb0
void NuMainFilter::destroyTextureResources() {
  if (g_PCSettings.use_hires)
    NuMainFilterGen::destroyTextureResources();
  attachment.Reset();
}

u8 g_pc_surface_registry_init;

// FUNCTION: LEGOBATMAN 0x006f3bd0
PC_EFFECT_SURFACE::PC_EFFECT_SURFACE() {
  texture = 0;
  owns_texture = 0;
  surface = 0;
  level = 0;
  face = 0;
  width = 0;
  height = 0;
  registry_index = -1;
  Reset();
  if (g_pc_surface_registry_init == 0) {
    memset(PcSurfaceRegistry, 0, sizeof(PcSurfaceRegistry));
    g_pc_surface_registry_init = 1;
  }
  for (i32 i = 0; i != 256; i++) {
    if (PcSurfaceRegistry[i] == NULL) {
      PcSurfaceRegistry[i] = this;
      registry_index = (i16)i;
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f3c50
PC_EFFECT_SURFACE::~PC_EFFECT_SURFACE() {
  Reset();
  PcSurfaceRegistry[registry_index] = NULL;
}

// FUNCTION: LEGOBATMAN 0x006f3c70
NuProcessColourFilter::NuProcessColourFilter() {}

// FUNCTION: LEGOBATMAN 0x006f3c90
NuProcessColourFilter::~NuProcessColourFilter() {}

// SYNTHETIC: LEGOBATMAN 0x006f3ca0 NuProcessColourFilter::`scalar deleting destructor'
// FUNCTION: LEGOBATMAN 0x006f3cc0
NuSSAOFilter::NuSSAOFilter() {
  sample_count = 8;
  for (i32 i = 0; i != sample_count; i++) {
    f32 angle = i * 0.7853982f;
    samples[i].x = cosf(angle);
    samples[i].y = sinf(angle);
    samples[i].w = samples[i].z = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x006f3d50
NuSSAOFilter::~NuSSAOFilter() {}

// SYNTHETIC: LEGOBATMAN 0x006f3d60 NuSSAOFilter::`scalar deleting destructor'
#define D3DRS_FOGTABLEMODE 35
#define D3DRS_FOGENABLE 28
// GLOBAL: LEGOBATMAN 0x029dccb4
extern i32 PCFogEnabled;

struct VtxElem {
  unsigned short stream;
  unsigned short offset;
  unsigned char type;
  unsigned char method;
  unsigned char usage;
  unsigned char usage_index;
};

void FUN_006f4b90(void);
void Unk_006ea580(i32 *width, i32 *height);
// GLOBAL: LEGOBATMAN 0x008933b0
extern const u32 g_unk008933b0[] = {
    0xfffe0300, 0x0053fffe, 0x42415443, 0x0000001c, 0x00000117, 0xfffe0300,
    0x00000007, 0x0000001c, 0x20000100, 0x00000110, 0x000000a8, 0x00c80002,
    0x03220001, 0x000000b4, 0x00000000, 0x000000c4, 0x00c90002, 0x03260001,
    0x000000b4, 0x00000000, 0x000000ce, 0x00000002, 0x00020004, 0x000000d8,
    0x00000000, 0x000000e8, 0x002d0002, 0x00b60001, 0x000000b4, 0x00000000,
    0x000000f6, 0x000c0002, 0x00320003, 0x000000d8, 0x00000000, 0x000000fe,
    0x00100002, 0x00420004, 0x000000d8, 0x00000000, 0x00000104, 0x00270002,
    0x009e0001, 0x000000b4, 0x00000000, 0x61505356, 0x736d6172, 0xababab00,
    0x00030001, 0x00040001, 0x00000001, 0x00000000, 0x61505356, 0x736d6172,
    0x69760032, 0x72507765, 0xab006a6f, 0x00030003, 0x00040004, 0x00000001,
    0x00000000, 0x735f7376, 0x65657263, 0x7a69536e, 0x73760065, 0x6569765f,
    0x6f770077, 0x00646c72, 0x6c726f77, 0x6d614364, 0x00736f50, 0x335f7376,
    0x4d00305f, 0x6f726369, 0x74666f73, 0x29522820, 0x534c4820, 0x6853204c,
    0x72656461, 0x6d6f4320, 0x656c6970, 0x2e392072, 0x392e3931, 0x312e3934,
    0x00343031, 0x05000051, 0xa00f0004, 0xc0400000, 0x41100000, 0xc1100000,
    0x40400000, 0x05000051, 0xa00f0005, 0x40c00000, 0xc1400000, 0x00000000,
    0x38d1b717, 0x05000051, 0xa00f0006, 0x3f800000, 0x40400000, 0xc0400000,
    0x3f000000, 0x05000051, 0xa00f0007, 0x3f800000, 0x40000000, 0x00000000,
    0x00000000, 0x0200001f, 0x80000000, 0x900f0000, 0x0200001f, 0x80010000,
    0x900f0001, 0x0200001f, 0x80020000, 0x900f0002, 0x0200001f, 0x80030000,
    0x900f0003, 0x0200001f, 0x80040000, 0x900f0004, 0x0200001f, 0x80050000,
    0x900f0005, 0x0200001f, 0x80000000, 0xe00f0000, 0x0200001f, 0x80000005,
    0xe0070001, 0x0200001f, 0x80010005, 0xe00f0002, 0x0200001f, 0x80020005,
    0xe0070003, 0x0200001f, 0x80030005, 0xe0070004, 0x0200001f, 0x80040005,
    0xe00f0005, 0x0200001f, 0x80050005, 0xe00f0006, 0x0200001f, 0x80060005,
    0xe00f0007, 0x03000005, 0x80070000, 0xa0550006, 0x90e40002, 0x03000002,
    0x80080000, 0xa0000006, 0x91000000, 0x03000005, 0x80010001, 0x80ff0000,
    0x80ff0000, 0x03000005, 0x80020001, 0x80000001, 0x90000000, 0x03000005,
    0x80010001, 0x80ff0000, 0x80000001, 0x03000005, 0x80070000, 0x80e40000,
    0x80550001, 0x04000004, 0x80070000, 0x90e40001, 0x80000001, 0x80e40000,
    0x03000005, 0x80070001, 0xa0550006, 0x90e40003, 0x03000005, 0x80080001,
    0x90000000, 0x90000000, 0x03000005, 0x80010002, 0x80ff0000, 0x80ff0001,
    0x04000004, 0x80070000, 0x80e40001, 0x80000002, 0x80e40000, 0x03000005,
    0x80010001, 0x80ff0001, 0x90000000, 0x03000005, 0x800f0002, 0x80ff0001,
    0xa0e40004, 0x04000004, 0x80070001, 0x90e40004, 0x80000001, 0x80e40000,
    0x03000002, 0x80070000, 0x81d20001, 0xa0d20027, 0x03000008, 0x80010003,
    0x80e40000, 0x80e40000, 0x02000007, 0x80010003, 0x80000003, 0x02000006,
    0xe0080006, 0x80000003, 0x03000005, 0x80070000, 0x80e40000, 0x80000003,
    0x02000001, 0x80080001, 0xa0000006, 0x03000009, 0x80010003, 0x80e40001,
    0xa0e40003, 0x02000006, 0x80010003, 0x80000003, 0x03000009, 0x80020003,
    0x80e40001, 0xa0e40000, 0x03000009, 0x80040003, 0x80e40001, 0xa0e40001,
    0x03000005, 0x80030003, 0x80000003, 0x80e90003, 0x02000001, 0x80010004,
    0x90000000, 0x03000005, 0x80080001, 0x80000004, 0x90ff0004, 0x04000004,
    0x80080000, 0x90ff0003, 0x80ff0000, 0x80ff0001, 0x03000005, 0x80080000,
    0x80ff0000, 0x90550000, 0x03000008, 0x80080001, 0x90e40005, 0x90e40005,
    0x02000007, 0x80080001, 0x80ff0001, 0x03000005, 0x80070004, 0x80ff0001,
    0x90d20005, 0x04000012, 0x80070005, 0xa05500c8, 0x80e40004, 0x80e40000,
    0x04000004, 0x800f0002, 0x90000000, 0xa0840005, 0x80e40002, 0x03000002,
    0x80030000, 0x80e40002, 0xa0e60006, 0x03000005, 0x80070004, 0x80550000,
    0x90e40002, 0x04000004, 0x80070000, 0x90e40001, 0x80000000, 0x80e40004,
    0x04000004, 0x80070000, 0x90e40003, 0x80aa0002, 0x80e40000, 0x04000004,
    0x80070000, 0x90e40004, 0x80ff0002, 0x80e40000, 0x02000024, 0x80070002,
    0x80e40000, 0x03000005, 0x80070000, 0x80e40005, 0x80c90002, 0x04000004,
    0x80070000, 0x80d20005, 0x80d20002, 0x81e40000, 0x02000024, 0x80070004,
    0x80e40000, 0x04000004, 0x80070005, 0x80e40004, 0x81ff0000, 0x80e40001,
    0x02000001, 0x80080005, 0xa0000006, 0x03000009, 0x80010000, 0x80e40005,
    0xa0e40003, 0x02000006, 0x80010000, 0x80000000, 0x03000009, 0x80020000,
    0x80e40005, 0xa0e40000, 0x03000009, 0x80040000, 0x80e40005, 0xa0e40001,
    0x04000004, 0x80030000, 0x80e90000, 0x80000000, 0x81e40003, 0x03000005,
    0x80030000, 0x80e40000, 0xa0e4002d, 0x03000005, 0x80030000, 0x80e40000,
    0xa0ff0006, 0x03000005, 0x80030000, 0x80e40000, 0x80e40000, 0x03000002,
    0x80010000, 0x80550000, 0x80000000, 0x02000007, 0x80010000, 0x80000000,
    0x02000006, 0x80010000, 0x80000000, 0x0300000b, 0x80010000, 0x80000000,
    0xa0ff0005, 0x03000005, 0x80120000, 0x80000000, 0xa00000c9, 0x0300000a,
    0x80010000, 0x80000000, 0xa0000006, 0x04000012, 0x80040000, 0x90000000,
    0xa0ff00c8, 0xa0aa00c8, 0x03000005, 0xe0080005, 0x80550000, 0x80aa0000,
    0x03000008, 0xe0010001, 0x80e40002, 0xa0e4000c, 0x03000008, 0xe0020001,
    0x80e40002, 0xa0e4000d, 0x03000008, 0xe0040001, 0x80e40002, 0xa0e4000e,
    0x03000008, 0xe0010002, 0x80e40004, 0xa0e4000c, 0x03000008, 0xe0020002,
    0x80e40004, 0xa0e4000d, 0x03000008, 0xe0040002, 0x80e40004, 0xa0e4000e,
    0x02000006, 0x80010000, 0x80000000, 0x03000002, 0x80020000, 0x81000000,
    0xa0000006, 0x04000004, 0x80010000, 0xa05500c8, 0x80550000, 0x80000000,
    0x03000005, 0x80010000, 0x80ff0000, 0x80000000, 0x04000004, 0x80070000,
    0x80e40004, 0x81000000, 0x80e40001, 0x02000001, 0x80080000, 0xa0000006,
    0x03000009, 0xe0010003, 0x80e40000, 0xa0e4000c, 0x03000009, 0xe0020003,
    0x80e40000, 0xa0e4000d, 0x03000009, 0xe0040003, 0x80e40000, 0xa0e4000e,
    0x03000008, 0xe0010004, 0x90e40005, 0xa0e4000c, 0x03000008, 0xe0020004,
    0x90e40005, 0xa0e4000d, 0x03000008, 0xe0040004, 0x90e40005, 0xa0e4000e,
    0x03000009, 0x80010001, 0x80e40000, 0xa0e40010, 0x03000009, 0x80040001,
    0x80e40000, 0xa0e40012, 0x03000009, 0x80080001, 0x80e40000, 0xa0e40013,
    0x03000009, 0x80020001, 0x80e40000, 0xa0e40011, 0x03000009, 0x80010000,
    0x80e40001, 0xa0e40000, 0x03000009, 0x80020000, 0x80e40001, 0xa0e40001,
    0x03000009, 0x80040000, 0x80e40001, 0xa0e40002, 0x03000009, 0x80080000,
    0x80e40001, 0xa0e40003, 0x02000001, 0xe0080002, 0x80550001, 0x02000001,
    0xe00f0000, 0x80e40000, 0x02000001, 0xe00f0007, 0x80e40000, 0x04000004,
    0xe0070005, 0x90c40000, 0xa0e40007, 0xa0ca0007, 0x02000001, 0xe0010006,
    0x90ff0001, 0x02000001, 0xe0020006, 0x90ff0002, 0x02000001, 0xe0040006,
    0x90ff0003, 0x0000ffff};
// GLOBAL: LEGOBATMAN 0x00894a68
extern const u32 g_unk00894a68[] = {
    0xffff0300, 0x0139fffe, 0x42415443, 0x0000001c, 0x000004ad, 0xffff0300,
    0x0000001f, 0x0000001c, 0x20000100, 0x000004a6, 0x00000288, 0x00d30002,
    0x034e0001, 0x00000294, 0x00000000, 0x000002a4, 0x00d40002, 0x03520001,
    0x00000294, 0x00000000, 0x000002ae, 0x00d50002, 0x03560001, 0x00000294,
    0x00000000, 0x000002b8, 0x00da0002, 0x036a0001, 0x00000294, 0x00000000,
    0x000002c8, 0x00000003, 0x00020001, 0x000002d8, 0x00000000, 0x000002e8,
    0x00050003, 0x00160001, 0x000002d8, 0x00000000, 0x000002f5, 0x00060003,
    0x001a0001, 0x00000304, 0x00000000, 0x00000314, 0x00d60002, 0x035a0003,
    0x0000031c, 0x00000000, 0x0000032c, 0x00310002, 0x00c60001, 0x00000294,
    0x00000000, 0x00000341, 0x002d0002, 0x00b60001, 0x00000294, 0x00000000,
    0x0000034f, 0x00cc0002, 0x03320001, 0x00000364, 0x00000000, 0x00000374,
    0x00ca0002, 0x032a0001, 0x00000364, 0x00000000, 0x00000380, 0x00ce0002,
    0x033a0001, 0x00000364, 0x00000000, 0x00000395, 0x00cd0002, 0x03360001,
    0x00000364, 0x00000000, 0x000003a7, 0x00cb0002, 0x032e0001, 0x00000364,
    0x00000000, 0x000003b2, 0x001d0002, 0x00760001, 0x00000294, 0x00000000,
    0x000003be, 0x001e0002, 0x007a0001, 0x00000294, 0x00000000, 0x000003ca,
    0x001f0002, 0x007e0001, 0x00000294, 0x00000000, 0x000003d6, 0x00200002,
    0x00820001, 0x00000294, 0x00000000, 0x000003e5, 0x00210002, 0x00860001,
    0x00000294, 0x00000000, 0x000003f4, 0x00220002, 0x008a0001, 0x00000294,
    0x00000000, 0x00000403, 0x001c0002, 0x00720001, 0x00000294, 0x00000000,
    0x00000415, 0x00510002, 0x01460001, 0x00000294, 0x00000000, 0x00000425,
    0x00520002, 0x014a0001, 0x00000294, 0x00000000, 0x00000435, 0x00530002,
    0x014e0001, 0x00000294, 0x00000000, 0x00000445, 0x00540002, 0x01520001,
    0x00000294, 0x00000000, 0x00000458, 0x00550002, 0x01560001, 0x00000294,
    0x00000000, 0x0000046b, 0x00560002, 0x015a0001, 0x00000294, 0x00000000,
    0x0000047e, 0x00020003, 0x000a0001, 0x000002d8, 0x00000000, 0x0000048b,
    0x00040003, 0x00120001, 0x000002d8, 0x00000000, 0x00000499, 0x00030003,
    0x000e0001, 0x000002d8, 0x00000000, 0x61505350, 0x736d6172, 0xababab00,
    0x00030001, 0x00040001, 0x00000001, 0x00000000, 0x61505350, 0x736d6172,
    0x53500032, 0x61726150, 0x0033736d, 0x65525350, 0x63656c66, 0x72615074,
    0x00736d61, 0x65736162, 0x6669645f, 0x65745f66, 0xabab0078, 0x000c0004,
    0x00010001, 0x00000001, 0x00000000, 0x74706564, 0x75625f68, 0x72656666,
    0x66696400, 0x766e6566, 0x7865745f, 0xababab00, 0x000e0004, 0x00010001,
    0x00000001, 0x00000000, 0x4d766e65, 0xab007874, 0x00030003, 0x00040004,
    0x00000001, 0x00000000, 0x705f7366, 0x656a6f72, 0x6f697463, 0x61705f6e,
    0x736d6172, 0x5f736600, 0x65726373, 0x69536e65, 0x6b00657a, 0x65736142,
    0x69626d41, 0x43746e65, 0x756f6c6f, 0xabab0072, 0x00030001, 0x00030001,
    0x00000001, 0x00000000, 0x7361426b, 0x6c6f4365, 0x0072756f, 0x706e496b,
    0x70537475, 0x6c756365, 0x6f437261, 0x72756f6c, 0x69546b00, 0x626d4170,
    0x746e6569, 0x6f6c6f43, 0x6b007275, 0x43706954, 0x756f6c6f, 0x696c0072,
    0x43746867, 0x726f6c6f, 0x696c0030, 0x43746867, 0x726f6c6f, 0x696c0031,
    0x43746867, 0x726f6c6f, 0x696c0032, 0x50746867, 0x7469736f, 0x306e6f69,
    0x67696c00, 0x6f507468, 0x69746973, 0x00316e6f, 0x6867696c, 0x736f5074,
    0x6f697469, 0x7300326e, 0x656e6563, 0x69626d41, 0x43746e65, 0x726f6c6f,
    0x65707300, 0x67694c63, 0x6f437468, 0x30726f6c, 0x65707300, 0x67694c63,
    0x6f437468, 0x31726f6c, 0x65707300, 0x67694c63, 0x6f437468, 0x32726f6c,
    0x65707300, 0x67694c63, 0x6f507468, 0x69746973, 0x00306e6f, 0x63657073,
    0x6867694c, 0x736f5074, 0x6f697469, 0x7300316e, 0x4c636570, 0x74686769,
    0x69736f50, 0x6e6f6974, 0x70730032, 0x6c756365, 0x745f7261, 0x73007865,
    0x5f667275, 0x63657073, 0x7865745f, 0x70697400, 0x6669645f, 0x65745f66,
    0x73700078, 0x305f335f, 0x63694d00, 0x6f736f72, 0x28207466, 0x48202952,
    0x204c534c, 0x64616853, 0x43207265, 0x69706d6f, 0x2072656c, 0x39312e39,
    0x3934392e, 0x3031312e, 0xabab0034, 0x05000051, 0xa00f0000, 0x3f000000,
    0x3f800000, 0x447a0000, 0x3a83126f, 0x05000051, 0xa00f0001, 0x00000000,
    0x3f800000, 0x3e99999a, 0xbf800000, 0x05000051, 0xa00f0002, 0x3f000000,
    0xbf800000, 0x3f800000, 0x00000000, 0x0200001f, 0x80000005, 0x90070000,
    0x0200001f, 0x80010005, 0x90080001, 0x0200001f, 0x80020005, 0x90070002,
    0x0200001f, 0x80030005, 0x90070003, 0x0200001f, 0x80040005, 0x900b0004,
    0x0200001f, 0x80050005, 0x90030005, 0x0200001f, 0x80060005, 0x900f0006,
    0x0200001f, 0x90000000, 0xa00f0800, 0x0200001f, 0x90000000, 0xa00f0802,
    0x0200001f, 0x90000000, 0xa00f0803, 0x0200001f, 0x90000000, 0xa00f0804,
    0x0200001f, 0x90000000, 0xa00f0805, 0x0200001f, 0x98000000, 0xa00f0806,
    0x02000006, 0x80010000, 0x90ff0006, 0x03000005, 0x80070000, 0x80000000,
    0x90e40006, 0x03000005, 0x80070001, 0x80e40000, 0xa0d00000, 0x02000001,
    0x800f0002, 0xa0e40000, 0x04000004, 0x80010000, 0x80aa0000, 0xa1ff0031,
    0x80550002, 0x02000001, 0x80080001, 0x81550001, 0x03000002, 0x80060000,
    0x80f00001, 0xa0000000, 0x02000001, 0x800f0803, 0x80aa0001, 0x04000004,
    0x80060000, 0xa0f8002d, 0x80000002, 0x80e40000, 0x03000042, 0x800f0001,
    0x80e90000, 0xa0e40805, 0x04000004, 0x80060000, 0x80000001, 0x80aa0002,
    0xa0d000d5, 0x02000006, 0x80010000, 0x80000000, 0x04000004, 0x80010001,
    0xa0000031, 0x80000000, 0x81550000, 0x04000004, 0x800e0001, 0xa0000031,
    0x81000000, 0x80aa0000, 0x04000004, 0x800f0000, 0x80e40001, 0xa0fe00d5,
    0x80ff0002, 0x0300000a, 0x80010001, 0x80ff0000, 0x80000000, 0x01000041,
    0x800f0000, 0x02000024, 0x80070000, 0x90e40000, 0x03000008, 0x80020001,
    0x80e40000, 0xa0e40020, 0x03000008, 0x80040001, 0x80e40000, 0xa0e40021,
    0x03000008, 0x80080001, 0x80e40000, 0xa0e40022, 0x04000004, 0x800e0001,
    0x80e40001, 0x81e40001, 0xa0550000, 0x02000007, 0x80080000, 0x80550001,
    0x02000006, 0x80110002, 0x80ff0000, 0x02000007, 0x80080000, 0x80aa0001,
    0x02000007, 0x80020001, 0x80ff0001, 0x02000006, 0x80120002, 0x80ff0000,
    0x02000006, 0x80140002, 0x80550001, 0x02000001, 0x80040001, 0xa0aa0001,
    0x03000005, 0x80080000, 0x80aa0001, 0xa00000d4, 0x02000024, 0x80070003,
    0x90e40003, 0x03000008, 0x80020001, 0x80e40003, 0xa0e40020, 0x03000008,
    0x80040001, 0x80e40003, 0xa0e40021, 0x03000008, 0x80080001, 0x80e40003,
    0xa0e40022, 0x04000004, 0x80170004, 0x80f90001, 0x80ff0000, 0xa0550000,
    0x0300000b, 0x80070005, 0x80f90001, 0xa0000001, 0x03000005, 0x800e0001,
    0x80900002, 0x80900004, 0x03000005, 0x80070002, 0x80aa0001, 0xa0e4001e,
    0x04000004, 0x80070002, 0xa0e4001d, 0x80550001, 0x80e40002, 0x04000004,
    0x800e0001, 0xa090001f, 0x80ff0001, 0x80900002, 0x03000005, 0x80070002,
    0x80550003, 0xa0e400d7, 0x04000004, 0x80070002, 0xa0e400d6, 0x80000003,
    0x80e40002, 0x04000004, 0x80070002, 0xa0e400d8, 0x80aa0003, 0x80e40002,
    0x03000042, 0x800f0002, 0x80e40002, 0xa0e40806, 0x04000004, 0x800e0001,
    0x80900002, 0xa05500d4, 0x80e40001, 0x02000001, 0x80070002, 0xa0e400ca,
    0x03000002, 0x80070002, 0x81e40002, 0xa0e400cb, 0x04000004, 0x80070002,
    0x90000004, 0x80e40002, 0xa0e400ca, 0x04000004, 0x800f0004, 0x90040005,
    0xa00d0001, 0xa0040001, 0x0300005f, 0x800f0006, 0x80e40004, 0xa0e40800,
    0x0300005f, 0x800f0007, 0x80e40004, 0xa0e40803, 0x0300005f, 0x800f0004,
    0x80e40004, 0xa0e40804, 0x04000012, 0x80070008, 0x90000004, 0x80e40007,
    0x80e40006, 0x03000005, 0x80070002, 0x80e40002, 0x80e40008, 0x02000024,
    0x80070006, 0x90e40002, 0x03000008, 0x80080000, 0x80e40006, 0x80e40003,
    0x03000002, 0x80080002, 0x80ff0000, 0x80ff0000, 0x03000002, 0x80080000,
    0x8cff0000, 0xa0550000, 0x04000004, 0x80070007, 0x80e40003, 0x81ff0002,
    0x80e40006, 0x03000008, 0x80080002, 0x80e40006, 0x80e40000, 0x04000004,
    0x80030003, 0x80e40003, 0xa0000000, 0xa0000000, 0x03000005, 0x80070006,
    0x80550007, 0xa0e400d7, 0x04000004, 0x80070006, 0xa0e400d6, 0x80000007,
    0x80e40006, 0x04000004, 0x80070006, 0xa0e400d8, 0x80aa0007, 0x80e40006,
    0x03000042, 0x800f0006, 0x80e40006, 0xa0e40806, 0x03000005, 0x80070006,
    0x80e40006, 0xa0aa00d4, 0x03000020, 0x80080003, 0x80ff0000, 0xa0ff00d4,
    0x03000005, 0x80070006, 0x80e40006, 0x80ff0003, 0x04000004, 0x800e0001,
    0x80900002, 0x80e40001, 0x80900006, 0x03000008, 0x80010006, 0x80e40000,
    0xa0e40054, 0x03000008, 0x80020006, 0x80e40000, 0xa0e40055, 0x03000008,
    0x80040006, 0x80e40000, 0xa0e40056, 0x03000005, 0x80070000, 0x80ff0002,
    0x80e40006, 0x04000004, 0x80070006, 0x80e40006, 0x81e40006, 0xa0550000,
    0x04000004, 0x80080000, 0x80ff0002, 0x81ff0002, 0xa0550000, 0x02000007,
    0x80080002, 0x80000006, 0x02000006, 0x80110007, 0x80ff0002, 0x02000007,
    0x80080002, 0x80550006, 0x02000007, 0x80080003, 0x80aa0006, 0x02000006,
    0x80120007, 0x80ff0002, 0x02000006, 0x80140007, 0x80ff0003, 0x02000007,
    0x80080000, 0x80ff0000, 0x02000006, 0x80080000, 0x80ff0000, 0x04000004,
    0x80070000, 0x80e40007, 0x80ff0000, 0x80e40000, 0x0300000b, 0x80070006,
    0x80e40000, 0xa0000001, 0x0200000f, 0x80010000, 0x80000006, 0x0200000f,
    0x80020000, 0x80550006, 0x0200000f, 0x80040000, 0x80aa0006, 0x03000005,
    0x80070000, 0x80e40000, 0xa00000d3, 0x0200000e, 0x80010006, 0x80000000,
    0x0200000e, 0x80020006, 0x80550000, 0x0200000e, 0x80040006, 0x80aa0000,
    0x03000005, 0x80070000, 0x80e40005, 0x80e40006, 0x03000005, 0x80070005,
    0x80550000, 0xa0e40052, 0x04000004, 0x800b0000, 0xa0a40051, 0x80000000,
    0x80a40005, 0x04000004, 0x80070000, 0xa0e40053, 0x80aa0000, 0x80f40000,
    0x04000004, 0x80030005, 0x90e10004, 0xa0e40002, 0xa0e80002, 0x03000042,
    0x800f0005, 0x80e40005, 0xa0e40802, 0x03000005, 0x80070005, 0x80e40005,
    0xa0e400ce, 0x03000005, 0x80070004, 0x80e40004, 0x80e40005, 0x04000004,
    0x80070000, 0x80e40004, 0x80e40000, 0x80f90001, 0x02000001, 0x80070004,
    0xa0e400cc, 0x03000002, 0x800e0001, 0x81900004, 0xa09000cd, 0x04000004,
    0x800e0001, 0x90000004, 0x80e40001, 0xa09000cc, 0x03000005, 0x800e0001,
    0x80900008, 0x80e40001, 0x04000004, 0x80070000, 0x80f90001, 0xa0e4001c,
    0x80e40000, 0x03000002, 0x80080000, 0xa00000da, 0x90ff0001, 0x02000006,
    0x80020001, 0xa00000da, 0x03000005, 0x80180000, 0x80ff0000, 0x80550001,
    0x03000020, 0x80020001, 0x80ff0000, 0xa05500da, 0x03000005, 0x80080000,
    0x80550001, 0xa0aa00da, 0x04000058, 0x80020001, 0x90ff0001, 0xa0550001,
    0xa0000001, 0x0300000b, 0x80080002, 0x80550001, 0x80ff0000, 0x03000005,
    0x80070000, 0x80e40000, 0x80ff0002, 0x0300000a, 0x80080002, 0x80000001,
    0xa0550000, 0x02000023, 0x80110001, 0x90550004, 0x03000020, 0x80080003,
    0x80000001, 0xa05500d3, 0x03000002, 0x80010001, 0x81ff0003, 0xa0550000,
    0x03000005, 0x80110001, 0x80000001, 0x90ff0004, 0x03000005, 0x80080000,
    0x80ff0002, 0x80000001, 0x03000002, 0x80010001, 0x81ff0002, 0xa0ff0000,
    0x04000058, 0x800f0800, 0x80000001, 0xa0150001, 0x80e40000, 0x02000001,
    0x80040003, 0xa0550000, 0x04000058, 0x800b0801, 0x80000001, 0xa0600001,
    0x80a40003, 0x04000058, 0x80070802, 0x80000001, 0xa0000001, 0x80e40002,
    0x04000058, 0x80010000, 0x80000001, 0xa0000001, 0xa0550001, 0x02000001,
    0x80040801, 0x80000000, 0x02000001, 0x80080802, 0x80000000, 0x0000ffff};
// GLOBAL: LEGOBATMAN 0x00893be0
extern const u32 g_unk00893be0[] = {
    0xffff0300, 0x0141fffe, 0x42415443, 0x0000001c, 0x000004cc, 0xffff0300,
    0x00000020, 0x0000001c, 0x20000100, 0x000004c5, 0x0000029c, 0x00d30002,
    0x034e0001, 0x000002a8, 0x00000000, 0x000002b8, 0x00d40002, 0x03520001,
    0x000002a8, 0x00000000, 0x000002c2, 0x00d50002, 0x03560001, 0x000002a8,
    0x00000000, 0x000002cc, 0x00da0002, 0x036a0001, 0x000002a8, 0x00000000,
    0x000002dc, 0x00050003, 0x00160001, 0x000002ec, 0x00000000, 0x000002fc,
    0x00060003, 0x001a0001, 0x00000308, 0x00000000, 0x00000318, 0x00000003,
    0x00020001, 0x000002ec, 0x00000000, 0x00000324, 0x00d60002, 0x035a0003,
    0x0000032c, 0x00000000, 0x0000033c, 0x00310002, 0x00c60001, 0x000002a8,
    0x00000000, 0x00000351, 0x002d0002, 0x00b60001, 0x000002a8, 0x00000000,
    0x0000035f, 0x00cc0002, 0x03320001, 0x00000374, 0x00000000, 0x00000384,
    0x00ca0002, 0x032a0001, 0x00000374, 0x00000000, 0x00000390, 0x00ce0002,
    0x033a0001, 0x00000374, 0x00000000, 0x000003a5, 0x00cd0002, 0x03360001,
    0x00000374, 0x00000000, 0x000003b7, 0x00cb0002, 0x032e0001, 0x00000374,
    0x00000000, 0x000003c2, 0x001d0002, 0x00760001, 0x000002a8, 0x00000000,
    0x000003ce, 0x001e0002, 0x007a0001, 0x000002a8, 0x00000000, 0x000003da,
    0x001f0002, 0x007e0001, 0x000002a8, 0x00000000, 0x000003e6, 0x00200002,
    0x00820001, 0x000002a8, 0x00000000, 0x000003f5, 0x00210002, 0x00860001,
    0x000002a8, 0x00000000, 0x00000404, 0x00220002, 0x008a0001, 0x000002a8,
    0x00000000, 0x00000413, 0x00010003, 0x00060001, 0x000002ec, 0x00000000,
    0x00000421, 0x001c0002, 0x00720001, 0x000002a8, 0x00000000, 0x00000433,
    0x00510002, 0x01460001, 0x000002a8, 0x00000000, 0x00000443, 0x00520002,
    0x014a0001, 0x000002a8, 0x00000000, 0x00000453, 0x00530002, 0x014e0001,
    0x000002a8, 0x00000000, 0x00000463, 0x00540002, 0x01520001, 0x000002a8,
    0x00000000, 0x00000476, 0x00550002, 0x01560001, 0x000002a8, 0x00000000,
    0x00000489, 0x00560002, 0x015a0001, 0x000002a8, 0x00000000, 0x0000049c,
    0x00020003, 0x000a0001, 0x000002ec, 0x00000000, 0x000004a9, 0x00030003,
    0x000e0001, 0x000002ec, 0x00000000, 0x000004b7, 0x00040003, 0x00120001,
    0x000002ec, 0x00000000, 0x61505350, 0x736d6172, 0xababab00, 0x00030001,
    0x00040001, 0x00000001, 0x00000000, 0x61505350, 0x736d6172, 0x53500032,
    0x61726150, 0x0033736d, 0x65525350, 0x63656c66, 0x72615074, 0x00736d61,
    0x74706564, 0x75625f68, 0x72656666, 0xababab00, 0x000c0004, 0x00010001,
    0x00000001, 0x00000000, 0x66666964, 0x5f766e65, 0x00786574, 0x000e0004,
    0x00010001, 0x00000001, 0x00000000, 0x66666964, 0x5f657375, 0x00786574,
    0x4d766e65, 0xab007874, 0x00030003, 0x00040004, 0x00000001, 0x00000000,
    0x705f7366, 0x656a6f72, 0x6f697463, 0x61705f6e, 0x736d6172, 0x5f736600,
    0x65726373, 0x69536e65, 0x6b00657a, 0x65736142, 0x69626d41, 0x43746e65,
    0x756f6c6f, 0xabab0072, 0x00030001, 0x00030001, 0x00000001, 0x00000000,
    0x7361426b, 0x6c6f4365, 0x0072756f, 0x706e496b, 0x70537475, 0x6c756365,
    0x6f437261, 0x72756f6c, 0x69546b00, 0x626d4170, 0x746e6569, 0x6f6c6f43,
    0x6b007275, 0x43706954, 0x756f6c6f, 0x696c0072, 0x43746867, 0x726f6c6f,
    0x696c0030, 0x43746867, 0x726f6c6f, 0x696c0031, 0x43746867, 0x726f6c6f,
    0x696c0032, 0x50746867, 0x7469736f, 0x306e6f69, 0x67696c00, 0x6f507468,
    0x69746973, 0x00316e6f, 0x6867696c, 0x736f5074, 0x6f697469, 0x6e00326e,
    0x616d726f, 0x70616d6c, 0x7865745f, 0x65637300, 0x6d41656e, 0x6e656962,
    0x6c6f4374, 0x7300726f, 0x4c636570, 0x74686769, 0x6f6c6f43, 0x73003072,
    0x4c636570, 0x74686769, 0x6f6c6f43, 0x73003172, 0x4c636570, 0x74686769,
    0x6f6c6f43, 0x73003272, 0x4c636570, 0x74686769, 0x69736f50, 0x6e6f6974,
    0x70730030, 0x694c6365, 0x50746867, 0x7469736f, 0x316e6f69, 0x65707300,
    0x67694c63, 0x6f507468, 0x69746973, 0x00326e6f, 0x63657073, 0x72616c75,
    0x7865745f, 0x72757300, 0x69645f66, 0x745f6666, 0x73007865, 0x5f667275,
    0x63657073, 0x7865745f, 0x5f737000, 0x00305f33, 0x7263694d, 0x666f736f,
    0x52282074, 0x4c482029, 0x53204c53, 0x65646168, 0x6f432072, 0x6c69706d,
    0x39207265, 0x2e39312e, 0x2e393439, 0x34303131, 0xababab00, 0x05000051,
    0xa00f0000, 0x3f000000, 0x3f800000, 0x447a0000, 0x3a83126f, 0x05000051,
    0xa00f0001, 0x00000000, 0x3f800000, 0x3e99999a, 0xbf800000, 0x05000051,
    0xa00f0002, 0x3f000000, 0xbf800000, 0x3f800000, 0xbb800000, 0x0200001f,
    0x80000005, 0x90070000, 0x0200001f, 0x80010005, 0x900f0001, 0x0200001f,
    0x80020005, 0x90070002, 0x0200001f, 0x80030005, 0x90070003, 0x0200001f,
    0x80040005, 0x90030004, 0x0200001f, 0x80050005, 0x90030005, 0x0200001f,
    0x80060005, 0x900f0006, 0x0200001f, 0x90000000, 0xa00f0800, 0x0200001f,
    0x90000000, 0xa00f0801, 0x0200001f, 0x90000000, 0xa00f0802, 0x0200001f,
    0x90000000, 0xa00f0803, 0x0200001f, 0x90000000, 0xa00f0804, 0x0200001f,
    0x90000000, 0xa00f0805, 0x0200001f, 0x98000000, 0xa00f0806, 0x02000006,
    0x80010000, 0x90ff0006, 0x03000005, 0x80070000, 0x80000000, 0x90e40006,
    0x03000005, 0x80070001, 0x80e40000, 0xa0d00000, 0x02000001, 0x800f0002,
    0xa0e40000, 0x04000004, 0x80010000, 0x80aa0000, 0xa1ff0031, 0x80550002,
    0x02000001, 0x80080001, 0x81550001, 0x03000002, 0x80060000, 0x80f00001,
    0xa0000000, 0x02000001, 0x800f0803, 0x80aa0001, 0x04000004, 0x80060000,
    0xa0f8002d, 0x80000002, 0x80e40000, 0x03000042, 0x800f0001, 0x80e90000,
    0xa0e40805, 0x04000004, 0x80060000, 0x80000001, 0x80aa0002, 0xa0d000d5,
    0x02000006, 0x80010000, 0x80000000, 0x04000004, 0x80010001, 0xa0000031,
    0x80000000, 0x81550000, 0x04000004, 0x800e0001, 0xa0000031, 0x81000000,
    0x80aa0000, 0x04000004, 0x800f0000, 0x80e40001, 0xa0fe00d5, 0x80ff0002,
    0x0300000a, 0x80010001, 0x80ff0000, 0x80000000, 0x01000041, 0x800f0000,
    0x0300000a, 0x80010000, 0x80000001, 0xa0550000, 0x03000002, 0x80020000,
    0x81000000, 0xa0ff0000, 0x04000058, 0x80040000, 0x80550000, 0xa0000001,
    0xa0550001, 0x04000004, 0x800f0001, 0x90040005, 0xa00d0001, 0xa0040001,
    0x0300005f, 0x800f0002, 0x80e40001, 0xa0e40803, 0x0300005f, 0x800f0001,
    0x80e40001, 0xa0e40804, 0x03000002, 0x80080000, 0x80ff0002, 0xa0ff0002,
    0x03000005, 0x800f0003, 0x80aa0000, 0x80ff0000, 0x01000041, 0x800f0003,
    0x02000024, 0x80070003, 0x90e40000, 0x04000004, 0x80030004, 0x90e10004,
    0xa0e40002, 0xa0e80002, 0x03000042, 0x800f0005, 0x80e40004, 0xa0e40801,
    0x03000002, 0x80080000, 0x80000005, 0xa1000000, 0x03000002, 0x80080000,
    0x80ff0000, 0x80ff0000, 0x03000002, 0x80080001, 0x8cff0000, 0xa0550000,
    0x02000007, 0x80080001, 0x80ff0001, 0x02000006, 0x80080001, 0x80ff0001,
    0x02000024, 0x80070005, 0x90e40001, 0x03000005, 0x80070005, 0x80ff0000,
    0x80e40005, 0x04000004, 0x80070003, 0x80e40003, 0x80ff0001, 0x80e40005,
    0x02000024, 0x80070005, 0x80e40003, 0x03000008, 0x80010003, 0x80e40005,
    0xa0e40020, 0x03000008, 0x80020003, 0x80e40005, 0xa0e40021, 0x03000008,
    0x80040003, 0x80e40005, 0xa0e40022, 0x04000004, 0x80070003, 0x80e40003,
    0x81e40003, 0xa0550000, 0x02000007, 0x80080000, 0x80000003, 0x02000006,
    0x80110006, 0x80ff0000, 0x02000007, 0x80080000, 0x80550003, 0x02000007,
    0x80080001, 0x80aa0003, 0x02000006, 0x80120006, 0x80ff0000, 0x02000006,
    0x80140006, 0x80ff0001, 0x02000001, 0x80040003, 0xa0aa0001, 0x03000005,
    0x80080000, 0x80aa0003, 0xa00000d4, 0x02000024, 0x80070003, 0x90e40003,
    0x03000008, 0x80010007, 0x80e40003, 0xa0e40020, 0x03000008, 0x80020007,
    0x80e40003, 0xa0e40021, 0x03000008, 0x80040007, 0x80e40003, 0xa0e40022,
    0x04000004, 0x80170008, 0x80e40007, 0x80ff0000, 0xa0550000, 0x0300000b,
    0x80070009, 0x80e40007, 0xa0000001, 0x03000005, 0x80070006, 0x80e40006,
    0x80e40008, 0x03000005, 0x80070007, 0x80550006, 0xa0e4001e, 0x04000004,
    0x800b0006, 0xa0a4001d, 0x80000006, 0x80a40007, 0x04000004, 0x80070006,
    0xa0e4001f, 0x80aa0006, 0x80f40006, 0x03000005, 0x80070007, 0x80550003,
    0xa0e400d7, 0x04000004, 0x80070007, 0xa0e400d6, 0x80000003, 0x80e40007,
    0x04000004, 0x80070007, 0xa0e400d8, 0x80aa0003, 0x80e40007, 0x03000042,
    0x800f0007, 0x80e40007, 0xa0e40806, 0x04000004, 0x80070006, 0x80e40007,
    0xa05500d4, 0x80e40006, 0x03000042, 0x800f0007, 0x80e40004, 0xa0e40800,
    0x03000042, 0x800f0004, 0x80e40004, 0xa0e40802, 0x03000005, 0x800f0002,
    0x80e40002, 0x80e40007, 0x02000001, 0x80070007, 0xa0e400ca, 0x03000002,
    0x80070007, 0x81e40007, 0xa0e400cb, 0x04000004, 0x80070007, 0x90000004,
    0x80e40007, 0xa0e400ca, 0x02000001, 0x80080007, 0xa0550000, 0x03000005,
    0x800f0007, 0x80930002, 0x80930007, 0x02000024, 0x80070008, 0x90e40002,
    0x03000008, 0x80080000, 0x80e40008, 0x80e40003, 0x03000002, 0x80080001,
    0x80ff0000, 0x80ff0000, 0x03000002, 0x80080000, 0x8cff0000, 0xa0550000,
    0x04000004, 0x8007000a, 0x80e40003, 0x81ff0001, 0x80e40008, 0x03000008,
    0x80080001, 0x80e40008, 0x80e40005, 0x04000004, 0x80030003, 0x80e40003,
    0xa0000000, 0xa0000000, 0x03000005, 0x80070008, 0x8055000a, 0xa0e400d7,
    0x04000004, 0x80070008, 0xa0e400d6, 0x8000000a, 0x80e40008, 0x04000004,
    0x80070008, 0xa0e400d8, 0x80aa000a, 0x80e40008, 0x03000042, 0x800f0008,
    0x80e40008, 0xa0e40806, 0x03000005, 0x80070008, 0x80e40008, 0xa0aa00d4,
    0x03000020, 0x80080002, 0x80ff0000, 0xa0ff00d4, 0x03000005, 0x80070008,
    0x80e40008, 0x80ff0002, 0x04000004, 0x80070006, 0x80f90007, 0x80e40006,
    0x80e40008, 0x03000005, 0x80070001, 0x80e40001, 0x80e40004, 0x03000005,
    0x80070001, 0x80e40001, 0xa0e400ce, 0x03000008, 0x80010004, 0x80e40005,
    0xa0e40054, 0x03000008, 0x80020004, 0x80e40005, 0xa0e40055, 0x03000008,
    0x80040004, 0x80e40005, 0xa0e40056, 0x03000005, 0x80070005, 0x80ff0001,
    0x80e40004, 0x04000004, 0x80070004, 0x80e40004, 0x81e40004, 0xa0550000,
    0x04000004, 0x80080000, 0x80ff0001, 0x81ff0001, 0xa0550000, 0x02000007,
    0x80080001, 0x80000004, 0x02000006, 0x80110008, 0x80ff0001, 0x02000007,
    0x80080001, 0x80550004, 0x02000007, 0x80080002, 0x80aa0004, 0x02000006,
    0x80120008, 0x80ff0001, 0x02000006, 0x80140008, 0x80ff0002, 0x02000007,
    0x80080000, 0x80ff0000, 0x02000006, 0x80080000, 0x80ff0000, 0x04000004,
    0x80070004, 0x80e40008, 0x80ff0000, 0x80e40005, 0x0300000b, 0x80070005,
    0x80e40004, 0xa0000001, 0x0200000f, 0x80010004, 0x80000005, 0x0200000f,
    0x80020004, 0x80550005, 0x0200000f, 0x80040004, 0x80aa0005, 0x03000005,
    0x80070004, 0x80e40004, 0xa00000d3, 0x0200000e, 0x80010005, 0x80000004,
    0x0200000e, 0x80020005, 0x80550004, 0x0200000e, 0x80040005, 0x80aa0004,
    0x03000005, 0x80070004, 0x80e40009, 0x80e40005, 0x03000005, 0x80070005,
    0x80550004, 0xa0e40052, 0x04000004, 0x800b0004, 0xa0a40051, 0x80000004,
    0x80a40005, 0x04000004, 0x80070004, 0xa0e40053, 0x80aa0004, 0x80f40004,
    0x04000004, 0x80070001, 0x80e40001, 0x80e40004, 0x80e40006, 0x02000001,
    0x80070004, 0xa0e400cc, 0x03000002, 0x80070004, 0x81e40004, 0xa0e400cd,
    0x04000004, 0x80070004, 0x90000004, 0x80e40004, 0xa0e400cc, 0x03000005,
    0x80070002, 0x80e40002, 0x80e40004, 0x04000004, 0x80070001, 0x80e40002,
    0xa0e4001c, 0x80e40001, 0x03000002, 0x80080000, 0xa00000da, 0x90ff0001,
    0x02000006, 0x80080001, 0xa00000da, 0x03000005, 0x80180000, 0x80ff0000,
    0x80ff0001, 0x03000020, 0x80080001, 0x80ff0000, 0xa05500da, 0x03000005,
    0x80080000, 0x80ff0001, 0xa0aa00da, 0x04000058, 0x80080001, 0x90ff0001,
    0xa0550001, 0xa0000001, 0x0300000b, 0x80010002, 0x80ff0001, 0x80ff0000,
    0x03000005, 0x80070001, 0x80e40001, 0x80000002, 0x02000001, 0x80110007,
    0x80000007, 0x04000058, 0x80070802, 0x80550000, 0xa0000001, 0x80f90007,
    0x03000005, 0x80080001, 0x80000000, 0x80000007, 0x04000058, 0x800f0800,
    0x80550000, 0xa0150001, 0x80e40001, 0x02000001, 0x80040003, 0xa0550000,
    0x04000058, 0x800b0801, 0x80550000, 0xa0600001, 0x80a40003, 0x02000001,
    0x80040801, 0x80aa0000, 0x02000001, 0x80080802, 0x80aa0000, 0x0000ffff};
// GLOBAL: LEGOBATMAN 0x00895a20
extern const u32 g_unk00895a20[] = {
    0xffff0300, 0x0025fffe, 0x42415443, 0x0000001c, 0x0000005f, 0xffff0300,
    0x00000001, 0x0000001c, 0x20000100, 0x00000058, 0x00000030, 0x00310002,
    0x00c60001, 0x00000048, 0x00000000, 0x705f7366, 0x656a6f72, 0x6f697463,
    0x61705f6e, 0x736d6172, 0xababab00, 0x00030001, 0x00040001, 0x00000001,
    0x00000000, 0x335f7370, 0x4d00305f, 0x6f726369, 0x74666f73, 0x29522820,
    0x534c4820, 0x6853204c, 0x72656461, 0x6d6f4320, 0x656c6970, 0x2e392072,
    0x392e3931, 0x312e3934, 0x00343031, 0x05000051, 0xa00f0000, 0x3f800000,
    0x3a83126f, 0x00000000, 0x00000000, 0x0200001f, 0x80060005, 0x900c0000,
    0x02000006, 0x80010000, 0x90ff0000, 0x03000005, 0x80010000, 0x80000000,
    0x90aa0000, 0x02000001, 0x80010001, 0xa0000000, 0x04000004, 0x80010000,
    0x80000000, 0xa1ff0031, 0x80000001, 0x02000006, 0x80010000, 0x80000000,
    0x03000005, 0x80010000, 0x80000000, 0xa0000031, 0x03000005, 0x800f0800,
    0x80000000, 0xa0550000, 0x02000001, 0x800f0801, 0xa0aa0000, 0x02000001,
    0x800f0802, 0xa0aa0000, 0x02000001, 0x800f0803, 0xa0aa0000, 0x0000ffff};
// GLOBAL: LEGOBATMAN 0x00895830
extern const u32 g_unk00895830[] = {
    0xffff0300, 0x0031fffe, 0x42415443, 0x0000001c, 0x0000008f, 0xffff0300,
    0x00000002, 0x0000001c, 0x20000100, 0x00000088, 0x00000044, 0x00000003,
    0x00020001, 0x00000050, 0x00000000, 0x00000060, 0x00310002, 0x00c60001,
    0x00000078, 0x00000000, 0x66666964, 0x5f657375, 0x00786574, 0x000c0004,
    0x00010001, 0x00000001, 0x00000000, 0x705f7366, 0x656a6f72, 0x6f697463,
    0x61705f6e, 0x736d6172, 0xababab00, 0x00030001, 0x00040001, 0x00000001,
    0x00000000, 0x335f7370, 0x4d00305f, 0x6f726369, 0x74666f73, 0x29522820,
    0x534c4820, 0x6853204c, 0x72656461, 0x6d6f4320, 0x656c6970, 0x2e392072,
    0x392e3931, 0x312e3934, 0x00343031, 0x05000051, 0xa00f0000, 0x3f000000,
    0xbf800000, 0x3f800000, 0xbb800000, 0x05000051, 0xa00f0001, 0x3a83126f,
    0x00000000, 0x00000000, 0x00000000, 0x0200001f, 0x80040005, 0x90030000,
    0x0200001f, 0x80060005, 0x900c0001, 0x0200001f, 0x90000000, 0xa00f0800,
    0x04000004, 0x80030000, 0x90e10000, 0xa0e40000, 0xa0e80000, 0x03000042,
    0x800f0000, 0x80e40000, 0xa0e40800, 0x03000002, 0x800f0000, 0x80ff0000,
    0xa0ff0000, 0x01000041, 0x800f0000, 0x02000006, 0x80010000, 0x90ff0001,
    0x03000005, 0x80010000, 0x80000000, 0x90aa0001, 0x02000001, 0x80040000,
    0xa0aa0000, 0x04000004, 0x80010000, 0x80000000, 0xa1ff0031, 0x80aa0000,
    0x02000006, 0x80010000, 0x80000000, 0x03000005, 0x80010000, 0x80000000,
    0xa0000031, 0x03000005, 0x800f0800, 0x80000000, 0xa0000001, 0x02000001,
    0x800f0801, 0xa0550001, 0x02000001, 0x800f0802, 0xa0550001, 0x02000001,
    0x800f0803, 0xa0550001, 0x0000ffff};
// GLOBAL: LEGOBATMAN 0x009a18f0
static VtxElem g_unk009a18f0[7] = {{0, 0, 3},           {1, 0, 3, 0, 0, 1},
                                   {1, 16, 3, 0, 0, 2}, {1, 32, 3, 0, 0, 3},
                                   {1, 48, 3, 0, 0, 4}, {1, 64, 3, 0, 0, 5},
                                   {255, 0, 17}};
struct Unk006e92e0Geom;
// GLOBAL: LEGOBATMAN 0x029f1b08
static void *g_unk029f1b08;
// GLOBAL: LEGOBATMAN 0x029f1b0c
void *g_unk029f1b0c;
struct PC_DYNAMIC_GEOMETRY;
struct Unk006e9c90Arg;
// GLOBAL: LEGOBATMAN 0x029f1b20
static void *g_unk029f1b20;
// GLOBAL: LEGOBATMAN 0x029f1b24
static void *g_unk029f1b24;
// GLOBAL: LEGOBATMAN 0x029f1b28
static void *g_unk029f1b28;
// GLOBAL: LEGOBATMAN 0x029f1b2c
static void *g_unk029f1b2c;
// GLOBAL: LEGOBATMAN 0x029f1b30
static void *g_unk029f1b30;
// GLOBAL: LEGOBATMAN 0x029f1b34
static void *g_unk029f1b34;

struct Unk6f3d80Fx {
  char pad0[0x20];
  u32 flags;
};

// GLOBAL: LEGOBATMAN 0x009a227c
static f32 g_unk009a227c = 1.0f;
f32 g_unk009a2288 = 0.5f;
f32 g_unk009a2284 = 12.0f;
f32 g_unk009a2280 = 0.99f;
// GLOBAL: LEGOBATMAN 0x029de3c8
static char g_unk029de3c8;

struct Unk6f87d0Sampler {
  u32 low : 8;
  u32 address_u : 3; // 8
  u32 pad11 : 6;
  u32 min_filter : 3; // 17
};

// saga's GRAPHICS_SAMPLER_FILTER_PAIR: mag and mip stored as one field
struct Unk6f87d0FilterPair {
  u32 : 20;
  u32 mag_mip_filter : 6; // 20
};

static __forceinline void SetStageFilter6f87d0(nueffecttex_s *texture, u32 min,
                                               u32 mag) {
  ((Unk6f87d0Sampler *)&texture->flags)->min_filter = min;
  ((Unk6f87d0FilterPair *)&texture->flags)->mag_mip_filter = mag;
}

struct Unk6f87d0AddressV {
  u32 : 11;
  u32 address_v : 3; // 11
};

static __forceinline void SetStageAddress6f87d0(nueffecttex_s *texture, u32 u,
                                                u32 v) {
  ((Unk6f87d0Sampler *)&texture->flags)->address_u = u;
  ((Unk6f87d0AddressV *)&texture->flags)->address_v = v;
}

// PCGraphicsBindStageTexture (0x006f3b10) as the blur inlines it.
static __forceinline void BindStage6f7080(u32 stage, nueffecttex_s *texture) {
  const u32 *tuple = &texture->flags;
  if (PCDeviceSamplerInvalidation[stage][0] != tuple[0] ||
      PCDeviceSamplerInvalidation[stage][1] != tuple[1]) {
    PCGraphicsSetSamplerTuple(stage, tuple);
  }
  PCDeviceSetTexture(stage, texture->resource);
}

static __forceinline void BindStageChecked6f7080(u32 stage,
                                                 nueffecttex_s *texture) {
  if (texture != 0) {
    BindStage6f7080(stage, texture);
  } else {
    PCDeviceSetTexture(stage, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006f3d80
void NuEdgeAAFilter::render() {
  nueffecttex_s *tex = d3dCore.render_textures[0];
  f32 c[8];
  d3dCore.FUN_0052b150((char *)&attachment, (enum _D3DTEXTUREFILTERTYPE)2);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e7020(program);
  {
    i32 w = 0;
    i32 h = 0;
    Unk_006ea580(&w, &h);
    c[0] = g_unk009a2288 / (f32)(u32)w;
    c[1] = g_unk009a2288 / (f32)(u32)h;
  }
  c[2] = g_unk009a2284;
  c[3] = (f32)(g_unk029de3c8 == 0);
  c[4] = g_unk009a2280;
  c[5] = g_unk009a227c;
  c[6] = 0.0f;
  c[7] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0, c, 2);
  SetStageFilter6f87d0(g_unk029dcc08, 2, 2);
  BindStageChecked6f7080(0, tex);
  d3dCore.FUN_0052b200();
  PCDeviceSetTexture(0, 0);
}

// FUNCTION: LEGOBATMAN 0x006f3f00
i32 FUN_006f3f00(void) {
  g_movieGrabThreads.f_0 = 1;
  (*(void **)&g_unk029f1b04) = 0;
  g_unk029f1b08 = 0;
  g_unk029f1b0c = 0;
  (*(void **)&g_unk029f1b14) = 0;
  (*(void **)&g_unk029f1b18) = 0;
  g_unk029f1b1c = 0;
  g_unk029f1b20 = 0;
  g_unk029f1b28 = 0;
  g_unk029f1b24 = 0;
  g_unk029f1b2c = 0;
  g_unk029f1b30 = 0;
  g_unk029f1b34 = 0;
  g_nuInstSurfGeomUnk029f1b38 = 0;
  g_nuInstSurfGeomUnk029f1b3c = 0;
  g_nuInstSurfGeomUnk029f1b38 = Unk006f3990(1, 1, 10);
  g_nuInstSurfGeomUnk029f1b3c = Unk006f3990(1, 1, 4);
  PCDeviceCreateVertexShader((const unsigned long *)g_unk008933b0,
                             (IDirect3DVertexShader9 **)&g_unk029f1b20);
  PCDeviceCreatePixelShader((const unsigned long *)g_unk00894a68,
                            (IDirect3DPixelShader9 **)&g_unk029f1b24);
  PCDeviceCreatePixelShader((const unsigned long *)g_unk00893be0,
                            (IDirect3DPixelShader9 **)&g_unk029f1b28);
  PCDeviceCreatePixelShader((const unsigned long *)g_unk00895a20,
                            (IDirect3DPixelShader9 **)&g_unk029f1b2c);
  PCDeviceCreatePixelShader((const unsigned long *)g_unk00895830,
                            (IDirect3DPixelShader9 **)&g_unk029f1b30);
  PCDeviceCreateVertexDeclaration(
      (const _D3DVERTEXELEMENT9 *)g_unk009a18f0,
      (IDirect3DVertexDeclaration9 **)&g_unk029f1b34);
  return 1;
}

struct Unk006f4920Arg {
  char pad0[4];
  i32 count;
  u32 count2;
};

// GLOBAL: LEGOBATMAN 0x029f1b10
i32 g_unk029f1b10;
// GLOBAL: LEGOBATMAN 0x029f3ec8
extern i32 g_unk029f3ec8;

static inline void Unk006f3fe0Scale(NUVEC &o, const NUVEC &a, f32 scale) {
  o.x = a.x * scale;
  o.y = a.y * scale;
  o.z = a.z * scale;
}

static inline void Unk006f3fe0Add(NUVEC &o, const NUVEC &a, const NUVEC &b) {
  o.x = a.x + b.x;
  o.y = a.y + b.y;
  o.z = a.z + b.z;
}

struct Unk006f3fe0Vec {
  NUVEC xyz;
  f32 w;
};

// Mac: class VuVec (16 bytes, 16-aligned), as far as it is used here.
struct __declspec(align(16)) Unk006f3fe0VecA : Unk006f3fe0Vec {
  Unk006f3fe0VecA() {}
  Unk006f3fe0VecA operator+(const Unk006f3fe0VecA &other) const {
    Unk006f3fe0VecA sum;
    Unk006f3fe0Add(sum.xyz, xyz, other.xyz);
    return sum;
  }
  Unk006f3fe0VecA operator*(f32 scale) const {
    Unk006f3fe0VecA product;
    Unk006f3fe0Scale(product.xyz, xyz, scale);
    return product;
  }
};

struct Unk006f3fe0Record {
  Unk006f3fe0Vec rows[3];
  f32 u, v;
  NUVEC weights;
  u8 bones[3];
  u8 unknown_47;
};

struct Unk006f3fe0Morph {
  u32 count;
  u32 unknown_04;
  Unk006f3fe0Vec *vectors;
};

struct Unk006f3fe0Source {
  char pad0[0xc];
  u32 morph_sets;
  char pad10[4];
  Unk006f3fe0Record *records;
  Unk006f3fe0Morph *morphs;
};

struct Unk006f3fe0Out {
  Unk006f3fe0Vec rows[4];
};

struct Unk006f3fe0Job {
  i32 unknown_00;
  u32 begin;
  u32 end;
  i32 done;
};

static inline NUMTX *Unk006f3fe0Bone(NUMTX *palette, NUMTX *identity, u8 bone) {
  return bone < 0xff ? &palette[bone] : identity;
}

static inline void Unk006f3fe0Rotate(Unk006f3fe0VecA &o,
                                     const Unk006f3fe0Vec &v, const NUMTX &m) {
  f32 x = (v.xyz.x * m.m00) + (v.xyz.y * m.m10) + (v.xyz.z * m.m20);
  f32 y = (v.xyz.x * m.m01) + (v.xyz.y * m.m11) + (v.xyz.z * m.m21);
  o.xyz.z = (v.xyz.x * m.m02) + (v.xyz.y * m.m12) + (v.xyz.z * m.m22);
  o.xyz.x = x;
  o.xyz.y = y;
}

// FUNCTION: LEGOBATMAN 0x006f3fe0
i32 __stdcall FUN_006f3fe0(void *a) {
  Unk006f3fe0Job *job = (Unk006f3fe0Job *)a;
  __declspec(align(16)) NUMTX identity;
  i32 morph_count;

  NuMtxCopyInline((f32 *)&identity, ((f32 *)&vumtx_identity));
  morph_count = 0;
  if (g_unk029f1b0c != 0 &&
      ((Unk006f3fe0Source *)((void *)g_unk029f1b04))->morph_sets > 0) {
    morph_count = ((Unk006f3fe0Source *)((void *)g_unk029f1b04))->morphs->count;
  }
  for (u32 i = job->begin; i < job->end; ++i) {
    Unk006f3fe0Record *input =
        &((Unk006f3fe0Source *)((void *)g_unk029f1b04))->records[i];
    if (morph_count == 0 && input->bones[0] == 0xff &&
        input->bones[1] == 0xff && input->bones[2] == 0xff) {
      g_unk029f3ecc[i].rows[0] = input->rows[0];
      g_unk029f3ecc[i].rows[1] = input->rows[1];
      g_unk029f3ecc[i].rows[2] = input->rows[2];
      g_unk029f3ecc[i].rows[3].xyz.x = input->u;
      g_unk029f3ecc[i].rows[3].xyz.y = input->v;
      g_unk029f3ecc[i].rows[3].xyz.z = 0.0f;
      g_unk029f3ecc[i].rows[3].w = 0.0f;
    } else {
      Unk006f3fe0Vec point = input->rows[0];
      for (i32 j = 0; j < morph_count; ++j) {
        NUVEC delta;
        Unk006f3fe0Morph *morph =
            ((Unk006f3fe0Source *)((void *)g_unk029f1b04))->morphs;
        Unk006f3fe0Vec *target = morph->vectors;
        f32 weight = (*(f32 **)g_unk029f1b0c)[j + 2];
        NuVecScale(&delta, &target[i * morph_count + j].xyz, weight);
        NuVecAdd(&point.xyz, &point.xyz, &delta);
      }
      NUMTX *palette = (NUMTX *)g_unk029f1b08;
      NUMTX *matrices[3];
      matrices[0] = Unk006f3fe0Bone(palette, &identity, input->bones[0]);
      matrices[1] = Unk006f3fe0Bone(palette, &identity, input->bones[1]);
      matrices[2] = Unk006f3fe0Bone(palette, &identity, input->bones[2]);
      NUVEC *position = &point.xyz;
      const NUVEC &weights = input->weights;
      Unk006f3fe0VecA t0;
      Unk006f3fe0VecA t1;
      Unk006f3fe0VecA t2;
      NuVecMtxTransform(&t0.xyz, position, matrices[0]);
      NuVecMtxTransform(&t1.xyz, position, matrices[1]);
      NuVecMtxTransform(&t2.xyz, position, matrices[2]);
      g_unk029f3ecc[i].rows[0] =
          t0 * weights.x + t1 * weights.y + t2 * weights.z;
      g_unk029f3ecc[i].rows[3].xyz.x = input->u;
      g_unk029f3ecc[i].rows[3].xyz.y = input->v;
      g_unk029f3ecc[i].rows[3].xyz.z = 0.0f;
      g_unk029f3ecc[i].rows[3].w = 0.0f;
      if (g_unk029f1b10) {
        g_unk029f3ecc[i].rows[1].xyz.x = 0.0f;
        g_unk029f3ecc[i].rows[1].xyz.y = 0.0f;
        g_unk029f3ecc[i].rows[1].xyz.z = 0.0f;
        g_unk029f3ecc[i].rows[1].w = 0.0f;
        g_unk029f3ecc[i].rows[2].xyz.x = 0.0f;
        g_unk029f3ecc[i].rows[2].xyz.y = 0.0f;
        g_unk029f3ecc[i].rows[2].xyz.z = 0.0f;
        g_unk029f3ecc[i].rows[2].w = 0.0f;
      } else {
        Unk006f3fe0Rotate(t0, input->rows[1], *matrices[0]);
        Unk006f3fe0Rotate(t1, input->rows[1], *matrices[1]);
        Unk006f3fe0Rotate(t2, input->rows[1], *matrices[2]);
        g_unk029f3ecc[i].rows[1] =
            t0 * weights.x + t1 * weights.y + t2 * weights.z;
        Unk006f3fe0Rotate(t0, input->rows[2], *matrices[0]);
        Unk006f3fe0Rotate(t1, input->rows[2], *matrices[1]);
        Unk006f3fe0Rotate(t2, input->rows[2], *matrices[2]);
        g_unk029f3ecc[i].rows[2] =
            t0 * weights.x + t1 * weights.y + t2 * weights.z;
      }
    }
  }
  job->done = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006f4920
bool FUN_006f4920(Unk006f4920Arg *arg, void *b, void *c, bool d) {
  if (arg->count > g_unk029f3ec8 || g_unk029f3ecc == 0) {
    NuErrorUnk006e40d0("");
    return false;
  }
  (*(void **)&g_unk029f1b04) = arg;
  g_unk029f1b08 = b;
  g_unk029f1b0c = c;
  g_unk029f1b10 = d;
  NuMovieGrabRunThreads(0, arg->count, 200, FUN_006f3fe0);
  if (d) {
    Unk006e94b0Arg j;
    j.index = 0;
    j.start = 0;
    j.end = arg->count2;
    j.done = -1;
    FUN_006e92e0(&j);
    j.index = 0;
    j.start = 0;
    j.end = arg->count;
    j.done = -1;
    FUN_006e94b0(&j);
  }
  return true;
}

// FUNCTION: LEGOBATMAN 0x006f49e0
void FUN_006f49e0(i32 mode) {
  switch (mode) {
  case 1:
    d3dCore.FUN_0052ddc0(0);
    break;
  case 2:
    d3dCore.FUN_0052ddc0(1);
    break;
  case 3:
    d3dCore.FUN_0052d040();
    break;
  default:
    NuErrorUnk006e40d0("");
    break;
  }
  g_unk029dcc24 = mode;
  {
    i32 width = 0;
    i32 height = 0;
    Unk_006ea580(&width, &height);
    g_nutex_viewport.MinZ = 0.0f;
    g_nutex_viewport.MaxZ = 1.0f;
    g_nutex_viewport.X = 0;
    g_nutex_viewport.Y = 0;
    g_nutex_viewport.Width = width;
    g_nutex_viewport.Height = height;
  }
  NuVpSubmit(&g_nutex_viewport);
}

struct UnkIBufVtbl {
  void *pad0[2];
  u32(__stdcall *Release)(UnkIBuf *self);
  void *pad3[8];
  i32(__stdcall *Lock)(UnkIBuf *self, u32 offset, u32 size, void **data,
                       u32 flags);
  i32(__stdcall *Unlock)(UnkIBuf *self);
};

// GLOBAL: LEGOBATMAN 0x029dcc48
static UnkIBuf *g_unk029dcc48;

static __inline void SetVp6f4a80(i32 x, i32 y, i32 w, i32 h) {
  g_nutex_viewport.MinZ = 0.0f;
  g_nutex_viewport.X = x;
  g_nutex_viewport.MaxZ = 1.0f;
  g_nutex_viewport.Y = y;
  g_nutex_viewport.Width = w;
  g_nutex_viewport.Height = h;
  NuVpSubmit(&g_nutex_viewport);
}

// Also inlined into NuPostFilter::blurSM1.
static __forceinline void SetTargets6f4a80(nueffecttex_s *color,
                                           nueffecttex_s *depth, u32 level) {
  CD3DCore *core = &d3dCore;
  if (color) {
    color->f30 = ((u32)nuapi.frame_count);
    g_unk029dddd0.AttachTex2D(color, level, 0);
    core->FUN_0052d130(&g_unk029dddd0, 0);
  } else {
    core->FUN_0052d130(0, 0);
  }
  if (depth) {
    if (depth->format == 2) {
      core->FUN_0052b020();
    } else {
      g_unk029ddd94.AttachTex2D(depth, level, 0);
      core->SetDepthSurfaceFrom(&g_unk029ddd94);
    }
  } else {
    core->SetDepthSurfaceFrom(0);
  }
  if (g_unk029dcc24 != 4) {
    core->FUN_0052d130(0, 1);
    core->FUN_0052d130(0, 2);
    core->FUN_0052d130(0, 3);
  }
  g_unk029dcc28 = color;
  g_unk029dcc2c = depth;
  if (color) {
    SetVp6f4a80(0, 0, color->width, color->height);
  } else if (depth) {
    SetVp6f4a80(0, 0, depth->width, depth->height);
  }
  g_unk029dcc24 = 4;
}

// FUNCTION: LEGOBATMAN 0x006f4a80
void FUN_006f4a80(nueffecttex_s *color, nueffecttex_s *depth, u32 level) {
  SetTargets6f4a80(color, depth, level);
}

// FUNCTION: LEGOBATMAN 0x006f4b90
void FUN_006f4b90(void) {
  u16 *indices;
  i32 i;
  u32 base;

  if (g_unk029dcc44 != 0) {
    g_unk029dcc44->vtbl->Release(g_unk029dcc44);
    g_unk029dcc44 = 0;
  }
  if (g_unk029dcc48 != 0) {
    g_unk029dcc48->vtbl->Release(g_unk029dcc48);
    g_unk029dcc48 = 0;
  }
  PCDeviceReleaseTexture((IDirect3DBaseTexture9 **)&g_unk029dcc44);
  MovieGrab_CreateQuadVB();
  PCDeviceCreateIndexBuffer(0xc000, 0, 0x65, 1, (void **)&g_unk029dcc48, 0);
  if (g_unk029dcc48->vtbl->Lock(g_unk029dcc48, 0, 0, (void **)&indices, 0) <
      0) {
    return;
  }
  base = 0;
  for (i = 0; i < 0x1000; ++i) {
    *indices++ = (u16)base;
    *indices++ = (u16)(base + 1);
    *indices++ = (u16)(base + 2);
    *indices++ = (u16)base;
    *indices++ = (u16)(base + 2);
    *indices++ = (u16)(base + 3);
    base += 4;
  }
  g_unk029dcc48->vtbl->Unlock(g_unk029dcc48);
}

// FUNCTION: LEGOBATMAN 0x006f4c90
void FUN_006f4c90(int a, int b) {
  VtxElem elems[2] = {{0, 0, 2, 0, 0, 0}, {0xff, 0, 0x11, 0, 0, 0}};
  PCDeviceCreateVertexDeclaration(
      (const _D3DVERTEXELEMENT9 *)elems,
      (IDirect3DVertexDeclaration9 **)&g_unk029dcc40);
  MovieGrab_CreateQuadVB();
  FUN_006f4b90();
  FUN_00725880((u32 *)a, b);
}

// FUNCTION: LEGOBATMAN 0x006f4d00
extern "C" i32 NuRndrSetAmbientLightSpecular(const NUVEC4 *colour) {
  render_state.global_specular = colour->w;
  (*(NUVEC *)&PCGlobalLightingState) = *(const NUVEC *)colour;
  render_state.ambient_intensity.x = colour->x;
  render_state.ambient_intensity.y = colour->y;
  render_state.ambient_intensity.z = colour->z;
  render_state.global_id += 1;
  render_state.lights_id += 1;
  render_state.light_packet_cache = 0;
  return 0;
}

struct RndrListState {
  u8 pad0[0xa];
  u16 id0a;
  i32 global_id; // 0x0c
  u16 id10;
  u8 pad12[6];
  u16 id18;
  u16 id1a;
  u16 id1c;
  u16 id1e;
  u16 id20;
};


struct Unk006f4d60Blk {
  u32 w[8];
};

void *FUN_006eb4c0(RndrGlobal *g);
void *DisplayListBuildVertexGroupPacket(void *unused);
struct Blk8;
// GLOBAL: LEGOBATMAN 0x029f1920
Unk_029f1920_s g_unk029f1920;
struct PartScene_s;

struct PartList_s {
  PartScene_s *scene; // 0x0
  i32 material_id; // 0x4
  RndrListState *state; // 0x8
  u8 pad_c[0x14 - 0xc];
  Unk006f16d0Cmd *mtl_last; // 0x14
  u8 *dynamic_geometry; // 0x18
  u8 pad_1c[0x24 - 0x1c];
  u8 *items; // 0x24
};

// FUNCTION: LEGOBATMAN 0x006f4d60
void FUN_006f4d60(PartList_s *list_in, void *global_in) {
  PartList_s *list = (PartList_s *)list_in;
  RndrGlobal *global = (RndrGlobal *)global_in;
  if (global == 0) {
    return;
  }
  if (list->state->global_id == global->global_id) {
    return;
  }
  if (list->state->id10 != global->id10) {
    if (global->cache24 == 0) {
      global->cache24 = FUN_006eb4c0(global);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0x94, global->cache24);
    list->state->id10 = global->id10;
  }
  if (list->state->id18 != global->id18) {
    if (global->cache1f0 == 0) {
      DLMtx projection;
      Unk006f16d0Cursor *cursor;
      f32 *viewport;
      memset(&projection.m[1], 0, sizeof(projection) - sizeof(f32));
      projection.m[0] = global->proj_m00;
      projection.m[5] = global->proj_m11;
      projection.m[10] = global->proj_m22;
      projection.m[11] = global->proj_m23;
      projection.m[14] = global->proj_m32;
      projection.m[15] = global->proj_m33;
      ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p =
          (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p +
                  15) &
                 ~15u);
      cursor = ((Unk006f16d0Cursor *)NuDisplayListStreamCursor);
      global->cache1f0 = cursor->p;
      *(i32 *)cursor->p = ((i16)global->id18 + 5) * (global->global_id + 13) +
                          ((u32)nuapi.frame_count);
      cursor->p += 4;
      *(DLMtx *)cursor->p = global->camera_matrix;
      cursor->p += 0x40;
      *(DLMtx *)cursor->p = projection;
      cursor->p += 0x40;
      viewport = (f32 *)cursor->p;
      *viewport++ = global->viewport[0];
      cursor->p = (u8 *)viewport;
      *viewport++ = global->viewport[1];
      cursor->p = (u8 *)viewport;
      *viewport++ = global->viewport[2];
      cursor->p = (u8 *)viewport;
      *viewport++ = global->viewport[3];
      cursor->p = (u8 *)viewport;
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0x9a, global->cache1f0);
    list->state->id18 = global->id18;
  }
  if (list->state->id1a != global->id1a) {
    if (global->cache24c == 0) {
      global->cache24c = FUN_006eb680(global);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0xa6, global->cache24c);
    list->state->id1a = global->id1a;
  }
  if (list->state->id0a != global->id0a) {
    if (global->cache26c == 0) {
      global->cache26c = FUN_006eb5c0((RndrGlobal *)global);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0xa5, global->cache26c);
    list->state->id0a = global->id0a;
  }
  if (list->state->id1e != global->id1e) {
    if (global->cache284 == 0) {
      global->cache284 = FUN_006eb650((RndrGlobal *)global);
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0xab, global->cache284);
    list->state->id1e = global->id1e;
  }
  if (list->state->id1c != global->id1c) {
    void *packet = DisplayListBuildVertexGroupPacket(global);
    if (packet != 0) {
      NuDisplayListLinkItem((Unk006f1650List *)list, 0xa9, packet);
    }
    list->state->id1c = global->id1c;
  }
  if (list->state->id20 != global->id20) {
    if (global->cache298 == 0) {
      ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p =
          (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p +
                  15) &
                 ~15u);
      Unk006f16d0Cursor *cursor =
          ((Unk006f16d0Cursor *)NuDisplayListStreamCursor);
      global->cache298 = (void *)(((u32)cursor->p + 3) & ~3u);
      cursor->p = (u8 *)((((u32)cursor->p + 3) & ~3u) + 0x20);
      *(Unk006f4d60Blk *)global->cache298 =
          (*(Unk006f4d60Blk *)&(*(Blk8 *)&g_unk029f1920));
    }
    NuDisplayListLinkItem((Unk006f1650List *)list, 0xb1, global->cache298);
    list->state->id20 = global->id20;
  }
  list->state->global_id = global->global_id;
}

struct Unk006f5070State {
  u8 pad0[0xc];
  i32 f0c;
  u8 pad10[0xc];
  i16 f1c;
};


// FUNCTION: LEGOBATMAN 0x006f5070
void Unk_006f5070(Unk006f1650List *list, Unk006f5070State *src) {
  if (src == 0) {
    return;
  }
  if (list->state->f0c != src->f0c) {
    if (list->state->f1c != src->f1c) {
      void *packet = DisplayListBuildVertexGroupPacket(src);
      if (packet != 0) {
        NuDisplayListLinkItem((Unk006f1650List *)list, 0xa9, packet);
      }
      list->state->f1c = src->f1c;
    }
    list->state->f0c = src->f0c;
  }
}

struct Unk006f50d0Item {
  i32 type;
  i32 primitive_count;
  u16 stride;
  char pad0a[0x14 - 0xa];
  i32 first;
  u32 count;
  u32 start_index;
  void *indices;
  void *vertices;
  u32 flags;
  void **morph;
  struct Unk_VtObj *dynamic;
  void *source;
};

struct Unk006f50d0Mtl {
  char pad0[0x40];
  u32 attribs;
  u32 f44;
  char pad48[0x99 - 0x48];
  u8 f99;
  char pad9a[0x26c - 0x9a];
  u32 f26c;
  u32 f270;
};

// GLOBAL: LEGOBATMAN 0x029dcc60
extern i32 g_rndr_size_c;
// GLOBAL: LEGOBATMAN 0x029dcc64
extern i32 g_rndr_size_8;
void FUN_006ec890(void);

static __inline u32 FtoDW6f50d0(f32 f) { return *(u32 *)&f; }

// FUNCTION: LEGOBATMAN 0x006f50d0
void Unk_006f50d0(Unk006f50d0Item *item) {
  Unk006f50d0Mtl *mtl = (Unk006f50d0Mtl *)g_unk029dcbf4;
  if (item == 0 || mtl == 0) {
    return;
  }
  if (!((i32)FUN_006930a0()) &&
      ((Unk006f50d0Mtl *)g_unk029dcbf4)->f99 != 0xa8 &&
      ((Unk006f50d0Mtl *)g_unk029dcbf4)->f99 != 0xab &&
      !(((Unk006f50d0Mtl *)g_unk029dcbf4)->f270 & 0x2000)) {
    return;
  }
  if (item->count == 0) {
    return;
  }
  i32 primitives = item->primitive_count;
  if ((mtl->f26c & 0x4000000) || (mtl->f270 & 0x10000) || (mtl->f270 & 4)) {
    FUN_006ec890();
  }
  if (item->type != 6) {
    PCDeviceSetStreamSource(0, g_NuPrimVertexBuffer, 0, 0x18);
  }
  switch (item->type) {
  case 6: {
    u32 flags = item->flags;
    i32 base = item->first;
    if (flags & 0xf000) {
      PCDeviceSetStreamSource(0, item->vertices, 0, item->stride);
      PCDeviceSetStreamSource(1, item->morph[g_rndr_size_c], 0, 0xc);
      PCDeviceSetStreamSource(2, item->morph[g_rndr_size_8], 0, 0xc);
      PCDeviceSetIndices((IDirect3DIndexBuffer9 *)item->indices);
    } else if (flags != 0 && item->source != 0) {
      void *data;
      FUN_005314f0(0, 0, (i32)&data, 0x2000, (Unk_VtObj2 *)item->dynamic);
      NuMemCpy(data, item->source, item->stride * item->count);
      FUN_00531520(item->dynamic);
      PCDeviceSetStreamSource(0, item->dynamic, 0, item->stride);
      PCDeviceSetStreamSource(1, 0, 0, 0);
      PCDeviceSetStreamSource(2, 0, 0, 0);
      PCDeviceSetIndices((IDirect3DIndexBuffer9 *)item->indices);
      base = 0;
    } else {
      PCDeviceSetStreamSource(0, item->vertices, 0, item->stride);
      PCDeviceSetStreamSource(1, 0, 0, 0);
      PCDeviceSetStreamSource(2, 0, 0, 0);
      PCDeviceSetIndices((IDirect3DIndexBuffer9 *)item->indices);
    }
    if (!g_PCSettings.use_hires &&
        ((mtl->f44 & 3) == 1 || (mtl->f44 & 3) == 3) &&
        (((mtl->attribs >> 14) & 3) == 0 || ((mtl->attribs >> 14) & 3) == 1) &&
        (mtl->attribs & 0x700000) != 0x100000) {
      PCDeviceDrawIndexedPrimitive(5, base, 0, item->count, item->start_index,
                                   primitives);
      g_unk009a1a7c = 1;
      PCDeviceSetRenderState(7, 1);
      PCDeviceSetRenderState(0xe, 0);
      PCDeviceSetRenderState(0x17, 4);
      switch ((mtl->attribs >> 20) & 7) {
      case 0:
      case 1:
      case 2:
        PCDeviceSetRenderState(0x19, 7);
        break;
      case 3:
        PCDeviceSetRenderState(0x19, 5);
        break;
      case 4:
        PCDeviceSetRenderState(0x19, 6);
        break;
      case 5:
        PCDeviceSetRenderState(0x19, 2);
        break;
      case 6:
        PCDeviceSetRenderState(0x19, 4);
        break;
      case 7:
        PCDeviceSetRenderState(0x19, 3);
        break;
      }
      PCDeviceDrawIndexedPrimitive(5, base, 0, item->count, item->start_index,
                                   primitives);
      FUN_006efba0((Unk006efba0Mtl *)mtl);
    } else {
      PCDeviceDrawIndexedPrimitive(5, base, 0, item->count, item->start_index,
                                   primitives);
    }
    break;
  }
  case 12:
    PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)4, item->first, item->count / 3);
    break;
  case 13:
    if (item->count >= 3) {
      PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)5, item->first, item->count - 2);
    }
    break;
  case 14:
    PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)2, item->first, item->count >> 1);
    break;
  case 15:
    PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)3, item->first, item->count - 1);
    break;
  case 17:
    if (item->count >= 3) {
      PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)6, item->first, item->count - 2);
    }
    break;
  case 18:
    PCDeviceSetRenderState(0x9a, FtoDW6f50d0(32.0f));
    PCDeviceDrawPrimitive((_D3DPRIMITIVETYPE)1, item->first, item->count);
    PCDeviceSetRenderState(0x9a, FtoDW6f50d0(1.0f));
    break;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f54a0
void PCFogSetMode(i32 enable, i32 mode) {
  PCFogEnabled = enable != 0;
  PCDeviceSetRenderState(D3DRS_FOGENABLE, PCFogEnabled);
  if (enable) {
    if (mode == 1) {
      PCDeviceSetRenderState(D3DRS_FOGTABLEMODE, 1);
    } else {
      PCDeviceSetRenderState(D3DRS_FOGTABLEMODE, 3);
    }
  } else {
    PCDeviceSetRenderState(D3DRS_FOGTABLEMODE, 0);
  }
}

unsigned int NuDebrisIdealDynamicVBSize = 0x40000;
// GLOBAL: LEGOBATMAN 0x029dcd20
static unsigned int NuDebrisMaxVertexCount;
void FUN_006ee350(void);
// GLOBAL: LEGOBATMAN 0x029df930
NUMTX NuPortalLocalView;
// GLOBAL: LEGOBATMAN 0x029df970
unsigned char g_dynamicLightUsed[20];
// GLOBAL: LEGOBATMAN 0x029df984
u32 g_unk029df984;
// GLOBAL: LEGOBATMAN 0x029e3a90
i32 NuQFntCSModeStack[16];
// GLOBAL: LEGOBATMAN 0x029e3ad4
i32 g_unk029e3ad4;
// GLOBAL: LEGOBATMAN 0x029e3c24
i16 NuPortalRoomsVisited[16];
// GLOBAL: LEGOBATMAN 0x029e3c5c
NUMTL *g_unk029e3c5c;

// FUNCTION: LEGOBATMAN 0x006f5500
void NuDebrisViewportInit_006f5500(void) {
  i32 h = PS2_REZ_H;
  i32 w = PS2_REZ_W;
  vpDevice_29edbb0.f[0] = 0.0f;
  vpDevice_29edbb0.f[1] = 1.0f;
  vpDevice_29edbb0.f[2] = 0.5f;
  vpDevice_29edbb0.f[3] = 0.5f;
  vpDevice_29edbb0.height = h << 4;
  vpDevice_29edbb0.width = w << 4;
  vpDevice_29edbb0.f[4] = 0.0f;
  vpDevice_29edbb0.f[5] = 0.0f;
  vpDevice_29edbb0.x = 0;
  vpDevice_29edbb0.f[6] = 1.0f;
  vpDevice_29edbb0.y = 0;
  vpDevice_29edbb0.f[7] = 1.0f;
  (*(VpDevViewF *)&vpCurrent) = vpDevice_29edbb0;
  vport_inval = 1;
  NuVpUpdate();
}

void FUN_006f49e0(i32 mode);
// GLOBAL: LEGOBATMAN 0x029dcd7c
nushaderprogram_s *g_unk029dcd7c_shaders;
// GLOBAL: LEGOBATMAN 0x029dcd80
nushaderprogram_s *g_unk029dcd80;

// Makes the next call of FUN_006e7020 set both shaders. The original reads the
// pair back right after this, which a plain store does not give; volatile is a
// guess at why.
static inline void ForgetShaders6f5590(void) {
  volatile nushaderprogram_s *current = &g_curShaders;
  current->vertex = 0;
  current->pixel = 0;
}

// FUNCTION: LEGOBATMAN 0x006f5590
void FUN_006f5590(void) {
  f32 colours[2][4];
  i32 i;
  for (i = 0; i != 8; i++) {
    PCDeviceSetTexture(i, 0);
  }
  i32 mode = g_unk029dcc24;
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0xce, 0);
  PCDeviceSetRenderState(7, 0);
  nueffecttex_s *tex = d3dCore.depth_texture;
  if (tex && d3dCore.f751 == 0) {
    FUN_006f4a80(g_unk029dcc0c, 0, 0);
    PCDeviceSetRenderState(0x34, 0);
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0x38, 8);
    PCDeviceSetRenderState(0x37, 3);
    PCDeviceSetRenderState(0x39, 0);
    d3dCore.FUN_0052bb00(0, 0, 0);
    ForgetShaders6f5590();
    FUN_006e7020(g_unk029dcd7c_shaders);
    BindStageChecked6f7080(0, d3dCore.depth_texture);
    d3dCore.FUN_0052b200();
    PCDeviceSetRenderState(0x34, 0);
  } else {
    if (!tex) {
      tex = d3dCore.render_textures[3];
    }
    FUN_006f4a80(g_unk029dcc0c, tex, 0);
    u32 flags = 0;
    if (g_unk029dcc24 != 4 || g_unk029dcc28 != 0) {
      flags = 1;
    }
    PCDeviceClear(0, 0, flags, 0, 0.0f, 0);
    i32 m = g_unk029dcc24;
    if (m > 0) {
      if (m > 2) {
        if (m == 4) {
          if (g_unk029dcc28 != 0) {
            g_unk029dcc28->f34 = ((u32)nuapi.frame_count);
          }
        }
      } else {
        d3dCore.FUN_0052b0e0(m == 2);
      }
    }
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0x38, 6);
    PCDeviceSetRenderState(0x37, 1);
    PCDeviceSetRenderState(0x39, 0);
    ForgetShaders6f5590();
    FUN_006e7020(g_unk029dcd80);
    colours[0][0] = 1.0f;
    colours[0][1] = 1.0f;
    colours[0][2] = 1.0f;
    colours[0][3] = 1.0f;
    PCDeviceSetPixelShaderConstantsF(0x85, colours[0], 1);
    if ((char)g_PCSettings.shadows_enabled) {
      PCDeviceSetRenderState(0xa8, 1);
      PCDeviceSetRenderState(0x3a, 0x80);
      d3dCore.FUN_0052b200();
      if ((char)g_PCSettings.shadows_enabled) {
        PCDeviceSetRenderState(0xa8, 2);
        PCDeviceSetRenderState(0x3a, 0x40);
        d3dCore.FUN_0052b200();
      }
    }
    if (((char)g_PCSettings.bloom_enabled) &&
        ((char)g_PCSettings.bloom_supported)) {
      PCDeviceSetRenderState(0x1b, 1);
      PCDeviceSetRenderState(0x13, 2);
      PCDeviceSetRenderState(0x14, 2);
      PCDeviceSetRenderState(0xab, 1);
      PCDeviceSetRenderState(0xa8, 4);
      {
        colours[1][0] = 1.0f;
        colours[1][1] = 1.0f;
        colours[1][2] = 0.6666667f;
        colours[1][3] = 1.0f;
        PCDeviceSetPixelShaderConstantsF(0x85, colours[1], 1);
      }
      PCDeviceSetRenderState(0x3a, 0x20);
      d3dCore.FUN_0052b200();
      {
        colours[1][0] = 1.0f;
        colours[1][1] = 1.0f;
        colours[1][2] = 0.33333334f;
        colours[1][3] = 1.0f;
        PCDeviceSetPixelShaderConstantsF(0x85, colours[1], 1);
      }
      PCDeviceSetRenderState(0x3a, 0x10);
      d3dCore.FUN_0052b200();
      PCDeviceSetRenderState(0x1b, 0);
    }
    if (g_PCSettings.dynamic_light_quality == 2) {
      PCDeviceSetRenderState(0x1b, 1);
      PCDeviceSetRenderState(0xce, 1);
      PCDeviceSetRenderState(0xcf, 2);
      PCDeviceSetRenderState(0xd0, 2);
      PCDeviceSetRenderState(0xd1, 1);
      PCDeviceSetRenderState(0xa8, 8);
      for (i = 0; i != 4; i++) {
        colours[1][0] = 1.0f;
        colours[1][1] = 1.0f;
        colours[1][2] = 1.0f;
        colours[1][3] = (f32)(1 << i) / 15.0;
        PCDeviceSetPixelShaderConstantsF(0x85, colours[1], 1);
        PCDeviceSetRenderState(0x3a, 1 << i);
        d3dCore.FUN_0052b200();
      }
      PCDeviceSetRenderState(0x1b, 0);
    }
    PCDeviceSetRenderState(0x3a, -1);
    PCDeviceSetRenderState(0x34, 0);
    d3dCore.FUN_0052bb00(0, 0, 0);
  }
  FUN_006f49e0(mode);
}

// FUNCTION: LEGOBATMAN 0x006f5a10
void NuInitDebrisRenderer(unsigned int *buffer, unsigned int buffer_end) {
  unsigned int size;
  unsigned int *p;
  NuDebrisMaxVertexCount = NuDebrisIdealDynamicVBSize / 24u;
  size = NuDebrisMaxVertexCount * 24u;
  (*(u32 *)&NuDebrisVertexBufferSize) = size;
  p = NuDebrisSystemBuffers;
  do {
    *p = *buffer;
    *buffer += size;
    p++;
  } while (p != NuDebrisSystemBuffers + 8);
  FUN_006ee350();
}

struct PartScene_s {
  u8 pad0[0x58];
  u8 *material_used[2];
  u8 pad1[0x74 - 0x60];
  u32 render_flags;
};

struct PartPacket_s {
  u8 pad0[0x10];
  struct {
    u8 pad[0x3c];
    PartList_s *display_list;
  } *material;
};

// FUNCTION: LEGOBATMAN 0x006f5a60
void AddParticleGroupToDisplayList(PartPacket_s *group) {
  PartList_s *list = group->material->display_list;
  Unk006f16d0Cursor *buffer;
  list->scene->render_flags |= 2;
  list->scene->material_used[(list->scene->render_flags >> 15) & 1]
                            [list->material_id / 8] |=
      (u8)(1 << (list->material_id % 8));
  FUN_006f4d60(list, &render_state);
  ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) &
             ~15);
  buffer = ((Unk006f16d0Cursor *)NuDisplayListStreamCursor);
  list->mtl_last->next = buffer->p;
  list->items = buffer->p;
  buffer->p += 0x10;
  buffer->p[0] = 0x8d;
  buffer->p[1] = 1;
  *(u8 **)(buffer->p + 4) = list->dynamic_geometry + 0x10;
  list->mtl_last = (Unk006f16d0Cmd *)buffer->p;
  buffer->p += 0x10;
  list->items[0] = 0xa7;
  list->items[1] = 3;
  *(void **)(list->items + 4) = group;
  list->items += 0x10;
}

// FUNCTION: LEGOBATMAN 0x006f5b20
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, numtl_s *material) {
  PartList_s *list;
  Unk006f16d0Cursor *primitive_buffer;
  Unk006f16d0Cursor *cursor;
  PrimPacket *packet;
  if (g_NuPrimVertexBufferPtr == 0) {
    (*(u32 *)&g_unk029dcd54) = 0;
    NudxFw_D3DBeginCriticalSection();
    FUN_005314f0(0, 0, (i32)&g_NuPrimVertexBufferPtr, 0x2000,
                 (Unk_VtObj2 *)g_NuPrimVertexBuffer);
    NudxFw_D3DEndCriticalSection();
    g_NuPrim_StreamBufferPtr = &g_NuPrimVertexBufferPtr;
  }
  if (material == 0) {
    material = ((numtl_s *)g_unk029edb64);
  }
  if (material->texture_id != 0 || material->kind == 0xa8) {
    g_NuPrim_NeedsOverbrightening = 1;
  } else {
    g_NuPrim_NeedsOverbrightening = 0;
  }
  ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) &
             ~15);
  list = material->display_list_3c;
  primitive_buffer = ((Unk006f16d0Cursor *)NuDisplayListStreamCursor);
  if (list != 0) {
    list->scene->render_flags |= 2;
    list->scene->material_used[(list->scene->render_flags >> 15) & 1]
                              [list->material_id / 8] |=
        (u8)(1 << (list->material_id % 8));
  } else {
    list = &(*(PartList_s *)&g_unk029f4018.f_4b8);
    FUN_0071ff40((DLCtx71ff40 *)list, (DLMtl71ff40 *)material);
  }
  render_state.global_id++;
  render_state.konst_id++;
  render_state.const_alpha = 0.0f;
  render_state.const_alpha_enabled = 0;
  render_state.const_tint_enabled = 0;
  render_state.konst_packet_cache = 0;
  FUN_006f4d60(list, &render_state);
  ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) &
             ~15);
  cursor = ((Unk006f16d0Cursor *)NuDisplayListStreamCursor);
  list->mtl_last->next = cursor->p;
  list->items = cursor->p;
  cursor->p += 0x10;
  cursor->p[0] = 0x8d;
  cursor->p[1] = 1;
  *(u8 **)(cursor->p + 4) = list->dynamic_geometry + 0x10;
  list->mtl_last = (Unk006f16d0Cmd *)cursor->p;
  cursor->p += 0x10;
  packet = (PrimPacket *)primitive_buffer->p;
  primitive_buffer->p = (u8 *)(packet + 1);
  packet->primitive_type = primitive_type;
  g_unk029dcd3c = &packet->vertex_count;
  g_NuPrim_VertexCount = 0;
  g_unk009a1a2c = primitive_type;
  packet->vertex_buffer = g_NuPrimVertexBuffer;
  packet->buffer_offset = (*(u32 *)&g_unk029dcd54);
  list->items[0] = 0x93;
  list->items[1] = 3;
  *(void **)(list->items + 4) = packet;
  list->items += 0x10;
}

// GLOBAL: LEGOBATMAN 0x009a1a30
static DLMtx g_unk009a1a30 = {{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                               0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f}};

// FUNCTION: LEGOBATMAN 0x006f5cc0
void FUN_006f5cc0(u32 primitive_type, u32 vertex_format, numtl_s *material,
                  DLMtx *world_matrix) {
  PartList_s *list;
  Unk006f16d0Cursor *primitive_buffer;
  Unk006f16d0Cursor *cursor;
  void *transform;
  PrimPacket *packet;
  if (g_NuPrimVertexBufferPtr == 0) {
    (*(u32 *)&g_unk029dcd54) = 0;
    NudxFw_D3DBeginCriticalSection();
    FUN_005314f0(0, 0, (i32)&g_NuPrimVertexBufferPtr, 0x2000,
                 (Unk_VtObj2 *)g_NuPrimVertexBuffer);
    NudxFw_D3DEndCriticalSection();
    g_NuPrim_StreamBufferPtr = &g_NuPrimVertexBufferPtr;
  }
  numtl_s *fallback = (numtl_s *)g_unk029de420;
  if (material == 0) {
    material = fallback;
  }
  if (material->texture_id != 0 || material->kind == 0xa8) {
    g_NuPrim_NeedsOverbrightening = 1;
  } else {
    g_NuPrim_NeedsOverbrightening = 0;
  }
  list = material->display_list_3c;
  if (list != 0) {
    list->scene->render_flags |= 2;
    list->scene->material_used[(list->scene->render_flags >> 15) & 1]
                              [list->material_id / 8] |=
        (u8)(1 << (list->material_id % 8));
  } else {
    NuErrorUnk006e40d0("");
    list = fallback->display_list_3c;
  }
  FUN_006f4d60(list, &render_state);
  ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) &
             ~15);
  cursor = ((Unk006f16d0Cursor *)NuDisplayListStreamCursor);
  list->mtl_last->next = cursor->p;
  list->items = cursor->p;
  cursor->p += 0x20;
  cursor->p[0] = 0x8d;
  cursor->p[1] = 1;
  *(u8 **)(cursor->p + 4) = list->dynamic_geometry + 0x10;
  list->mtl_last = (Unk006f16d0Cmd *)cursor->p;
  cursor->p += 0x10;
  ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) &
             ~15);
  primitive_buffer = ((Unk006f16d0Cursor *)NuDisplayListStreamCursor);
  if (world_matrix == 0) {
    world_matrix = &g_unk009a1a30;
  }
  transform = DisplayListCreateGeomTransformPS((DLVari *)primitive_buffer,
                                               world_matrix, 0, 0, 0);
  packet = (PrimPacket *)primitive_buffer->p;
  primitive_buffer->p = (u8 *)(packet + 1);
  packet->primitive_type = primitive_type;
  g_unk029dcd3c = &packet->vertex_count;
  packet->vertex_buffer = g_NuPrimVertexBuffer;
  packet->buffer_offset = (*(u32 *)&g_unk029dcd54);
  list->items[0] = 0x8c;
  list->items[1] = 3;
  *(void **)(list->items + 4) = transform;
  list->items += 0x10;
  list->items[0] = 0x82;
  list->items[1] = 3;
  *(void **)(list->items + 4) = packet;
  list->items += 0x10;
}

struct Unk006f6660Entry {
  char pad0[0x94];
  i32 a;
  i32 b;
};

// GLOBAL: LEGOBATMAN 0x00b1ba88
static Unk006f6660Entry g_unk00b1ba88[8];
// GLOBAL: LEGOBATMAN 0x009a1e5c
static i32 g_unk009a1e5c = 8;
// GLOBAL: LEGOBATMAN 0x009a1e60
static i32 g_unk009a1e60 = -1;
// GLOBAL: LEGOBATMAN 0x009a1e64
static i32 g_unk009a1e64 = -1;
#define Unk6f5e60Res(id) (NuTextureGetDimensions(id)->resource)
extern NuTexMat16 g_unk00b109d0;
extern numtx_s g_unk029965b0;

struct Unk6f5e60Cache {
  i32 enabled;
  i32 color;
  f32 f8, fc, f10, f14;
};

struct RndrMatView;
// GLOBAL: LEGOBATMAN 0x00b1ba7c
extern RndrMatView *g_rndr_mat_b1ba7c;
struct RndrTexState006ec890;
// GLOBAL: LEGOBATMAN 0x00b10a10
extern RndrTexState006ec890 *g_rndr_tex_state_last;
// GLOBAL: LEGOBATMAN 0x009a1960
extern i32 g_unk009a1960;
// GLOBAL: LEGOBATMAN 0x029dcd88
void *g_unk029dcd88;
// GLOBAL: LEGOBATMAN 0x029dcd8c
void *g_unk029dcd8c;
// GLOBAL: LEGOBATMAN 0x029dcd90
void *g_unk029dcd90;
// GLOBAL: LEGOBATMAN 0x029dcd5c
nushaderprogram_s *g_unk029dcd5c;
// GLOBAL: LEGOBATMAN 0x029dcd58
nushaderprogram_s *g_unk029dcd58;
// GLOBAL: LEGOBATMAN 0x029dcd60
nushaderprogram_s *g_unk029dcd60;
// GLOBAL: LEGOBATMAN 0x029dcd64
nushaderprogram_s *g_unk029dcd64;
// GLOBAL: LEGOBATMAN 0x029dcd68
nushaderprogram_s *g_unk029dcd68;
// GLOBAL: LEGOBATMAN 0x029dcd6c
nushaderprogram_s *g_unk029dcd6c;
// GLOBAL: LEGOBATMAN 0x029dcd74
nushaderprogram_s *g_unk029dcd74;
// GLOBAL: LEGOBATMAN 0x029dcd78
nushaderprogram_s *g_unk029dcd78;
// GLOBAL: LEGOBATMAN 0x029dcd94
i32 g_unk029dcd94;

static __forceinline void Unk6f5e60Mtx(void) {
  f32 a[16];
  NuMtxTranspose((numtx_s *)a,
                 (numtx_s *)((char *)&(*(NuTexMat16 *)&g_unk00b08080)));
  PCDeviceSetVertexShaderConstantsF(0, a, 4);
  NuMtxTranspose((numtx_s *)a, (numtx_s *)((char *)&g_unk00b109d0));
  PCDeviceSetVertexShaderConstantsF(0xc, a, 4);
  PCDeviceSetVertexShaderConstantsF(0x30, ShaderUniformRecords[68].values, 1);
}

struct ShaderPair;

// FUNCTION: LEGOBATMAN 0x006f5e60
void FUN_006f5e60(Unk006efb80Obj *o) {
  char *p = Unk_006930b0(o->f1f4);
  g_rndr_mat_b1ba7c = (RndrMatView *)o;
  g_unk029dcbf4 = (Unk006f6410Obj *)o;
  (*(i32 *)&g_rndr_tex_state_last) = -1;
  g_unk009a1960 = -1;
  bool generic = false;
  bool tail_tex = true;
  if (o->f1f0 & 0x100000) {
    NuShaderManagerBindShader(0);
    PCDeviceSetVertexDeclaration(
        (IDirect3DVertexDeclaration9 *)((i32)g_unk029dcd88));
    nushaderprogram_s *sh = g_unk029dcd5c;
    if (o->f99 != 0x97) {
      sh = g_unk029dcd58;
    }
    FUN_006e7020(sh);
    if (g_PCSettings.use_hires == 0 ||
        PCDeviceHardwareVertexProcessingPC != 4) {
      Unk6f5e60Mtx();
    }
    PCDeviceSetPixelShaderConstantsF(0, ShaderUniformRecords[67].values, 1);
    if (o->f99 == 0x97) {
      if (g_unk029dcc08) {
        g_unk029dcc08->f30 = ((u32)nuapi.frame_count);
      }
      FUN_006ea4b0(g_unk029dcc08);
      if (g_unk029dcc08) {
        PCDeviceSetTexture(0, *(void **)g_unk029dcc08);
      } else {
        PCDeviceSetTexture(0, 0);
      }
      PCDeviceSetSamplerState(0, 1, 3);
      PCDeviceSetSamplerState(0, 2, 3);
      PCDeviceSetSamplerState(0, 7, 0);
      PCDeviceSetTexture(1, Unk6f5e60Res(g_unk029dcd94));
    } else {
      i32 id = o->f74 ? (i32)o->f74 : o->fb8;
      if (id) {
        PCDeviceSetTexture(0, Unk6f5e60Res(o->f74 ? (i32)o->f74 : o->fb8));
      }
    }
  } else if (o->f1f0 & 0x200000) {
    FUN_006964a0(p, (Unk006f6410Obj *)o);
    NuShaderManagerBindShader(0);
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_curShaders.vertex = 0;
    g_curShaders.pixel = 0;
    PCDeviceSetVertexDeclaration(
        (IDirect3DVertexDeclaration9 *)((i32)g_unk029dcd8c));
    nushaderprogram_s *sh = d3dCore.render_textures[1] && (o->f268 & 0xf)
                                ? g_unk029dcd60
                                : g_unk029dcd64;
    FUN_006e7020(sh);
    if (PCDeviceHardwareVertexProcessingPC != 4) {
      Unk6f5e60Mtx();
    }
    PCDeviceSetPixelShaderConstantsF(0, ShaderUniformRecords[67].values, 1);
    i32 id = o->f74 ? (i32)o->f74 : o->fb8;
    if (id) {
      PCDeviceSetTexture(0, Unk6f5e60Res(o->f74 ? (i32)o->f74 : o->fb8));
    }
  } else if (o->f270 & 0x2000) {
    PCDeviceSetVertexDeclaration((IDirect3DVertexDeclaration9 *)o->f2bc);
    if (PCDeviceHardwareVertexProcessingPC != 4) {
      FUN_006e7280((numtx_s *)((char *)&g_unk00b109d0),
                   (numtx_s *)((char *)&g_unk029965b0));
      PCDeviceSetVertexShaderConstantsF(0x10, ShaderUniformRecords[17].values,
                                        4);
    }
    NuShaderManagerBindShader(0);
    FUN_006e7020(g_unk029dcd74);
  } else if (o->f99 == 0xab) {
    NuShaderManagerBindShader(0);
    g_curShaders.vertex = 0;
    g_curShaders.pixel = 0;
    FUN_006e7020(g_unk029dcd78);
    PCDeviceSetVertexDeclaration(
        (IDirect3DVertexDeclaration9 *)((i32)g_unk029dcd90));
    f32 c[4];
    c[0] = o->f80;
    c[1] = o->f84;
    c[2] = o->f88;
    c[3] = o->f8c;
    PCDeviceSetVertexShaderConstantsF(0x5f, c, 1);
    i32 id = o->f74 ? (i32)o->f74 : o->fb8;
    if (id) {
      PCDeviceSetTexture(0, Unk6f5e60Res(o->Get()));
    }
    if (NuTextureGetDimensions(o->fe8)) {
      PCDeviceSetTexture(1, Unk6f5e60Res(o->fe8));
    }
  } else if (o->f3c != 0) {
    PCDeviceSetVertexDeclaration((IDirect3DVertexDeclaration9 *)o->f2bc);
    if (o->f99 == 0xa8) {
      NuShaderManagerBindShader(0);
      FUN_006e7020(g_unk029dcd68);
      if (PCDeviceHardwareVertexProcessingPC != 4) {
        FUN_006e7280((numtx_s *)((char *)&g_unk00b109d0),
                     (numtx_s *)((char *)&g_unk029965b0));
        PCDeviceSetVertexShaderConstantsF(0x10, ShaderUniformRecords[17].values,
                                          4);
      }
    } else {
      generic = true;
    }
  } else {
    PCDeviceSetVertexDeclaration((IDirect3DVertexDeclaration9 *)o->f2bc);
    if (o->f99 == 0xa8) {
      NuShaderManagerBindShader(0);
      FUN_006e7020(g_unk029dcd6c);
    } else {
      generic = true;
    }
  }
  if (generic) {
    NuShaderManagerBindShader((ShaderPair *)p);
    FUN_006964a0(p, (Unk006f6410Obj *)o);
  }
  if (o->f99 == 0xa8) {
    PCDeviceSetTexture(0, Unk6f5e60Res(o->fb8));
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      PCDeviceSetTexture(1, Unk6f5e60Res(o->fbc));
      PCDeviceSetTexture(2, Unk6f5e60Res(o->fc0));
    }
  }
  if ((o->f26c & 0x1000) > 0u) {
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x75, ((char *)&g_unk00b10a18.f_60));
    }
  } else {
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x23, g_unk00b10a18.f_0);
    } else {
      FUN_00692d10(3, g_unk00b10a18.f_0);
      FUN_00692d10(4, g_unk00b10a18.f_10);
      FUN_00692d10(5, g_unk00b10a18.f_20);
      FUN_00692d10(6, g_unk00b10a18.f_30);
      FUN_00692d10(7, g_unk00b10a18.f_40);
      FUN_00692d10(8, g_unk00b10a18.f_50);
    }
    char *sel = NuTexAnm_GetUnk009a6ea4() ? ((char *)&g_unk00b10a18.f_60)
                                          : g_unk00b10a18.f_0;
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x75, sel);
    }
  }
  g_unk029dcd9c = 0;
  FUN_00692d10(0x49, g_unk009a1e20);
  i32 two = (o->f40 & 0xf) == 2;
  if (g_unk009a18c8 != two) {
    g_unk009a18c8 = two;
    FUN_006e5cf0((Unk6e5cf0 *)&(*(Unk6f5e60Cache *)&g_unk009a18cc), two);
  }
  FUN_006efba0((Unk006efba0Mtl *)o);
  FUN_006efcf0((Unk006efcf0Obj *)o);
}

// FUNCTION: LEGOBATMAN 0x006f6410
void FUN_006f6410(Unk006f6410Obj *o) {
  char *p = Unk_006930b0(o->f1f6);
  if (p == NULL) {
    return;
  }
  g_unk029dcbf4 = o;
  if ((o->f1f0 & 0x300000) == 0 && o->f3c != 0) {
    FUN_006964a0(p, o);
    NuShaderManagerBindShader((ShaderPair *)p);
    PCDeviceSetVertexDeclaration((IDirect3DVertexDeclaration9 *)o->f2bc);
  }
  u32 m = o->f40 & 0xc000;
  if (m == 0x4000) {
    o->f40 = (o->f40 & 0xffff7fff) | 0x4000;
  }
  FUN_006efba0((Unk006efba0Mtl *)o);
  if (PCDeviceStateCacheEnabled == 0 || g_unk009d6978.state_key != 0) {
    PCDeviceSetRenderState(0xce, 0);
    PCDeviceSetRenderState(0x1b, 0);
    g_unk009d6978.state_key = 0;
  }
  u32 a = (o->f270 & 0x400000) ? 0xff : 0;
  PCDeviceSetRenderState(0x34, 1);
  PCDeviceSetRenderState(0xb9, 0);
  PCDeviceSetRenderState(0x38, 8);
  PCDeviceSetRenderState(0x37, 3);
  PCDeviceSetRenderState(0x35, 1);
  PCDeviceSetRenderState(0x36, 1);
  PCDeviceSetRenderState(0x39, a);
  PCDeviceSetRenderState(0x3a, -1);
  PCDeviceSetRenderState(0x3b, -1);
}

// GLOBAL: LEGOBATMAN 0x029dcda4
static f32 g_unk029dcda4;
// GLOBAL: LEGOBATMAN 0x029dcda8
static f32 g_unk029dcda8;
// GLOBAL: LEGOBATMAN 0x029dcdac
static u32 g_unk029dcdac;
// GLOBAL: LEGOBATMAN 0x029dcdb0
static u32 g_unk029dcdb0;
// GLOBAL: LEGOBATMAN 0x029dcdd4
static u32 g_unk029dcdd4;
// GLOBAL: LEGOBATMAN 0x009a1e50
static f32 g_unk009a1e50 = 0.015f;
// GLOBAL: LEGOBATMAN 0x029dccb8
extern i32 g_unk029dccb8;

// FUNCTION: LEGOBATMAN 0x006f6530
void NuRndrSetFog(f32 near_distance, f32 far_distance, u32 colour, u32 alpha,
                  i32 mode) {
  g_unk029dcda4 = near_distance;
  g_unk029dcda8 = far_distance;
  g_unk029dcdb0 = alpha << 24;
  g_unk029dcdd4 = (mode >> 24) & 0xff;
  g_unk029dcdac = ((colour >> 16) & 0xff) + ((colour & 0xff) << 16) +
                  (colour & 0xff000000) + (colour & 0xff00);
  if (near_distance != far_distance && colour >> 24 > 2) {
    PCFogSetMode(1, 1);
    PCFogSetColour(g_unk029dcdac);
    PCFogSetRange(g_unk029dcda4, g_unk029dcda8);
    PCFogSetDensity(g_unk009a1e50);
  } else {
    PCFogSetMode(0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x006f6660
void FUN_006f6660(void) {
  i32 i;
  g_unk029dcdbc = 0;
  g_unk009a1e5c = 8;
  memset(g_unk00b1ba88, 0, sizeof(g_unk00b1ba88));
  for (i = 0; i < 8; ++i) {
    g_unk00b1ba88[i].b = i - 1;
    g_unk00b1ba88[i].a = i + 1;
  }
  g_unk00b1ba88[7].a = -1;
  g_unk009a1e60 = 0;
  g_unk009a1e64 = -1;
  g_unk029dcdb8 = 1;
}

// SYNTHETIC: LEGOBATMAN 0x006f6730 std::_Vector_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::operator*

// SYNTHETIC: LEGOBATMAN 0x006f6760 std::_Vector_const_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::operator!=

// SYNTHETIC: LEGOBATMAN 0x006f6790 std::_Vector_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::operator*

// SYNTHETIC: LEGOBATMAN 0x006f67c0 std::_Vector_const_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::operator!=

// SYNTHETIC: LEGOBATMAN 0x006f67f0 std::_Vector_val<POST_VERTEX_SHADER_CACHE_ENTRY>::_Vector_val

// SYNTHETIC: LEGOBATMAN 0x006f6800 std::_Vector_val<POST_PIXEL_SHADER_CACHE_ENTRY>::_Vector_val

// SYNTHETIC: LEGOBATMAN 0x006f6810 std::_Vector_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::operator++

// SYNTHETIC: LEGOBATMAN 0x006f6840 std::_Vector_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::operator++

// SYNTHETIC: LEGOBATMAN 0x006f6870 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::max_size

// SYNTHETIC: LEGOBATMAN 0x006f6880 std::allocator<POST_VERTEX_SHADER_CACHE_ENTRY>::allocate

// SYNTHETIC: LEGOBATMAN 0x006f68a0 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::max_size

// SYNTHETIC: LEGOBATMAN 0x006f68b0 std::allocator<POST_PIXEL_SHADER_CACHE_ENTRY>::allocate

// SYNTHETIC: LEGOBATMAN 0x006f68d0 std::_Vector_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::operator-

// SYNTHETIC: LEGOBATMAN 0x006f6900 std::_Vector_const_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::_Vector_const_iterator

// SYNTHETIC: LEGOBATMAN 0x006f6940 std::_Vector_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::operator-

// SYNTHETIC: LEGOBATMAN 0x006f6970 std::_Vector_const_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::_Vector_const_iterator

// SYNTHETIC: LEGOBATMAN 0x006f69b0 std::_Vector_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::operator+=

// SYNTHETIC: LEGOBATMAN 0x006f69f0 std::_Vector_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::operator+=

// FUNCTION: LEGOBATMAN 0x006f6a30
void Unk006f6a30Pool::Free(Unk006f6a30Item *p) {
  int index = p - items;
  occupied[index >> 3] &= ~(u8)(1 << (index & 7));
  cursor = index;
}

// FUNCTION: LEGOBATMAN 0x006f6a70
Unk006f6a30Item *Unk006f6a30Pool::Alloc() {
  int i;
  int start = cursor;
  for (i = cursor; i < 16; ++i) {
    if (!(((signed char)occupied[i >> 3] >> (i & 7)) & 1))
      goto found;
  }
  for (i = 0; i < start; ++i) {
    if (!(((signed char)occupied[i >> 3] >> (i & 7)) & 1))
      goto found;
  }
  return 0;
found:
  occupied[i >> 3] |= (u8)(1 << (i & 7));
  cursor = (i + 1) % 16;
  return &items[i];
}

// FUNCTION: LEGOBATMAN 0x006f6b10
POST_SHADER_PROGRAM *POST_SHADER_PROGRAM_POOL::Allocate(void) {
  i32 index = cursor;
  for (; index < 64; ++index) {
    if (((i8)occupied[index >> 3] >> (index & 7) & 1) == 0) {
      goto found;
    }
  }
  for (index = 0; index < cursor; ++index) {
    if (((i8)occupied[index >> 3] >> (index & 7) & 1) == 0) {
      goto found;
    }
  }
  return NULL;
found:
  occupied[index >> 3] |= (u8)(1 << (index & 7));
  cursor = (index + 1) % 64;
  return &programs[index];
}

// SYNTHETIC: LEGOBATMAN 0x006f6bb0 std::_Checked_base<POST_VERTEX_SHADER_CACHE_ENTRY *>(POST_VERTEX_SHADER_CACHE_ENTRY *&)

// SYNTHETIC: LEGOBATMAN 0x006f6bc0 std::_Checked_base<POST_PIXEL_SHADER_CACHE_ENTRY *>(POST_PIXEL_SHADER_CACHE_ENTRY *&)

// SYNTHETIC: LEGOBATMAN 0x006f6bd0 std::allocator<POST_VERTEX_SHADER_CACHE_ENTRY>::construct

// SYNTHETIC: LEGOBATMAN 0x006f6bf0 std::allocator<POST_VERTEX_SHADER_CACHE_ENTRY>::destroy

// SYNTHETIC: LEGOBATMAN 0x006f6c00 std::allocator<POST_PIXEL_SHADER_CACHE_ENTRY>::construct

// SYNTHETIC: LEGOBATMAN 0x006f6c20 std::allocator<POST_PIXEL_SHADER_CACHE_ENTRY>::destroy

// SYNTHETIC: LEGOBATMAN 0x006f6c30 std::_Copy_backward_opt<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f6c70 std::_Copy_backward_opt<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f6cb0 std::_Uninit_copy<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f6ce0 std::_Uninit_copy<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *>

typedef struct Unk_006f6bb0_s {
  i32 value; // 0x0
} Unk_006f6bb0_t;

typedef struct Unk_006f6bc0_s {
  i32 value; // 0x0
} Unk_006f6bc0_t;

struct Unk_006f6bd0_Pair {
  u32 a; // 0x0
  u32 b; // 0x4
};

struct Unk_006f6c00_Pair {
  u32 a; // 0x0
  u32 b; // 0x4
};

// FUNCTION: LEGOBATMAN 0x006f6d10
nueffecttex_s *Unk_006f6d10(i32 width, i32 height, i32 levels, i32 format,
                            i32 usage) {
  return NuEffectTexCreate2D(width, height, levels, format, usage);
}

// FUNCTION: LEGOBATMAN 0x006f6d20
void FUN_006f6d20(void) {
  for (i32 i = 0; i < 16; ++i) {
    Unk006f6a30Item *e = &g_Unk029dd080.items[i];
    if (e->texture_id != 0 && e->target != 0) {
      e->native.resource = e->target->resource;
      FUN_006f4a80(e->target, 0, 0);
      u32 flags = 0;
      if (g_unk029dcc24 != 4 || g_unk029dcc28 != 0) {
        flags = 1;
      }
      PCDeviceClear(0, 0, flags, 0, 0.0f, 0);
      i32 m = g_unk029dcc24;
      if (m > 0) {
        if (m > 2) {
          if (m == 4) {
            if (g_unk029dcc28 != 0) {
              g_unk029dcc28->f34 = ((u32)nuapi.frame_count);
            }
          }
        } else {
          d3dCore.FUN_0052b0e0(m == 2);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f6dc0
void FUN_006f6dc0(void *, i32 texture_id) {
  Unk006f6a30Item *texture =
      (Unk006f6a30Item *)NuTextureGetDimensions(texture_id);
  if (texture != NULL) {
    NuTexDestroyId(texture_id);
    i32 index = texture - g_Unk029dd080.items;
    g_Unk029dd080.occupied[index >> 3] &= ~(1 << (index & 7));
    g_Unk029dd080.cursor = index;
  }
}

// GLOBAL: LEGOBATMAN 0x009a228c
static u8 g_unk009a228c = 1;

struct Unk6f6e20Com {
  struct V {
    void *p0, *p1;
    void(__stdcall *Release)(Unk6f6e20Com *);
  } *vtbl;
};

// PC_EFFECT_SURFACE's layout without its destructor: a local of it gets no EH
// frame, and the destructor is Release() below.
struct Unk6f6e20Surf {
  nueffecttex_s *texture;
  u8 owns_texture;
  Unk6f6e20Com *surface;
  i32 padc, pad10, pad14;
  i16 registry_index;

  __forceinline void Release() {
    if (texture && texture->surface) {
      surface = 0;
    }
    if (surface) {
      surface->vtbl->Release(surface);
      surface = 0;
    }
    if (texture && owns_texture) {
      NuEffectTexDestroy(texture);
    }
    PcSurfaceRegistry[registry_index] = 0;
  }
};

// FUNCTION: LEGOBATMAN 0x006f6e20
void FUN_006f6e20(void) {
  if (g_unk009a228c) {
    Unk6f6e20Surf raw;
    ((PC_EFFECT_SURFACE *)&raw)->PC_EFFECT_SURFACE::PC_EFFECT_SURFACE();
    CD3DCore *core = &d3dCore;
    core->FUN_0052d130(0, 1);
    core->FUN_0052d130(0, 2);
    core->FUN_0052d130(0, 3);
    core->SetDepthSurfaceFrom(0);
    for (i32 i = 0; i != 32; i++) {
      // No local for the entry: one biases the loop's pointer to `levels`.
      if (g_unk0299656c[i] && g_unk00b10ad8[i].resource &&
          g_unk00b10ad8[i].f34 <= g_unk00b10ad8[i].f30) {
        for (u16 l = 0; l != g_unk00b10ad8[i].mip_count; l++) {
          ((PC_EFFECT_SURFACE *)&raw)->AttachTex2D(&g_unk00b10ad8[i], l, 0);
          core->FUN_0052d130((PC_EFFECT_SURFACE *)&raw, 0);
          PCDeviceClear(0, 0, 1, 0, 1.0f, 0);
        }
      }
    }
    raw.Release();
  }
}

// GLOBAL: LEGOBATMAN 0x009a18e8
extern i32 g_unk009a18e8;
// GLOBAL: LEGOBATMAN 0x009a18ec
extern i32 g_unk009a18ec;

static nueffecttex_s *Alloc6f6f50() {
  for (int i = 0; i != 32; i++) {
    if (g_unk0299656c[i] == 0) {
      g_unk0299656c[i] = 1;
      return &g_unk00b10ad8[i];
    }
  }
  NuErrorUnk006e40d0("");
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006f6f50
void FUN_006f6f50(u32 a, u32 b) {
  nueffecttex_s *t;
  (*(u32 *)&g_unk009a18e8) = a;
  if (a >= 0x200)
    (*(u32 *)&g_unk009a18e8) = 0x200;
  (*(u32 *)&g_unk009a18ec) = b;
  if (b >= 0x200)
    (*(u32 *)&g_unk009a18ec) = 0x200;
  if ((d3dCore.caps_10.TextureCaps & 2) ||
      (d3dCore.caps_10.TextureCaps & 0x100)) {
    u32 p = 1;
    u32 q = 1;
    for (;;) {
      u32 m = a < 0x200 ? a : 0x200;
      if (p > m)
        break;
      p += p;
    }
    (*(u32 *)&g_unk009a18e8) = p >> 1;
    for (;;) {
      u32 m = b < 0x200 ? b : 0x200;
      if (q > m)
        break;
      q += q;
    }
    (*(u32 *)&g_unk009a18ec) = q >> 1;
  }
  Unk_006ffb10(a, b);
  t = Alloc6f6f50();
  FUN_006e4eb0(t, (u32)g_unk009a18e8, (u32)g_unk009a18ec, 0, 1, 0, 2);
  g_unk029dcc08 = t;
  t = Alloc6f6f50();
  FUN_006e4eb0(t, a, b, 1, 1, 0, 2);
  g_unk029dcc0c = t;
}

struct Unk6f7080Lod {
  u32 min_lod : 4;
  u32 max_lod : 4;
};

static __forceinline void SetStageLod6f7080(nueffecttex_s *texture, u32 lo,
                                            u32 hi) {
  ((Unk6f7080Lod *)&texture->flags)->min_lod = lo;
  ((Unk6f7080Lod *)&texture->flags)->max_lod = hi;
}

// GLOBAL: LEGOBATMAN 0x029dcbfc
extern nushaderprogram_s
    *g_unk029dcbfc; // program that clears the work texture's border
// GLOBAL: LEGOBATMAN 0x009a2290
static f32 g_unk009a2290 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a2294
static f32 g_unk009a2294 = -1.0f;

// FUNCTION: LEGOBATMAN 0x006f7080
void NuPostFilter::blurSM1(nueffecttex_s *src, i32 src_level,
                           nueffecttex_s *dst, i32 dst_level, i32 a, i32 b,
                           bool c, f32 scale, nushaderprogram_s *program) {
  f32 weights[4] = {0.25f, 0.25f, 0.25f, 0.25f};
  f32 offset = 1.0f;
  f32 radius = (f32)ceil((f64)scale);
  i32 guard = (i32)radius * 3;
  i32 work_width = (g_unk029f3e5c)->width;
  i32 work_height = (g_unk029f3e5c)->height;
  FUN_006e7020(program);
  for (i32 lod = 0; lod < b; ++lod) {
    nueffecttex_s *input;
    i32 input_lod;
    if (lod == 0) {
      input = src;
      input_lod = src_level;
    } else {
      input = c ? dst : dst + dst_level + lod - 1;
      input_lod = c ? dst_level + lod - 1 : 0;
    }
    nueffecttex_s *output = c ? dst : dst + dst_level + lod;
    i32 output_lod = c ? dst_level + lod : 0;
    for (i32 pass = 0; pass < a; ++pass) {
      i32 width = ((u32)(input)->width >> (u16)input_lod) & ~1;
      i32 height = ((u32)(input)->height >> (u16)input_lod) & ~1;
      i32 output_width = ((u32)(output)->width >> (u16)output_lod) & ~1;
      i32 output_height = ((u32)(output)->height >> (u16)output_lod) & ~1;
      f32 dx = scale / (f32)width;
      f32 dy = scale / (f32)height;
      __declspec(align(16)) NUVEC4 horizontal[4];
      __declspec(align(16)) NUVEC4 vertical[4];
      horizontal[0].z = 0.0f;
      horizontal[0].w = 0.0f;
      horizontal[1].z = 0.0f;
      horizontal[1].w = 0.0f;
      horizontal[2].z = 0.0f;
      horizontal[2].w = 0.0f;
      horizontal[3].z = 0.0f;
      horizontal[3].w = 0.0f;
      vertical[0].z = 0.0f;
      vertical[0].w = 0.0f;
      vertical[1].z = 0.0f;
      vertical[1].w = 0.0f;
      vertical[2].z = 0.0f;
      vertical[2].w = 0.0f;
      vertical[3].z = 0.0f;
      vertical[3].w = 0.0f;
      horizontal[0].x = dx * -0.5;
      horizontal[0].y = dy * offset;
      vertical[0].x = dx * 0.5;
      vertical[0].y = dy * offset;
      horizontal[1].x = dx * offset;
      horizontal[1].y = dy * 0.5;
      vertical[1].x = dx * offset;
      vertical[1].y = dy * -0.5;
      horizontal[2].x = dx * 0.5;
      horizontal[2].y = dy * -offset;
      vertical[2].x = dx * -0.5;
      vertical[2].y = dy * -offset;
      horizontal[3].x = dx * -offset;
      horizontal[3].y = dy * 0.5;
      vertical[3].x = dx * -offset;
      vertical[3].y = dy * -0.5;
      f32 bias[4] = {1.0f, 1.0f, g_unk009a2294 / (f32)width,
                     g_unk009a2294 / (f32)height};
      f32 output_bias[4] = {(f32)output_width / (f32)work_width,
                            (f32)output_height / (f32)work_height,
                            g_unk009a2290 / (f32)work_width,
                            g_unk009a2290 / (f32)work_height};
      SetTargets6f4a80(g_unk029f3e5c, 0, 0);
      PCDeviceSetVertexShaderConstantsF(0, &horizontal[0].x, 4);
      PCDeviceSetVertexShaderConstantsF(4, bias, 1);
      PCDeviceSetPixelShaderConstantsF(0, weights, 1);
      nueffecttex_s *in = input;
      SetStageAddress6f87d0(in, 3, 3);
      SetStageFilter6f87d0(in, 2, 10);
      SetStageLod6f7080(in, input_lod, input_lod);
      BindStage6f7080(0, in);
      BindStage6f7080(1, in);
      BindStage6f7080(2, in);
      BindStage6f7080(3, in);
      d3dCore.FUN_0052b200();
      FUN_006e7020(g_unk029dcbfc);
      BindStage6f7080(0, in);
      if (output_height < work_height) {
        f32 edge[4] = {1.0f, 0.0f, 0.0f, 1.0f};
        PCDeviceSetVertexShaderConstantsF(0, edge, 1);
        SetVp6f4a80(0, output_height, output_width, guard);
        d3dCore.FUN_0052b200();
      }
      if (output_width < work_width) {
        f32 edge[4] = {0.0f, 1.0f, 1.0f, 0.0f};
        SetVp6f4a80(output_width, 0, guard, output_height);
        PCDeviceSetVertexShaderConstantsF(0, edge, 1);
        d3dCore.FUN_0052b200();
      }
      SetTargets6f4a80(output, 0, output_lod);
      FUN_006e7020(program);
      PCDeviceSetVertexShaderConstantsF(0, &vertical[0].x, 4);
      PCDeviceSetVertexShaderConstantsF(4, output_bias, 1);
      PCDeviceSetPixelShaderConstantsF(0, weights, 1);
      nueffecttex_s *out = output;
      SetStageAddress6f87d0(out, 3, 3);
      SetStageFilter6f87d0(out, 2, 10);
      SetStageLod6f7080(out, output_lod, output_lod);
      SetStageAddress6f87d0(g_unk029f3e5c, 3, 3);
      SetStageFilter6f87d0(g_unk029f3e5c, 2, 2);
      BindStageChecked6f7080(0, g_unk029f3e5c);
      BindStageChecked6f7080(1, g_unk029f3e5c);
      BindStageChecked6f7080(2, g_unk029f3e5c);
      BindStageChecked6f7080(3, g_unk029f3e5c);
      d3dCore.FUN_0052b200();
      input = output;
      input_lod = output_lod;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006f7a40
NuMainFilter::NuMainFilter() {
  if (!g_PCSettings.use_hires)
    blur_gain = 0.25f;
}

// FUNCTION: LEGOBATMAN 0x006f7ab0
bool NuMainFilterGen::isEnabled() { return active_filter_count != 0; }

// SYNTHETIC: LEGOBATMAN 0x006f7ac0 NuMainFilter::~NuMainFilter
// SYNTHETIC: LEGOBATMAN 0x006fa8b0 NuMainFilter::`scalar deleting destructor'

struct Unk6f87d0Sampler3 {
  u32 low : 17;
  u32 min_filter : 3; // 17
  u32 mag_filter : 3; // 20
  u32 mip_filter : 3; // 23
};

struct Unk6f7b30Params {
  char pad0[4];
  f32 near_angle; // 0x04
  f32 near_scale; // 0x08
  f32 far_angle;  // 0x0c
  f32 far_scale;  // 0x10
  f32 intensity;  // 0x14
  char pad18[8];
  f32 blend; // 0x20
  char pad24[4];
  i32 directional;          // 0x28
  NUVEC direction;          // 0x2c
  f32 direction_near_angle; // 0x38
  f32 direction_far_scale;  // 0x3c
  f32 direction_far_angle;  // 0x40
  f32 direction_near_scale; // 0x44
  f32 direction_bias;       // 0x48
};

struct __declspec(align(16)) Unk6f7b30Vec {
  union {
    struct {
      f32 x, y, z;
    };
    NUVEC xyz;
  };
  f32 w; // 0x0c
  Unk6f7b30Vec() {}
};

struct Unk6f7b30View {
  char pad0[0x20];
  nushaderprogram_s *directional_plain; // 0x20
  char pad24[4];
  nushaderprogram_s *directional_program; // 0x28
  char pad2c[0x70 - 0x2c];
  f32 program_scale; // 0x70
  char pad74[0x7c - 0x74];
  Unk6f7b30Params *bloom; // 0x7c
  char pad80[0x150 - 0x80];
  nushaderprogram_s *plain;   // 0x150
  nushaderprogram_s *program; // 0x154
  u32 uniforms[4];            // 0x158
};

// GLOBAL: LEGOBATMAN 0x029dcbf8
nushaderprogram_s *NuPostFilter::blurSM1Program;
extern NUMTX g_unk029965b0;

static void SetVec6f7b30(Unk6f7b30Vec &output, f32 x, f32 y, f32 z, f32 w) {
  output.x = x;
  output.y = y;
  output.z = z;
  output.w = w;
}

static void NormVec6f7b30(Unk6f7b30Vec &output, Unk6f7b30Vec &input) {
  NuVecNorm(&output.xyz, &input.xyz);
  output.w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x006f7b30
void NuMainFilter::RenderBloom() {
  Unk6f7b30View *self = (Unk6f7b30View *)this;
  i32 mode = g_unk029dcc24;
  nueffecttex_s *src = d3dCore.render_textures[0];
  d3dCore.FUN_0052b150((char *)&attachment, (enum _D3DTEXTUREFILTERTYPE)2);
  NuPostFilter::blurSM1(g_unk029dcc08, 0, g_unk029dcc08, 0, 2, 1, false, 1.0f,
                        NuPostFilter::blurSM1Program);
  FUN_006f49e0(mode);
  nushaderprogram_s *program;
  if (self->bloom->directional) {
    program = mode == 3 && src ? self->directional_program : self->program;
  } else {
    program = mode == 3 && src ? self->directional_plain : self->plain;
  }
  FUN_006e7020(program);
  if (PCDeviceHardwareVertexProcessingPC < 4) {
    NUMTX view_inverse;
    NuMtxInvH(&view_inverse, (NUMTX *)((char *)&g_unk00b109d0));
    PCDeviceSetVertexShaderConstantsF(12, &view_inverse.m00, 4);
    f32 fovy;
    f32 aspect;
    f32 z_near;
    f32 z_far;
    NuMtxGetPerspectiveD3D(&g_unk029965b0, &fovy, &aspect, &z_near, &z_far);
    __declspec(align(16)) NUVEC4 depth = {z_near, z_far, z_far - z_near,
                                          1.0f / g_unk029965b0.m22};
    PCDeviceSetVertexShaderConstantsF(49, &depth.x, 1);
    __declspec(align(16)) NUVEC4 frustum;
    NuMtxGetFrustumD3D(&g_unk029965b0, &frustum.x, &frustum.y, &frustum.z,
                       &frustum.w, &z_near, &z_far);
    frustum.y = frustum.y - frustum.x;
    frustum.w = frustum.w - frustum.z;
    PCDeviceSetVertexShaderConstantsF(50, &frustum.x, 1);
  }
  f32 blend = self->bloom->blend / 10.0;
  f32 intensity = self->bloom->intensity * self->program_scale;
  __declspec(align(16)) NUVEC4 primary = {intensity, blend, 0.0f, 0.0f};
  PCDeviceSetVertexShaderConstantsF(self->uniforms[0], &primary.x, 1);
  f32 scale_range = (self->bloom->far_scale - self->bloom->near_scale) *
                    self->bloom->intensity;
  f32 near_angle = self->bloom->near_angle / 180.0;
  f32 angle_range = 180.0 / (self->bloom->far_angle - self->bloom->near_angle);
  __declspec(align(16)) NUVEC4 threshold = {
      self->bloom->near_scale * self->bloom->intensity, scale_range, near_angle,
      angle_range};
  PCDeviceSetVertexShaderConstantsF(self->uniforms[1], &threshold.x, 1);
  if (self->bloom->directional) {
    f32 directional_range =
        (self->bloom->direction_far_scale - self->bloom->direction_near_scale) *
        self->bloom->intensity;
    f32 direction_angle =
        self->bloom->direction_near_angle * 3.1415927410125732 / 180.0;
    f32 direction_angle_range = 180.0 / ((self->bloom->direction_far_angle -
                                          self->bloom->direction_near_angle) *
                                         3.1415927410125732);
    __declspec(align(16)) NUVEC4 directional = {
        self->bloom->intensity * self->bloom->direction_near_scale,
        directional_range, direction_angle, direction_angle_range};
    PCDeviceSetVertexShaderConstantsF(self->uniforms[2], &directional.x, 1);
    const NUVEC *source = &self->bloom->direction;
    f32 direction_y = source->y;
    f32 direction_z = source->z;
    Unk6f7b30Vec direction;
    SetVec6f7b30(direction, source->x, direction_y, direction_z, 1.0f);
    NormVec6f7b30(direction, direction);
    direction.w = self->bloom->direction_bias;
    PCDeviceSetVertexShaderConstantsF(self->uniforms[3], &direction.x, 1);
  }
  if (mode == 3 && src) {
    Unk6f87d0Sampler3 *s = (Unk6f87d0Sampler3 *)&(src)->flags;
    s->min_filter = 2;
    s->mag_filter = 2;
    s->mip_filter = 0;
    PCGraphicsBindStageTexture(0, src);
  }
  SetStageFilter6f87d0(g_unk029dcc08, 2, 2);
  SetStageAddress6f87d0(g_unk029dcc08, 3, 3);
  PCGraphicsBindStageTexture(3, g_unk029dcc08);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  if (mode == 3 && src) {
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xf, 0);
  } else {
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0x13, 2);
    PCDeviceSetRenderState(0x14, 2);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0xf, 0);
    d3dCore.FUN_0052bb00(0, 1, 0);
  }
  d3dCore.DrawGrid();
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTexture(3, 0);
  d3dCore.FUN_0052bb00(0, 0, 0);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    FUN_006e7280((numtx_s *)((char *)&g_unk00b109d0), &g_unk029965b0);
  }
}

// GLOBAL: LEGOBATMAN 0x00897bf0
static i32 g_unk00897bf0 = 1024;
// GLOBAL: LEGOBATMAN 0x00897bf4
static i32 g_unk00897bf4 = 1024;
// GLOBAL: LEGOBATMAN 0x00897c00
extern i32 g_unk00897c00;

struct EffectTexFlagsView {
  u32 pad[8];
  i32 flags; // 0x20
};

// FUNCTION: LEGOBATMAN 0x006f7fc0
void NuDeferredFilter::initTextureResources(i32 width, i32 height) {
  if (g_PCSettings.shadow_method != 2)
    return;
  if (d3dCore.f750) {
    for (i32 i = 0; i < g_unk00897c00; i++) {
      nueffecttex_s *t = NuEffectTexAlloc();
      FUN_006e4eb0(t, g_unk00897bf0, g_unk00897bf4, 1, 1, 0, 0xe);
      shadow_color[i] = t;
      ((EffectTexFlagsView *)shadow_color[i])->flags =
          (((EffectTexFlagsView *)shadow_color[i])->flags & 0xfc13ffff) |
          0x120000;
    }
    for (i32 i = 0; i < g_unk00897c00; i++) {
      if (i == 0) {
        nueffecttex_s *t = NuEffectTexAlloc();
        FUN_006e4eb0(t, g_unk00897bf0, g_unk00897bf4, 1, 1, 0, 0xf);
        shadow_depth[0] = t;
      } else
        shadow_depth[i] = shadow_depth[0];
    }
  } else {
    for (i32 i = 0; i < g_unk00897c00; i++) {
      nueffecttex_s *t = NuEffectTexAlloc();
      FUN_006e4eb0(t, g_unk00897bf0, g_unk00897bf4, 1, 1, 0, 0xf);
      shadow_depth[i] = t;
    }
    for (i32 i = 0; i < g_unk00897c00; i++) {
      if (i == 0) {
        nueffecttex_s *t = NuEffectTexAlloc();
        FUN_006e4eb0(t, g_unk00897bf0, g_unk00897bf4, 1, 1, 0, 0xe);
        shadow_color[0] = t;
      } else
        shadow_color[i] = shadow_color[0];
    }
  }
  NuDeferredFilterGen::initTextureResources(width, height);
}

// FUNCTION: LEGOBATMAN 0x006f8210
void NuMotionAccumFilter::initTextureResources(i32 width, i32 height) {
  NuMotionAccumFilterGen::initTextureResources(width, height);
  texture = NuEffectTexCreate2D(width, height, 1, 1, 2);
}

extern "C" f64 tan(f64 x);
// GLOBAL: LEGOBATMAN 0x029de3c9
static char g_unk029de3c9;
// GLOBAL: LEGOBATMAN 0x029de408
static f32 g_unk029de408;
// GLOBAL: LEGOBATMAN 0x029f3e2c
extern nushaderprogram_s *g_unk029f3e2c;

static void Unk6f8c00Bind(u32 stage, nueffecttex_s *tex) {
  u32 *flags = &tex->sampler[0];
  *flags = (*flags & 0xfc13dbff) | 0x121b00;
  BindStage6f7080(stage, tex);
}

struct Unk6f8c00Size {
  u32 width;
  u32 height;
};

static f32 Unk6f8c00Tan(f32 x) { return (f32)tan(x); }

// FUNCTION: LEGOBATMAN 0x006f8c00
void NuSSAOFilter::render() {
  i32 mode = g_unk029dcc24;
  f32 fovy;
  f32 aspect;
  f32 near_z;
  f32 far_z;
  NuMtxGetPerspectiveD3D(&g_unk029965b0, &fovy, &aspect, &near_z, &far_z);
  f32 tan_half = Unk6f8c00Tan(fovy * 3.1415927410125732 / 360.0);
  f32 p0 = params->f00;
  f32 radians = params->f0c * 3.1415927410125732 / 180.0;
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  FUN_006f49e0(mode);
  if (mode == 3) {
    FUN_006e7020(g_unk029f3e2c);
    BindStageChecked6f7080(0, d3dCore.render_textures[0]);
    d3dCore.FUN_0052b200();
  }
  FUN_006e7020(program);
  f32 c[4];
  c[0] = p0;
  c[1] = params->f04;
  c[2] = params->f08;
  f64 inverse = 1.0 / p0;
  c[3] = inverse;
  PCDeviceSetPixelShaderConstantsF(0x6e, c, 1);
  f32 tan_radians = Unk6f8c00Tan(radians);
  c[0] = radians;
  c[1] = tan_radians;
  c[2] = p0 * p0;
  c[3] = inverse * inverse;
  PCDeviceSetPixelShaderConstantsF(0x6f, c, 1);
  c[0] = params->f10;
  c[1] = params->f14 + params->f10;
  c[2] = 1.0f / params->f14;
  c[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0x70, c, 1);
  c[0] = aspect * (1.0f / tan_half);
  c[1] = 1.0f / tan_half;
  c[2] = tan_half / aspect;
  c[3] = tan_half;
  PCDeviceSetPixelShaderConstantsF(0x71, c, 1);
  PCDeviceSetVertexShaderConstantsF(0x71, c, 1);
  {
    i32 width, height;
    Unk_006ea580(&width, &height);
  }
  Unk6f8c00Size size;
  size.width = PS2_REZ_W;
  size.height = PS2_REZ_H;
  c[0] = (f32)size.width;
  c[1] = (f32)size.height;
  c[2] = 1.0f / c[0];
  c[3] = 1.0f / c[1];
  PCDeviceSetPixelShaderConstantsF(0x72, c, 1);
  PCDeviceSetPixelShaderConstantsF(0x73, &samples[0].x,
                                   (sample_count * 4 + 3) / 4);
  nueffecttex_s *tex = d3dCore.render_textures[1];
  Unk6f8c00Bind(1, tex);
  tex = d3dCore.depth_texture;
  if (!tex)
    tex = d3dCore.render_textures[3];
  Unk6f8c00Bind(2, tex);
  PCDeviceSetSamplerState(3, 1, 3);
  PCDeviceSetSamplerState(3, 2, 3);
  PCDeviceSetSamplerState(3, 5, 1);
  PCDeviceSetSamplerState(3, 6, 1);
  PCDeviceSetSamplerState(3, 7, 0);
  PCDeviceSetTexture(3, g_unk029dcc1c);
  if (g_unk029de3c9) {
    PCDeviceSetRenderState(0x34, 1);
    PCDeviceSetRenderState(0xb9, 0);
    PCDeviceSetRenderState(0x38, 6);
    PCDeviceSetRenderState(0x37, 1);
    PCDeviceSetRenderState(0x35, 1);
    PCDeviceSetRenderState(0x36, 1);
    PCDeviceSetRenderState(0x39, 0);
    PCDeviceSetRenderState(0x3a, 0x40);
    PCDeviceSetRenderState(0x3b, -1);
  }
  if (!PCDeviceStateCacheEnabled || g_unk009d6978.state_key != 1) {
    PCDeviceSetRenderState(0xce, 0);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 6);
    g_unk009d6978.state_key = 1;
  }
  d3dCore.FUN_0052b200();
  PCDeviceSetRenderState(0x34, 0);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
}

static void Unk6f8280Bind(u32 stage, nueffecttex_s *tex) {
  if (tex) {
    const u32 *tuple = tex->sampler;
    if (PCDeviceSamplerInvalidation[stage][0] != tuple[0] ||
        PCDeviceSamplerInvalidation[stage][1] != tuple[1]) {
      PCGraphicsSetSamplerTuple(stage, tuple);
    }
    PCDeviceSetTexture(stage, tex->resource);
  } else {
    PCDeviceSetTexture(stage, 0);
  }
}

static void Unk6f8280SetShaders(nushaderprogram_s *s) {
  if (s) {
    if (g_curShaders.vertex != s->vertex) {
      PCDeviceSetVertexShader((IDirect3DVertexShader9 *)s->vertex);
      g_curShaders.vertex = s->vertex;
    }
    if (g_curShaders.pixel != s->pixel) {
      PCDeviceSetPixelShader((IDirect3DPixelShader9 *)s->pixel);
      g_curShaders.pixel = (IDirect3DPixelShader9 *)s->pixel;
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_curShaders.vertex = 0;
    g_curShaders.pixel = 0;
  }
}

static __forceinline void Unk6f8280Target(nueffecttex_s *tex) {
  CD3DCore *core = &d3dCore;
  nueffecttex_s *color = tex;
  nueffecttex_s *zero = 0;
  if (color) {
    color->f30 = ((u32)nuapi.frame_count);
    g_unk029dddd0.AttachTex2D(color, 0, (char)(u32)zero);
    core->FUN_0052d130(&g_unk029dddd0, (i32)zero);
  } else {
    core->FUN_0052d130((PC_EFFECT_SURFACE *)zero, (i32)zero);
  }
  core->SetDepthSurfaceFrom((PC_EFFECT_SURFACE *)zero);
  if (g_unk029dcc24 != 4) {
    core->FUN_0052d130((PC_EFFECT_SURFACE *)zero, 1);
    core->FUN_0052d130((PC_EFFECT_SURFACE *)zero, 2);
    core->FUN_0052d130((PC_EFFECT_SURFACE *)zero, 3);
  }
  g_unk029dcc28 = color;
  g_unk029dcc2c = zero;
  if (color) {
    u32 h = color->height;
    u32 w = color->width;
    g_nutex_viewport.MinZ = 0.0f;
    g_nutex_viewport.X = 0;
    g_nutex_viewport.MaxZ = 1.0f;
    g_nutex_viewport.Y = 0;
    g_nutex_viewport.Width = w;
    g_nutex_viewport.Height = h;
    NuVpSubmit(&g_nutex_viewport);
  }
  g_unk029dcc24 = 4;
}

// FUNCTION: LEGOBATMAN 0x006f8280
void NuMotionAccumFilter::render() {
  f32 w[256];
  i32 mode = g_unk029dcc24;
  nueffecttex_s *src = d3dCore.render_textures[0];
  if (d3dCore.multisample_index_638) {
    d3dCore.FUN_0052d320(src);
  }
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  f32 sum = 0.0f;
  u32 *st = src->sampler;
  *st = (*st & 0xfc13dbff) | 0x121b00;
  ((Unk6f3d80Fx *)accumulation_texture)->flags =
      (((Unk6f3d80Fx *)accumulation_texture)->flags & 0xfc13ffff) | 0x120000;
  ((Unk6f3d80Fx *)accumulation_texture)->flags =
      (((Unk6f3d80Fx *)accumulation_texture)->flags & 0xffffdbff) | 0x1b00;
  for (i32 i = 0; i < f10; i++) {
    f32 x = (f32)(i + 1) / f10;
    f32 v = NuPowCached(x, f18);
    w[i] = v;
    sum += v;
  }
  for (i32 i = 0; i < f10; i++) {
    w[i] = w[i] * (1.0f / sum);
  }
  sum = 0.0f;
  for (i32 i = 0; i < f10; i++) {
    sum += w[i];
    w[i] = w[i] / sum;
  }
  if (frames > 1 && this->mode > f10) {
    for (i32 i = 0; i < f10; i++) {
      w[i] = w[i] / (f32)frames;
    }
  }
  if (current_frame == 0 && frames > 1) {
    Unk6f8280Target(texture);
    PCDeviceClear(0, 0, 1, 0, 1.0f, 0);
  }
  Unk6f8280SetShaders(program);
  i32 idx = current_frame;
  if (this->mode > f10) {
    idx = idx / frames;
  }
  f32 c[4];
  c[0] = w[idx];
  c[1] = 0.0f;
  c[2] = 0.0f;
  c[3] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0x8a, c, 1);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0xf, 0);
  if (PCDeviceSamplerInvalidation[0][0] != st[0] ||
      PCDeviceSamplerInvalidation[0][1] != st[1]) {
    PCGraphicsSetSamplerTuple(0, st);
  }
  PCDeviceSetTexture(0, src->resource);
  Unk6f8280Bind(1, texture);
  Unk6f8280Target(accumulation_texture);
  d3dCore.FUN_0052b200();
  Unk6f8280SetShaders(g_unk029f3e2c);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0xf, 0);
  Unk6f8280Bind(0, accumulation_texture);
  FUN_006f49e0(mode);
  d3dCore.FUN_0052b200();
  nueffecttex_s *t = texture;
  texture = accumulation_texture;
  accumulation_texture = t;
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTexture(1, 0);
  current_frame++;
  if (current_frame == this->mode)
    current_frame = 0;
}

struct PairIterPostInc {
  struct View {
    char pad0[8];
    Pair8 *end;
  } *container;
  Pair8 *ptr;
  PairIterPostInc PostInc(int);
};

struct DebrisParticle { // 0x20
  NUVEC position;       // 0x00
  f32 start_time;       // 0x0c
  NUVEC momentum;       // 0x10
  f32 inverse_lifetime; // 0x1c
};

struct DebrisChunk {
  i8 command; // 0x0
  u8 pad_1[0x4 - 0x1];
  DebrisChunk *next; // 0x4
  u8 pad_8[0x20 - 0x8];
  DebrisParticle particles[32]; // 0x20
};

struct DebrisMaterial {
  u8 pad0[0x99];
  u8 kind;
};

struct DebrisPacket { // 0x14
  u8 use_system_memory;
  u8 pad1[3];
  u32 buffer_index;
  i32 first_vertex;
  i32 vertex_count;
  void *material;
};

void NuRndrParticleSetRepeat(NUVEC *position);
i32 FUN_006ee460(void);
// GLOBAL: LEGOBATMAN 0x029dcd28
static DebrisPacket *NuDebrisCurrentPacket = 0;

// FUNCTION: LEGOBATMAN 0x006f9d80
void BuildDebrisVerts(DebrisPartHeader *header, DebrisChunk *chunk,
                      DebrisMaterial *material, f32 time, NUMTX *matrix,
                      i32 particle_type, f32 unused_a, f32 unused_b,
                      f32 unused_c, f32 near_clip) {
  u32 emitted = 0;
  f32 u0;
  f32 v0;
  f32 u1;
  f32 v1;
  i32 i;
  if (material->kind == 0x97) {
    u0 = 0.0f;
    u1 = 1.0f;
    v1 = 1.0f;
    v0 = 0.0f;
  } else {
    u0 = header->u0;
    u1 = header->u1;
    v0 = header->v0;
    v1 = header->v1;
  }
  for (i = 0; i != 32; ++i) {
    DebrisParticle *particle = &chunk->particles[i];
    f32 age = time - particle->start_time;
    u32 frame_index = (u32)(age * particle->inverse_lifetime);
    if (frame_index < 63) {
      f32 fraction = age * particle->inverse_lifetime - (f32)frame_index;
      f32 distance;
      DebrisFrame *first = &header->frames[frame_index];
      NUVEC position;
      NUVEC rotated;
      NUVEC corners[4];
      NUVEC *corner;
      i32 count;
      u32 colour;
      u32 index;
      DebrisVertex *vertex;
      position.x = particle->position.x + particle->momentum.x * age;
      position.y = (f32)(particle->position.y + particle->momentum.y * age +
                         header->gravity * age * age * (f64)0.945f);
      position.z = particle->position.z + particle->momentum.z * age;
      rotated.x = position.x * matrix->m00 + position.y * matrix->m10 +
                  position.z * matrix->m20;
      rotated.y = position.x * matrix->m01 + position.y * matrix->m11 +
                  position.z * matrix->m21;
      rotated.z = position.x * matrix->m02 + position.y * matrix->m12 +
                  position.z * matrix->m22;
      NuRndr_DebrisMtx.m30 = rotated.x + matrix->m30;
      NuRndr_DebrisMtx.m31 = rotated.y + matrix->m31;
      NuRndr_DebrisMtx.m32 = rotated.z + matrix->m32;
      if (particle_type == 6 || particle_type == 7) {
        NuRndrParticleSetRepeat((NUVEC *)&NuRndr_DebrisMtx.m30);
      }
      distance = (*(DebrisPlane *)&g_unk00b111d8).y * NuRndr_DebrisMtx.m31 +
                 (*(DebrisPlane *)&g_unk00b111d8).x * NuRndr_DebrisMtx.m30 +
                 (*(DebrisPlane *)&g_unk00b111d8).z * NuRndr_DebrisMtx.m32 +
                 (*(DebrisPlane *)&g_unk00b111d8).w;
      if (distance < near_clip) {
        continue;
      }
      if (NuDebrisCurrentVertexCount + emitted + 6 > NuDebrisMaxVertexCount) {
        VARIPTR *buffer;
        DebrisPacket *packet;
        NuDebrisCurrentPacket->vertex_count += (i32)emitted;
        (*(u32 *)&NuDebrisFrameVertexCount) += emitted;
        emitted = 0;
        if (FUN_006ee460() == 0) {
          return;
        }
        ((VARIPTR *)((Unk006f16d0Cursor *)NuDisplayListStreamCursor))->addr =
            (((VARIPTR *)((Unk006f16d0Cursor *)NuDisplayListStreamCursor))
                 ->addr +
             15) &
            ~15;
        buffer = (VARIPTR *)((Unk006f16d0Cursor *)NuDisplayListStreamCursor);
        packet = (DebrisPacket *)buffer->void_ptr;
        packet->material = NuDebrisCurrentPacket->material;
        packet->use_system_memory = (u8)NuDebrisUseSystemMemory;
        packet->buffer_index = NuDebrisCurrentBufferIndex;
        packet->first_vertex = (i32)NuDebrisCurrentVertexCount;
        packet->vertex_count = 0;
        buffer->addr += sizeof(*packet);
        NuDebrisCurrentPacket = packet;
        AddParticleGroupToDisplayList((PartPacket_s *)packet);
      }
      corners[0].x = first[1].position.x * fraction +
                     first->position.x * (1.0f - fraction);
      corners[0].y = first[1].position.y * fraction +
                     first->position.y * (1.0f - fraction);
      corners[0].z = first[1].position.z * fraction +
                     first->position.z * (1.0f - fraction);
      corners[1].x =
          first[1].corner1.x * fraction + first->corner1.x * (1.0f - fraction);
      corners[1].y =
          first[1].corner1.y * fraction + first->corner1.y * (1.0f - fraction);
      corners[1].z =
          first[1].corner1.z * fraction + first->corner1.z * (1.0f - fraction);
      corners[2].x =
          first[1].corner2.x * fraction + first->corner2.x * (1.0f - fraction);
      corners[2].y =
          first[1].corner2.y * fraction + first->corner2.y * (1.0f - fraction);
      corners[2].z =
          first[1].corner2.z * fraction + first->corner2.z * (1.0f - fraction);
      corners[3].x = (corners[1].x - corners[2].x) + corners[0].x;
      corners[3].y = (corners[1].y - corners[2].y) + corners[0].y;
      corners[3].z = (corners[1].z - corners[2].z) + corners[0].z;
      corner = corners;
      for (count = 4; count != 0; --count) {
        NuVecMtxTransform(corner, corner, &NuRndr_DebrisMtx);
        ++corner;
      }
      colour = first->colour;
      index = NuDebrisCurrentVertexCount + emitted;
      NuDebrisVertexData[index].position = corners[0];
      NuDebrisVertexData[index].colour = colour;
      vertex = &NuDebrisVertexData[index];
      vertex->u = u0;
      vertex->v = v1;
      NuDebrisVertexData[index + 1].position = corners[2];
      NuDebrisVertexData[index + 1].colour = colour;
      vertex = &NuDebrisVertexData[index];
      vertex[1].u = u1;
      vertex[1].v = v1;
      NuDebrisVertexData[index + 2].position = corners[1];
      NuDebrisVertexData[index + 2].colour = colour;
      vertex = &NuDebrisVertexData[index];
      vertex[2].u = u1;
      vertex[2].v = v0;
      NuDebrisVertexData[index + 3].position = corners[0];
      NuDebrisVertexData[index + 3].colour = colour;
      vertex = &NuDebrisVertexData[index];
      vertex[3].u = u0;
      vertex[3].v = v1;
      NuDebrisVertexData[index + 4].position = corners[1];
      NuDebrisVertexData[index + 4].colour = colour;
      vertex = &NuDebrisVertexData[index];
      vertex[4].u = u1;
      vertex[4].v = v0;
      NuDebrisVertexData[index + 5].position = corners[3];
      NuDebrisVertexData[index + 5].colour = colour;
      vertex = &NuDebrisVertexData[index];
      vertex[5].u = u0;
      vertex[5].v = v0;
      emitted += 6;
    }
  }
  NuDebrisCurrentPacket->vertex_count += (i32)emitted;
  NuDebrisCurrentVertexCount += emitted;
  (*(u32 *)&NuDebrisFrameVertexCount) += emitted;
}

// FUNCTION: LEGOBATMAN 0x006fa2d0
PairIterPostInc PairIterPostInc::PostInc(int) {
  PairIterPostInc tmp = *this;
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  ++ptr;
  return tmp;
}

struct PairIterPostInc2 {
  struct View {
    char pad0[8];
    Pair8 *end;
  } *container;
  Pair8 *ptr;
  PairIterPostInc2 PostInc(int);
};

// FUNCTION: LEGOBATMAN 0x006fa310
PairIterPostInc2 PairIterPostInc2::PostInc(int) {
  PairIterPostInc2 tmp = *this;
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  ++ptr;
  return tmp;
}

struct Unk6f9820Obj {
  char pad0[0x50];
  void **items; // 0x50
  i32 count;    // 0x54
};

// GLOBAL: LEGOBATMAN 0x009a22d4
static f32 g_unk009a22d4 = 40000.0f;

// FUNCTION: LEGOBATMAN 0x006f87d0
void NuSpeedBlurFilter::render() {
  __declspec(align(16)) NUVEC4 scale;
  scale.x = 0.0f;
  scale.y = cam->scale * g_unk009a22d4;
  i32 mode = g_unk029dcc24;
  nueffecttex_s *src = d3dCore.render_textures[0];
  __declspec(align(16)) NUVEC4 blur = computeBlurVec();
  d3dCore.FUN_0052d240(g_unk029dcc08);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  if (mode == 3 && src) {
    FUN_006e7020(g_unk029f3e2c);
    PCGraphicsBindStageTexture(0, src);
    d3dCore.FUN_0052b200();
  }
  FUN_006e7020(program);
  PCDeviceSetVertexShaderConstantsF(constant, &scale.x, 2);
  SetStageFilter6f87d0(g_unk029dcc08, 2, 2);
  SetStageAddress6f87d0(g_unk029dcc08, 3, 3);
  PCGraphicsBindStageTexture(0, g_unk029dcc08);
  if (PCDeviceHardwareVertexProcessingPC <= 1) {
    PCGraphicsBindStageTexture(1, g_unk029dcc08);
    PCGraphicsBindStageTexture(2, g_unk029dcc08);
    PCGraphicsBindStageTexture(3, g_unk029dcc08);
  }
  PCDeviceSetRenderState(0x1b, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x13, 5);
  PCDeviceSetRenderState(0x14, 6);
  PCDeviceSetRenderState(0xab, 1);
  FUN_006f49e0(mode);
  d3dCore.DrawGrid();
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
}

// FUNCTION: LEGOBATMAN 0x006f8a70
void NuProcessColourFilter::render() {
  i32 mode = g_unk029dcc24;
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e7020(program);
  PCDeviceSetPixelShaderConstantsF(constant, constants, 1);
  PCDeviceSetPixelShaderConstantsF(constant + 1, constants + 4, 1);
  d3dCore.FUN_0052d240(g_unk029dcc0c);
  SetStageFilter6f87d0(g_unk029dcc0c, 1, 1);
  SetStageAddress6f87d0(g_unk029dcc0c, 3, 3);
  PCGraphicsBindStageTexture(0, g_unk029dcc0c);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x13, 2);
  PCDeviceSetRenderState(0x14, 1);
  PCDeviceSetRenderState(0xab, 1);
  FUN_006f49e0(mode);
  d3dCore.FUN_0052b200();
  PCDeviceSetTexture(0, 0);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
}

struct Unk6f9060Entry { // size 0x78
  char pad00[0x14];
  u8 translucent; // 0x14
  char pad15[3];
  i32 segments; // 0x18
  f32 f1c, f20, f24, f28, f2c, f30, f34, f38;
  NUVEC v3c, v48, v54, v60, v6c;
};

struct Unk6f9060List {
  i32 pad0;
  i32 count; // 0x04
  i32 pad8;
  Unk6f9060Entry *entries; // 0x0c
};

struct Unk6f9060Obj {
  Unk6f9060List *list; // 0x00
  i32 instance_count;  // 0x04
  char pad08[0x10];
  void *instance_buffer; // 0x18
  void *vertex_buffer;   // 0x1c
  void *index_buffer;    // 0x20
};

struct Unk6f9060Peel { // size 0x18
  f32 step;            // 0x00
  f32 ratio;           // 0x04
  f32 end;             // 0x08
  i32 pad0c;
  i32 only_layer; // 0x10
  i32 max_layers; // 0x14
};

// GLOBAL: LEGOBATMAN 0x009a1928
static Unk6f9060Peel g_unk009a1928 = {0.1f, 1.35f, 20.0f, -1, -1, 50};
// GLOBAL: LEGOBATMAN 0x009a1940
static Unk6f9060Peel g_unk009a1940 = {0.1f, 1.35f, 20.0f, -1, -1, 50};
// GLOBAL: LEGOBATMAN 0x009a18b8
static f32 g_unk009a18b8 = 1.0f;
// GLOBAL: LEGOBATMAN 0x029dcbcc
extern f32 g_unk029dcbcc;
// GLOBAL: LEGOBATMAN 0x029dcbd0
extern f32 g_unk029dcbd0;
void NuRndrGetFogParams(f32 *a, f32 *b, f32 *c);

// Draws the last instanced surface of a list, depth-peeled in slabs when
// NuInstSurfGeom asks for it.
// STUB: LEGOBATMAN 0x006f9060
void FUN_006f9060(Unk6f9060Obj *obj) {
  i32 instances = obj->instance_count;
  i32 layer = 0;
  i32 max_layers = 50;
  if (obj->vertex_buffer == 0 || obj->instance_buffer == 0 || obj->list == 0) {
    return;
  }
  Unk6f9060Entry *e = &obj->list->entries[obj->list->count - 1];
  Unk6f9060Peel *peel;
  if (e->translucent > 0) {
    peel = &g_unk009a1940;
  } else {
    peel = &g_unk009a1928;
  }
  f32 ratio;
  f32 end;
  // Exact, but this spelling is a guess: the zeros are dead (every one is
  // assigned before its use), but naming depth and the colours this early
  // decides the order in which the peel loop reloads its floats.
  f32 depth = 0.0f;
  f32 step = 0.0f;
  NUVEC v0 = {0.0f, 0.0f, 0.0f};
  NUVEC v1 = {0.0f, 0.0f, 0.0f};
  NUVEC v2 = {0.0f, 0.0f, 0.0f};
  NUVEC v3 = {0.0f, 0.0f, 0.0f};
  NUVEC v4 = {0.0f, 0.0f, 0.0f};
  bool layered;
  if (!NuInstSurfGeom::GetRenderDetail()) {
    layered = false;
    ratio = 10.0f;
    end = 100.0f;
    depth = 0.0f;
    step = 100.0f;
  } else {
    ratio = peel->ratio;
    max_layers = peel->max_layers;
    layered = true;
    end = peel->end;
    depth = 0.0f;
    step = peel->step;
  }
  i32 segments = e->segments;
  bool translucent = e->translucent > 0;
  f32 c[4];
  c[0] = (f32)segments;
  c[1] = translucent ? 1.0f : 0.0f;
  c[2] = e->f20;
  c[3] = e->f24;
  PCDeviceSetVertexShaderConstantsF(0xc8, c, 1);
  c[0] = e->f28;
  c[1] = 0.0f;
  c[2] = 0.0f;
  c[3] = 0.0f;
  PCDeviceSetVertexShaderConstantsF(0xc9, c, 1);
  v0 = e->v3c;
  v1 = e->v48;
  v2 = e->v54;
  v3 = e->v60;
  v4 = e->v6c;
  c[0] = v0.x;
  c[1] = v0.y;
  c[2] = v0.z;
  c[3] = 1.0f;
  PCDeviceSetPixelShaderConstantsF(0xca, c, 1);
  c[0] = v1.x;
  c[1] = v1.y;
  c[2] = v1.z;
  c[3] = 1.0f;
  PCDeviceSetPixelShaderConstantsF(0xcb, c, 1);
  c[0] = v2.x;
  c[1] = v2.y;
  c[2] = v2.z;
  c[3] = 1.0f;
  PCDeviceSetPixelShaderConstantsF(0xcc, c, 1);
  c[0] = v3.x;
  c[1] = v3.y;
  c[2] = v3.z;
  c[3] = 1.0f;
  PCDeviceSetPixelShaderConstantsF(0xcd, c, 1);
  c[0] = v4.x;
  c[1] = v4.y;
  c[2] = v4.z;
  c[3] = 1.0f;
  PCDeviceSetPixelShaderConstantsF(0xce, c, 1);
  c[0] = e->f1c;
  if (translucent) {
    c[1] = 100000.0f;
    c[2] = 0.0f;
    c[3] = 0.0f;
  } else {
    c[1] = e->f2c;
    c[2] = e->f30;
    c[3] = e->f34;
  }
  PCDeviceSetPixelShaderConstantsF(0xd3, c, 1);
  c[0] = e->f38;
  c[1] = g_unk029dcbcc;
  c[2] = g_unk029dcbd0;
  c[3] = g_unk009a18b8;
  PCDeviceSetPixelShaderConstantsF(0xd4, c, 1);
  c[0] = translucent ? 1.0f : 0.0f;
  c[1] = c[2] = c[3] = 0.0f;
  PCDeviceSetVertexShaderConstantsF(0xdb, c, 1);
  c[0] = -10000.0f;
  c[1] = 10000.0f;
  c[2] = 1000000.0f;
  c[3] = 1000000.0f;
  PCDeviceSetPixelShaderConstantsF(0xd5, c, 1);
  NUMTX m;
  NuMtxTranspose((numtx_s *)&m, (numtx_s *)((char *)&g_unk00b109d0));
  PCDeviceSetPixelShaderConstantsF(0xd6, (f32 *)&m, 4);
  NuRndrGetFogParams(&c[0], &c[1], &c[2]);
  PCDeviceSetPixelShaderConstantsF(0xda, c, 1);
  PCDeviceSetStreamSource(0, obj->vertex_buffer, 0, 0x10);
  PCDeviceSetStreamSourceFreq(0, instances | 0x40000000);
  PCDeviceSetStreamSource(1, obj->instance_buffer, 0, 0x50);
  PCDeviceSetStreamSourceFreq(1, 0x80000001);
  PCDeviceSetIndices((IDirect3DIndexBuffer9 *)obj->index_buffer);
  i32 vertices = segments * 2 + 2;
  i32 primitives = vertices - 2;
  if (layered) {
    if (translucent) {
      PCDeviceSetPixelShader((IDirect3DPixelShader9 *)g_unk029f1b30);
    } else {
      PCDeviceSetPixelShader((IDirect3DPixelShader9 *)g_unk029f1b2c);
    }
    i32 mode = g_unk029dcc24;
    FUN_006f4a80(g_nuInstSurfGeomUnk029f1b38, g_nuInstSurfGeomUnk029f1b3c, 0);
    NuMovieGrabClear(0x300, 0, 1.0f);
    g_unk009a1a7c = 0;
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 1);
    PCDeviceSetRenderState(0x17, 4);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(0xce, 0);
    PCDeviceDrawIndexedPrimitive(5, 0, 0, vertices, 0, primitives);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 6);
    PCDeviceSetRenderState(0xce, 1);
    PCDeviceSetRenderState(0xd1, 1);
    PCDeviceSetRenderState(0xcf, 2);
    PCDeviceSetRenderState(0xd0, 6);
    FUN_006f49e0(mode);
    PCGraphicsBindStageTexture(5, g_nuInstSurfGeomUnk029f1b38);
    if (translucent) {
      PCDeviceSetPixelShader((IDirect3DPixelShader9 *)g_unk029f1b28);
    } else {
      PCDeviceSetPixelShader((IDirect3DPixelShader9 *)g_unk029f1b24);
    }
    g_unk009a1a7c = 1;
    PCDeviceSetRenderState(7, 1);
    PCDeviceSetRenderState(0xe, 0);
    PCDeviceSetRenderState(0x17, 4);
    while (depth < end && layer < max_layers) {
      layer++;
      depth += step;
      step *= ratio;
    }
    while (layer > 0) {
      step /= ratio;
      layer--;
      depth -= step;
      if (peel->only_layer < 0 || peel->only_layer == layer) {
        f32 inner = step / ratio;
        c[0] = depth - inner;
        c[1] = depth + step;
        c[2] = 1.0f / (inner * 0.5);
        c[3] = 1.0f / (step * 0.5);
        if (layer == 0 && translucent) {
          c[0] = -1.0f;
          c[1] = 0.01f;
          c[2] = 1000000.0f;
          c[3] = 1000000.0f;
        }
        PCDeviceSetPixelShaderConstantsF(0xd5, c, 1);
        PCDeviceDrawIndexedPrimitive(5, 0, 0, vertices, 0, primitives);
      }
    }
  } else {
    if (translucent) {
      PCDeviceSetPixelShader((IDirect3DPixelShader9 *)g_unk029f1b28);
    } else {
      PCDeviceSetPixelShader((IDirect3DPixelShader9 *)g_unk029f1b24);
    }
    c[0] = -10000000.0f;
    c[1] = 10000000.0f;
    c[2] = 1000000.0f;
    c[3] = 1000000.0f;
    PCDeviceSetPixelShaderConstantsF(0xd5, c, 1);
    PCGraphicsBindStageTexture(5, g_nuInstSurfGeomUnk029f1b38);
    if (translucent) {
      g_unk009a1a7c = 1;
      PCDeviceSetRenderState(7, 1);
      PCDeviceSetRenderState(0xe, 0);
      PCDeviceSetRenderState(0x17, 4);
    } else {
      g_unk009a1a7c = 0;
      PCDeviceSetRenderState(7, 1);
      PCDeviceSetRenderState(0xe, 1);
      PCDeviceSetRenderState(0x17, 4);
    }
    PCDeviceDrawIndexedPrimitive(5, 0, 0, vertices, 0, primitives);
  }
  PCDeviceSetStreamSource(0, 0, 0, 0);
  PCDeviceSetStreamSourceFreq(0, 1);
  PCDeviceSetStreamSourceFreq(1, 1);
}

// GLOBAL: LEGOBATMAN 0x0085caec
extern f32 g_unk0085caec;
// GLOBAL: LEGOBATMAN 0x009a22d8
static char g_unk009a22d8 = 1;
// GLOBAL: LEGOBATMAN 0x029dcd84
nushaderprogram_s *g_unk029dcd84;
// GLOBAL: LEGOBATMAN 0x029f3e54
extern nushaderprogram_s *g_unk029f3e54;

static __forceinline void BindBackBuffer6f9820(void) {
  d3dCore.FUN_0052d040();
  g_unk029dcc24 = 3;
  i32 w = 0;
  i32 h = 0;
  Unk_006ea580(&w, &h);
  g_nutex_viewport.X = 0;
  g_nutex_viewport.Y = 0;
  g_nutex_viewport.Width = w;
  g_nutex_viewport.Height = h;
  g_nutex_viewport.MinZ = 0.0f;
  g_nutex_viewport.MaxZ = 1.0f;
  NuVpSubmit(&g_nutex_viewport);
}

// FUNCTION: LEGOBATMAN 0x006f9820
static void FUN_006f9820(Unk6f9820Obj *obj, char skip_post) {
  f32 v = g_unk009a2344;
  i32 mode = g_PCSettings.dynamic_light_quality;
  if (mode == 2) {
    return;
  }
  if (obj->count == 0) {
    union {
      f32 f;
      u32 u;
    } d;
    d.f = v - 1.0;
    u32 bits = d.u;
    bits &= 0x7fffffff;
    d.u = bits;
    if (d.f < 0.001f) {
      return;
    }
  }
  CD3DCore *core = &d3dCore;
  if (mode == 1 && obj->count > 0) {
    if (g_PCSettings.fsaa) {
      d3dCore.FUN_0052d240(g_unk029dcc0c);
    }
    BindBackBuffer6f9820();
    u32 b = (u32)(v * 255.0 * 0.5);
    u32 color = (((b | 0xffffff00) << 8 | (b & 0xff)) << 8) | (b & 0xff);
    NuMovieGrabClear(0x900, color, 0.0f);
  } else {
    u32 flags = 0;
    if (g_unk029dcc24 != 4 || g_unk029dcc2c != 0) {
      flags = 4;
    }
    PCDeviceClear(0, 0, flags, 0, 0.0f, 0);
    i32 m = g_unk029dcc24;
    if (m > 0) {
      if (m > 2) {
        if (m == 4) {
          if (g_unk029dcc28 != 0) {
            g_unk029dcc28->f34 = ((u32)nuapi.frame_count);
          }
        }
      } else {
        d3dCore.FUN_0052b0e0(m == 2);
      }
    }
  }
  d3dCore.FUN_0052bb00(0, 1, 0);
  for (i32 i = 0; i < obj->count; i++) {
    FUN_00707150((Unk7150Ctl *)obj->items[i], i);
  }
  d3dCore.FUN_0052bb00(0, 0, 0);
  if (g_PCSettings.dynamic_light_quality == 1 && obj->count > 0) {
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    PCDeviceSetRenderState(0x34, 0);
    d3dCore.FUN_0052d320(g_unk029dcc08);
    if (g_unk009a22d8) {
      NuPostFilter::blurSM1(g_unk029dcc08, 0, g_unk029dcc08, 0, 5, 1, false,
                            1.0f, NuPostFilter::blurSM1Program);
    }
    PCDeviceSetRenderState(0x16, 1);
    PCDeviceSetRenderState(0xf, 0);
    PCDeviceSetRenderState(0x1b, 0);
    PCDeviceSetRenderState(7, 0);
    PCDeviceSetRenderState(0x34, 0);
    PCDeviceSetRenderState(0x34, 0);
    if (!skip_post && !g_PCSettings.fsaa) {
      FUN_006f49e0(1);
      PCDeviceSetRenderState(0x1b, 1);
      PCDeviceSetRenderState(0x13, 9);
      PCDeviceSetRenderState(0x14, 3);
      PCDeviceSetRenderState(0xab, 1);
      FUN_006e7020(g_unk029f3e2c);
      PCGraphicsBindStageTexture(0, g_unk029dcc08);
      d3dCore.FUN_0052bb00(0, 1, 0);
      d3dCore.FUN_0052b200();
    } else {
      BindBackBuffer6f9820();
      PCDeviceSetRenderState(0x1b, 0);
      FUN_006e7020(g_unk029dcd84);
      if (g_PCSettings.fsaa) {
        PCGraphicsBindStageTexture(0, g_unk029dcc0c);
      } else {
        PCGraphicsBindStageTexture(0, d3dCore.render_textures[0]);
      }
      PCGraphicsBindStageTexture(1, g_unk029dcc08);
      d3dCore.FUN_0052b200();
    }
  } else {
    union {
      f32 f;
      u32 u;
    } d;
    d.f = v - 1.0;
    u32 bits = d.u;
    bits &= 0x7fffffff;
    d.u = bits;
    if (d.f >= 0.001f) {
      PCDeviceSetRenderState(0x16, 1);
      PCDeviceSetRenderState(0xf, 0);
      PCDeviceSetRenderState(0x1b, 0);
      PCDeviceSetRenderState(7, 0);
      PCDeviceSetRenderState(0x34, 0);
      PCDeviceSetRenderState(0x34, 1);
      PCDeviceSetRenderState(0xb9, 0);
      PCDeviceSetRenderState(7, 0);
      PCDeviceSetRenderState(0x38, 3);
      PCDeviceSetRenderState(0x36, 1);
      PCDeviceSetRenderState(0x37, 2);
      PCDeviceSetRenderState(0x35, 2);
      PCDeviceSetRenderState(0x39, 0);
      PCDeviceSetRenderState(0x3a, 0xff);
      PCDeviceSetRenderState(0x3b, 0xff);
      PCDeviceSetRenderState(0x16, 1);
      PCDeviceSetRenderState(0xce, 0);
      PCDeviceSetRenderState(0x1b, 1);
      PCDeviceSetRenderState(0x13, 9);
      PCDeviceSetRenderState(0x14, 3);
      PCDeviceSetRenderState(0xab, 1);
      f32 half = v * 0.5;
      f32 c[4];
      c[0] = half;
      c[1] = half;
      c[2] = half;
      c[3] = 1.0f;
      FUN_006e7020(g_unk029f3e54);
      PCDeviceSetPixelShaderConstantsF(0, c, 1);
      d3dCore.FUN_0052bb00(0, 1, 0);
      d3dCore.FUN_0052b200();
    }
  }
  d3dCore.FUN_0052bb00(0, 0, 0);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    FUN_006e7280((numtx_s *)((char *)&g_unk00b109d0),
                 (numtx_s *)((char *)&g_unk029965b0));
  }
}

// SYNTHETIC: LEGOBATMAN 0x006fa350 std::_Vector_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::_Vector_iterator

// SYNTHETIC: LEGOBATMAN 0x006fa390 std::_Vector_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::_Vector_iterator

// SYNTHETIC: LEGOBATMAN 0x006fa3d0 std::_Vector_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::operator+

// SYNTHETIC: LEGOBATMAN 0x006fa410 std::_Vector_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::operator+

// FUNCTION: LEGOBATMAN 0x006fa450
Unk006f6a30Item *FUN_006fa450(i32 a, Unk006f6a30Pool *pool) {
  return pool->Alloc();
}

// FUNCTION: LEGOBATMAN 0x006fa460
POST_SHADER_PROGRAM *FUN_006fa460(i32 a, POST_SHADER_PROGRAM_POOL *pool) {
  return pool->Allocate();
}

// SYNTHETIC: LEGOBATMAN 0x006fa470 std::fill<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006fa4a0 std::fill<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006fa4d0 std::_Uninit_fill_n<POST_VERTEX_SHADER_CACHE_ENTRY *, unsigned int, POST_VERTEX_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006fa500 std::_Uninit_fill_n<POST_PIXEL_SHADER_CACHE_ENTRY *, unsigned int, POST_PIXEL_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006fa530 std::_Destroy_range<POST_VERTEX_SHADER_CACHE_ENTRY>(POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY * &, std::_Nonscalar_ptr_iterator_tag)

// SYNTHETIC: LEGOBATMAN 0x006fa540 std::_Move_backward_opt<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *, std::random_access_iterator_tag, std::_Undefined_move_tag>

// SYNTHETIC: LEGOBATMAN 0x006fa580 std::_Destroy_range<POST_PIXEL_SHADER_CACHE_ENTRY>(POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY * &, std::_Nonscalar_ptr_iterator_tag)

// SYNTHETIC: LEGOBATMAN 0x006fa590 std::_Move_backward_opt<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *, std::random_access_iterator_tag, std::_Undefined_move_tag>

// SYNTHETIC: LEGOBATMAN 0x006fa5d0 stdext::unchecked_uninitialized_copy<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006fa600 stdext::unchecked_uninitialized_copy<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *>

// FUNCTION: LEGOBATMAN 0x006fa630
i32 FUN_006fa630(nueffecttex_s *src) {
  Unk006f6a30Item *item = g_Unk029dd080.Alloc();
  item->target = src;
  item->texture_id = NuTexRegisterDimensions(&item->native);
  if (item->texture_id == 0) {
    g_Unk029dd080.Free(item);
    return 0;
  }
  item->native.width = src->width;
  item->native.height = src->height;
  item->native.ref_count = 1;
  memset(item->native.checksum, 0, sizeof(item->native.checksum));
  item->native.image_data = 0;
  item->native.size = 0;
  item->native.resource = src->resource;
  return item->texture_id;
}

// A helper of its own: in copy() the statics' atexit thunks would carry the
// name "NuPostFilter::copy(" and the match tool could not tell them apart.
static __forceinline void Unk6fa6d0Stretch(nueffecttex_s *a0, i32 a1,
                                           nueffecttex_s *a2, i32 a3) {
  static PC_EFFECT_SURFACE s_src;
  static PC_EFFECT_SURFACE s_dst;
  s_src.AttachTex2D(a2, a3, 0);
  s_dst.AttachTex2D(a0, a1, 0);
  bool differs = s_dst.width != s_src.width || s_dst.height != s_src.height;
  PCDeviceStretchRect(s_src.surface, 0, s_dst.surface, 0,
                      differs ? D3DTEXF_LINEAR : D3DTEXF_NONE);
}

// FUNCTION: LEGOBATMAN 0x006fa6d0
void NuPostFilter::copy(nueffecttex_s *a0, i32 a1, nueffecttex_s *a2, i32 a3,
                        nushaderprogram_s *a4, nueffecttex_s *a5) {
  if (a4 == g_unk029f3e2c) {
    Unk6fa6d0Stretch(a0, a1, a2, a3);
  } else {
    FUN_007000d0(a0, a1, a2, a3, (nushaderprogram_s *)a4, a5);
  }
}

void Unk007002c0(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                 i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                 nushaderprogram_s *program); // shader model 2 path
// GLOBAL: LEGOBATMAN 0x029f3e48
extern nushaderprogram_s *g_unk029f3e48; // blur program

// FUNCTION: LEGOBATMAN 0x006fa830
void NuPostFilter::blur7x7(nueffecttex_s *src, i32 src_level,
                           nueffecttex_s *dst, i32 dst_level, i32 a, i32 b,
                           bool c, f32 scale, nushaderprogram_s *program) {
  if (PCDeviceHardwareVertexProcessingPC >= 2)
    Unk007002c0(src, src_level, dst, dst_level, a, b, c, scale, program);
  else
    blurSM1(src, src_level, dst, dst_level, a, b, c, scale,
            NuPostFilter::blurSM1Program);
}

// FUNCTION: LEGOBATMAN 0x006fa8d0
void NuMainFilter::render() {
  if (g_PCSettings.use_hires)
    NuMainFilterGen::render();
  else if (bloom_enabled)
    RenderBloom();
}

// FUNCTION: LEGOBATMAN 0x006fa8f0
void NuDeferredFilter::template_blurLuminanceMap() {
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  NuPostFilter::blur7x7(tex14, 0, tex18, 0, 1, levels, true, 1.0f,
                        g_unk029f3e48);
}

struct Blk28;
struct FilterParamsSrc;
struct Unk_006ff540Arg;
struct Unk6ff680Params;

// One queued screen of the frame.
struct Unk00737dc0Scene {
  i32 bucket;      // 0x00
  i32 clear_depth; // 0x04
  u32 clear_flags; // 0x08
  u8 colour[4];    // 0x0c
  f32 depth;       // 0x10
  u8 pad14[0x3c - 0x14];
  i32 filter3c[7];                    // 0x3c
  i32 filter58[(0xac - 0x58) / 4];    // 0x58
  i32 filterac[(0x178 - 0xac) / 4];   // 0xac
  i32 filter178;                      // 0x178
  i32 filter17c;                      // 0x17c
  f32 filter180;                      // 0x180
  f32 filter184;                      // 0x184
  i32 filter188;                      // 0x188
  i32 filter18c[(0x218 - 0x18c) / 4]; // 0x18c
  i32 filter218[8];                   // 0x218
  i32 filter238;                      // 0x238
  i32 filter23c[6];                   // 0x23c
  i32 filter254;                      // 0x254
  i32 texture;                        // 0x258
};

// GLOBAL: LEGOBATMAN 0x029de408
extern f32 g_unk029de408;
// GLOBAL: LEGOBATMAN 0x029dcc12
extern u8 g_unk029dcc12;
// GLOBAL: LEGOBATMAN 0x029dcd08
extern void (*g_unk029dcd08)(void);
// GLOBAL: LEGOBATMAN 0x029f3f80
extern i32 g_unk029f3f80;
// GLOBAL: LEGOBATMAN 0x029f3f84
extern i32 g_unk029f3f84;
void SetUnk029f3e1c_v(i32 v);
void Unk_006ede20(void);
void Unk_ResetRndrState(void);
void FUN_0052fef0();
void FUN_00530350();
extern "C" void PcInputEndFrame(void);
extern "C" void PCDeviceResetSamplerDefaults(void);
void FUN_00692d50(i32 a, i32 b, i32 c, i32 d);
void FUN_006ea9b0();
void FUN_006f5590(void);
void DrawBucketFlush_007330f0(i32 idx, u8 flag);

static __inline u32 Argb006fa950(u8 a, u8 r, u8 g, u8 b) {
  return (((((a << 8) + r) << 8) + g) << 8) + b;
}

// FUNCTION: LEGOBATMAN 0x006fa950
extern "C" i32 NuRndrSwapScreen(i32 mode) {
  i32 first = -1;
  i32 last = -1;
  i32 last3c = -1;
  bool capture = NuPostEffectIsInitialised(0x100) &&
                 g_PCSettings.edge_aa_enabled && g_PCSettings.edge_aa_supported;
  f32 time = nuapi.frametime;
  g_unk029de408 += time;
  g_dwa_limit = 0xef00;
  g_dwa_count = 0x800;
  Unk_006ede20();
  FUN_00733f50();
  NuRndrSwapStreamBuffers();
  Unk_ResetRndrState();
  NuTimeBarSlotEnd(-1, 0);
  Unk_007207b0();
  NuTimeBarSlotBegin(-1, 4, (i32) "CPU_QUEUE_DRAW");
  NuPostEffectReset();

  i32 i;
  for (i = 0; i < g_unk029df988; i++) {
    Unk00737dc0Scene *s = &((Unk00737dc0Scene *)g_unk029e3dc0)[i];
    if (!(NuPostEffectIsInitialised(4) && g_PCSettings.bloom_enabled &&
          g_PCSettings.bloom_supported))
      s->filter58[0] = 0;
    if (!(NuPostEffectIsInitialised(8) && g_PCSettings.dof_enabled &&
          g_PCSettings.dof_supported))
      s->filterac[0] = 0;
    if (!(NuPostEffectIsInitialised(0x20) &&
          (g_PCSettings.shadows_enabled ||
           g_PCSettings.desired_dynamic_light_quality == 2)))
      s->filter3c[0] = 0;
    if (!(NuPostEffectIsInitialised(0x80) && g_PCSettings.speed_blur_enabled &&
          g_PCSettings.speed_blur_supported))
      s->filter18c[0] = 0;
    if (!(NuPostEffectIsInitialised(0x200) &&
          g_PCSettings.process_colour_enabled &&
          g_PCSettings.process_colour_supported))
      s->filter238 = 0;
    if (!(NuPostEffectIsInitialised(0x400) && g_PCSettings.ssao_enabled &&
          g_PCSettings.ssao_supported))
      s->filter254 = 0;
    if (!(NuPostEffectIsInitialised(0x40) &&
          g_PCSettings.vendor_extensions_supported))
      s->filter178 = 0;
    if (s->filter58[0] || s->filterac[0] || s->filter3c[0] || s->filter18c[0] ||
        s->filter238 || s->filter254 || s->filter178) {
      if (first == -1)
        first = i;
      last = i;
    }
    if (s->filter3c[0])
      last3c = i;
  }
  if ((capture || g_unk029dcc12) && last == -1)
    last = 0;

  NudxFw_D3DBeginCriticalSection();
  FUN_0052fef0();
  PCDeviceSetTexture(0, 0);
  PCDeviceSetTexture(1, 0);
  PCDeviceSetTexture(2, 0);
  PCDeviceSetTexture(3, 0);
  PCDeviceSetStreamSource(0, 0, 0, 0);
  PCDeviceSetStreamSource(1, 0, 0, 0);
  PCDeviceSetStreamSource(2, 0, 0, 0);
  PCDeviceSetStreamSource(3, 0, 0, 0);
  PCDeviceSetTransform((_D3DTRANSFORMSTATETYPE)2,
                       (const _D3DMATRIX *)NuCameraGetViewportMtx());
  PCDeviceSetTransform((_D3DTRANSFORMSTATETYPE)3,
                       (const _D3DMATRIX *)NuCameraGetScissorMtx());
  NuShaderManagerBindShader(0);
  g_curShaders.vertex = 0;
  g_curShaders.pixel = 0;
  if (g_NuPrimVertexBufferPtr) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520((Unk_VtObj *)g_NuPrimVertexBuffer);
    NudxFw_D3DEndCriticalSection();
    g_NuPrimVertexBufferPtr = 0;
  }
  i32 n = nuspecial_vertex_noffsets;
  if (n > 0) {
    if (n >= 8)
      n = 8;
    FUN_00692d50(0x4d, 0, n, nuspecial_vertex_offsets);
  }
  FUN_00692d10(0x3e, &g_unk029de408);
  PCDeviceResetSamplerDefaults();

  for (i = 0; i < g_unk029df988; i++) {
    Unk00737dc0Scene *s = &((Unk00737dc0Scene *)g_unk029e3dc0)[i];
    i32 done = 0;
    if (s->filter3c[0]) {
      FUN_006ff1a0(0x20);
      Unk_006ff500((Blk28 *)s->filter3c);
      done = 1;
    }
    if (s->filterac[0]) {
      FUN_006ff1a0(8);
      FilterParamsSet((FilterParamsSrc *)s->filterac);
      done = 1;
    }
    if (s->filter58[0]) {
      FUN_006ff1a0(4);
      Unk_006ff540((Unk_006ff540Arg *)s->filter58);
      done = 1;
    }
    if (s->filter178) {
      FUN_006ff1a0(0x40);
      FUN_006ff600(s->filter17c, s->filter184, s->filter180, s->filter188);
      done = 1;
    }
    if (s->filter18c[0]) {
      FUN_006ff1a0(0x80);
      Unk_006ff660((i32)s->filter18c);
      done = 1;
    }
    if (s->filter238) {
      FUN_006ff1a0(0x200);
      FUN_006ff680((Unk6ff680Params *)s->filter218);
      done = 1;
    }
    if (s->filter254) {
      FUN_006ff1a0(0x400);
      SetUnk029f3e1c_v((i32)s->filter23c);
      done = 1;
    }
    if (capture && i == last) {
      FUN_006ff1a0(0x100);
      done = 1;
    }
    u32 vw, vh;
    if (last != -1 && i == 0) {
      d3dCore.FUN_0052ddc0(0);
      g_unk029dcc24 = 1;
      vw = d3dCore.pp.BackBufferWidth;
      vh = d3dCore.pp.BackBufferHeight;
    } else if (last != -1 && i <= last) {
      d3dCore.FUN_0052ddc0(1);
      g_unk029dcc24 = 2;
      vw = d3dCore.pp.BackBufferWidth;
      vh = d3dCore.pp.BackBufferHeight;
    } else {
      d3dCore.FUN_0052d040();
      g_unk029dcc24 = 3;
      vw = d3dCore.pp.BackBufferWidth;
      vh = d3dCore.pp.BackBufferHeight;
    }

    g_nutex_viewport.MinZ = 0.0f;
    g_nutex_viewport.MaxZ = 1.0f;
    g_nutex_viewport.X = 0;
    g_nutex_viewport.Y = 0;
    g_nutex_viewport.Width = vw;
    g_nutex_viewport.Height = vh;
    NuVpSubmit(&g_nutex_viewport);

    u32 height, width;
    switch (g_unk029dcc24) {
    case 4:
      width = g_unk029dcc28->width;
      height = g_unk029dcc28->height;
      break;
    case 1:
    case 2:
    case 3:
      width = d3dCore.pp.BackBufferWidth;
      height = d3dCore.pp.BackBufferHeight;
      break;
    default:
      NuErrorUnk006e40d0("");
      width = height = 0;
      break;
    }
    f32 v[4];
    f32 w = (f32)width;
    v[0] = w;
    f32 h = (f32)height;
    v[1] = h;
    v[2] = 1.0f / w;
    v[3] = 1.0f / h;
    FUN_00692d10(0x3d, v);

    u32 clear = s->clear_flags;
    if (clear) {
      u32 flags = 0;
      if (clear & 0x100)
        flags = 1;
      if (clear & 0x200)
        flags |= 6;

      if (g_unk029dcc24 == 1) {
        u32 colour = Argb006fa950(s->colour[3], s->colour[0], s->colour[1],
                                  s->colour[2]);
        if (!g_PCSettings.use_hires)
          colour = (colour & 0xffffff) | 0x7f000000;
        d3dCore.FUN_0052df40(colour);
      } else {
        PCDeviceClear(0, 0, flags,
                      Argb006fa950(s->colour[3], s->colour[0], s->colour[1],
                                   s->colour[2]),
                      s->depth, 0x60);
      }
    }
    if (s->bucket != -1) {
      DrawBucketFlush_007330f0(s->bucket, 0);
      if (g_unk029dcc24 == 1 && g_PCSettings.use_hires &&
          (last3c != -1 ||
           (g_PCSettings.bloom_enabled && g_PCSettings.bloom_supported)))
        FUN_006f5590();
    }
    if (g_PCSettings.dynamic_light_quality < 2 && i == 0)
      FUN_006f9820((Unk6f9820Obj *)s, last == 0 && done == 0);
    if (s->clear_depth) {
      u32 flags = 0;
      if (g_unk029dcc24 != 4 || g_unk029dcc2c != 0)
        flags = 4;
      PCDeviceClear(0, 0, flags, 0, 0.0f, 0);
      switch (g_unk029dcc24) {
      case 4:
        if (g_unk029dcc28)
          g_unk029dcc28->f34 = (*(u32 *)&nuapi.frame_count);
        break;
      case 1:
      case 2:
        d3dCore.FUN_0052b0e0(g_unk029dcc24 == 2);
        break;
      }
      FUN_006ea9b0();
      s->clear_depth = 0;
    }
    if (done) {
      NuShaderManagerBindShader(0);
      FUN_006ff7c0(i == last);
      NuShaderManagerBindShader(0);
      PCDeviceResetSamplerDefaults();
    }
    if (s->bucket != -1 && IsUnk720790Positive(s->bucket))
      DrawBucketFlush_007330f0(s->bucket, 1);
    if (s->texture) {
      Unk006f6a30Item *tex =
          (Unk006f6a30Item *)NuTextureGetDimensions(s->texture);
      i32 index = tex - g_Unk029dd080.items;
      if (index >= 0 && index < 16) {
        nueffecttex_s *target = tex->target;
        if (target) {
          switch (g_unk029dcc24) {
          case 1:
          case 2:
            target->f30 = (*(u32 *)&nuapi.frame_count);
            d3dCore.FUN_0052d240(target);
            break;
          case 3:
            target->f30 = (*(u32 *)&nuapi.frame_count);
            d3dCore.FUN_0052d320(target);
            break;
          case 4:
            NuErrorUnk006e40d0("");
            break;
          default:
            NuErrorUnk006e40d0("");
            break;
          }
        }
      }
    }
  }

  if (g_unk029dcd08)
    g_unk029dcd08();
  FUN_00530350();
  PcInputEndFrame();
  d3dCore.FUN_0052e170(0, 0, 0, 0);
  NudxFw_D3DEndCriticalSection();
  NudxInput_Clearflags();
  NuTimeBarSlotEnd(-1, 4);
  g_unk029df988 = 0;
  NuPostFiltersResetAll();
  Unk_007207c0();
  FUN_007216d0();
  NuDisplayListStreamCursor = (VARIPTR *)g_unk00b05ffc;
  g_unk029ee87c = g_unk029dcac4;
  if (!g_unk029f3f84)
    g_unk029f3f80++;
  NuTimeBarSlotReset(-1, 0);
  NuTimeBarSlotBegin(-1, 0, (i32) "CPU");
  return 1;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006fb1c0
extern "C" i32 NuRndrSwapScreenEx(i32 mode, void (*callback)(void)) {
  if (callback != NULL) {
    callback();
  }
  return NuRndrSwapScreen(mode);
}

void Unk_InlineUser_006f9820(Unk6f9820Obj *obj, char skip_post) {
  FUN_006f9820(obj, skip_post);
}

// GLOBAL: LEGOBATMAN 0x009a1e74
void (**CurrentItemTable)(void *) =
    (void (**)(void *)) & PCDisplayItemHandlerPrefix;

struct DdMaterial {
  u8 pad0[0x40];
  u32 attribs_low : 16;
  u32 lighting : 2;
  u32 vertex_colour : 1;
  u32 attribs_high : 13;
  u8 pad44[0x99 - 0x44];
  u8 kind;
};

void NuMtxCalcDebrisFaceOn(NUMTX *m);
void GetUnk7162f0(NUCAMERA *out);
struct DebrisChunk;
struct DebrisMaterial;


struct PartPacket_s;
// GLOBAL: LEGOBATMAN 0x029dcd0c
extern NUMTX *g_unk_029dcd0c; // NuRndr_DebrisRotMtxPtr

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuRndrParticleGroup)
// STUB: LEGOBATMAN 0x006fb1e0
void FUN_006fb1e0(void *chunks, void *header_p, DdMaterial *material, f32 time,
                  NUMTX *matrix, i32 particle_type, f32 a, f32 b, f32 c,
                  f32 near_clip) {
  DebrisPartHeader *header = (DebrisPartHeader *)header_p;
  DebrisChunk *chunk;
  DebrisChunk *data;
  i32 count;
  i32 done;
  i32 command;
  DebrisChunk *next;
  if (header == NULL) {
    NuDebrisLastHeader = NULL;
    return;
  }
  if (material == NULL ||
      (material->kind == 0x97 && PCDeviceHardwareVertexProcessingPC < 2)) {
    return;
  }
  if (header != NuDebrisLastHeader) {
    NUCAMERA camera;
    VARIPTR *buffer;
    if (material->lighting != 2 || material->vertex_colour == 0) {
      material->lighting = 2;
      material->vertex_colour = 1;
      NuMtlUpdate((NUMTL *)material);
    }
    if (g_unk_029dcd0c == NULL) {
      NuMtxCalcDebrisFaceOn(&NuRndr_DebrisMtx);
    } else {
      NuRndr_DebrisMtx = *g_unk_029dcd0c;
    }
    GetUnk7162f0(&camera);
    (*(DebrisPlane *)&g_unk00b111d8).x = camera.mtx.m20;
    (*(DebrisPlane *)&g_unk00b111d8).y = camera.mtx.m21;
    (*(DebrisPlane *)&g_unk00b111d8).z = camera.mtx.m22;
    (*(DebrisPlane *)&g_unk00b111d8).w =
        -(camera.mtx.m30 * camera.mtx.m20 + camera.mtx.m31 * camera.mtx.m21 +
          camera.mtx.m32 * camera.mtx.m22);
    header->last_render_time = time;
    NuDisplayListStreamCursor->addr =
        (NuDisplayListStreamCursor->addr + 15) & ~15;
    buffer = NuDisplayListStreamCursor;
    NuDebrisCurrentPacket = (DebrisPacket *)buffer->void_ptr;
    buffer->addr += sizeof(DebrisPacket);
    NuDebrisCurrentPacket->use_system_memory = NuDebrisUseSystemMemory;
    NuDebrisCurrentPacket->buffer_index = NuDebrisCurrentBufferIndex;
    NuDebrisCurrentPacket->first_vertex = (i32)NuDebrisCurrentVertexCount;
    NuDebrisCurrentPacket->material = material;
    NuDebrisCurrentPacket->vertex_count = 0;
    if (NuDebrisVertexData == NULL) {
      NudxFw_D3DBeginCriticalSection();
      FUN_005314f0(0, NuDebrisVertexBufferSize, (i32)&NuDebrisVertexData,
                   0x2000, NuDebrisVertexBuffers[NuDebrisUseSystemMemory]);
      NudxFw_D3DEndCriticalSection();
    }
    AddParticleGroupToDisplayList((PartPacket_s *)NuDebrisCurrentPacket);
    NuDebrisLastHeader = header;
  }
  done = 0;
  count = 0;
  chunk = (DebrisChunk *)chunks;
  data = (DebrisChunk *)chunks;
  while (done == 0) {
    command = (i8)chunk->command;
    next = chunk->next;
    switch (command) {
    case 0x4e:
      if (next != NULL) {
        BuildDebrisVerts(header, (DebrisChunk *)data,
                         (DebrisMaterial *)material, time, matrix,
                         particle_type, a, b, c, near_clip);
        data = next;
        chunk = next;
      }
      break;
    case 0x52:
      BuildDebrisVerts(header, (DebrisChunk *)data, (DebrisMaterial *)material,
                       time, matrix, particle_type, a, b, c, near_clip);
      done = 1;
      break;
    }
    count++;
    if (count > 0x100) {
      break;
    }
  }
}

// SYNTHETIC: LEGOBATMAN 0x006fb4a0 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::begin

// SYNTHETIC: LEGOBATMAN 0x006fb4d0 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::end

// SYNTHETIC: LEGOBATMAN 0x006fb500 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::begin

// SYNTHETIC: LEGOBATMAN 0x006fb530 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::end

// SYNTHETIC: LEGOBATMAN 0x006fb560 stdext::unchecked_uninitialized_fill_n<POST_VERTEX_SHADER_CACHE_ENTRY *, unsigned int, POST_VERTEX_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006fb590 stdext::unchecked_uninitialized_fill_n<POST_PIXEL_SHADER_CACHE_ENTRY *, unsigned int, POST_PIXEL_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006fb5c0 std::_Destroy_range<POST_VERTEX_SHADER_CACHE_ENTRY>(POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY * &)

// SYNTHETIC: LEGOBATMAN 0x006fb5d0 stdext::_Unchecked_move_backward<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006fb610 std::_Destroy_range<POST_PIXEL_SHADER_CACHE_ENTRY>(POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY * &)

// SYNTHETIC: LEGOBATMAN 0x006fb620 stdext::_Unchecked_move_backward<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006fb660 std::_Uninit_move<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *, std::_Undefined_move_tag>

// SYNTHETIC: LEGOBATMAN 0x006fb680 std::_Uninit_move<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *, std::_Undefined_move_tag>

// SYNTHETIC: LEGOBATMAN 0x006fb6a0 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::_Ufill

// SYNTHETIC: LEGOBATMAN 0x006fb6e0 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::_Ufill

// SYNTHETIC: LEGOBATMAN 0x006fb720 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::_Destroy

// SYNTHETIC: LEGOBATMAN 0x006fb730 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::_Destroy

// SYNTHETIC: LEGOBATMAN 0x006fb740 stdext::_Unchecked_uninitialized_move<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006fb770 stdext::_Unchecked_uninitialized_move<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006fb7a0 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::_Tidy

// SYNTHETIC: LEGOBATMAN 0x006fb7d0 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::_Tidy

// SYNTHETIC: LEGOBATMAN 0x006fb800 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::_Umove<POST_VERTEX_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006fb830 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::_Umove<POST_PIXEL_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006fb860 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::~vector

// SYNTHETIC: LEGOBATMAN 0x006fb890 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::~vector

// SYNTHETIC: LEGOBATMAN 0x006fb8c0 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::_Xlen

// SYNTHETIC: LEGOBATMAN 0x006fb940 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::_Xlen

// SYNTHETIC: LEGOBATMAN 0x006fb9c0 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::_Buy

// SYNTHETIC: LEGOBATMAN 0x006fba10 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::_Buy

// SYNTHETIC: LEGOBATMAN 0x006fba60 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::_Insert_n

// SYNTHETIC: LEGOBATMAN 0x006fbcc0 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::_Insert_n

// SYNTHETIC: LEGOBATMAN 0x006fbf20 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::vector

// SYNTHETIC: LEGOBATMAN 0x006fbf30 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::vector

// SYNTHETIC: LEGOBATMAN 0x006fbf40 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::insert

// SYNTHETIC: LEGOBATMAN 0x006fbfd0 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::insert

// SYNTHETIC: LEGOBATMAN 0x006fc060 std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::push_back

// SYNTHETIC: LEGOBATMAN 0x006fc0f0 std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::push_back

// FUNCTION: LEGOBATMAN 0x006fc180
nushaderprogram_s *Unk006fc180(i32 count, va_list shaders) {
  POST_VERTEX_SHADER_CACHE_ENTRY vertex = {0, va_arg(shaders, const u32 *)};
  POST_PIXEL_SHADER_CACHE_ENTRY pixel = {0, va_arg(shaders, const u32 *)};
  for (std::vector<POST_VERTEX_SHADER_CACHE_ENTRY>::iterator i =
           PostVertexShaderCache.begin();
       i != PostVertexShaderCache.end(); ++i) {
    if ((*i).tokens == vertex.tokens) {
      vertex = *i;
      break;
    }
  }
  if (vertex.shader == 0) {
    PCDeviceCreateVertexShader((const unsigned long *)vertex.tokens,
                               (IDirect3DVertexShader9 **)&vertex.shader);
    PostVertexShaderCache.push_back(vertex);
  }
  for (std::vector<POST_PIXEL_SHADER_CACHE_ENTRY>::iterator j =
           PostPixelShaderCache.begin();
       j != PostPixelShaderCache.end(); ++j) {
    if ((*j).tokens == pixel.tokens) {
      pixel = *j;
      break;
    }
  }
  if (pixel.shader == 0) {
    PCDeviceCreatePixelShader((const unsigned long *)pixel.tokens,
                              (IDirect3DPixelShader9 **)&pixel.shader);
    PostPixelShaderCache.push_back(pixel);
  }
  void *vertex_shader = vertex.Get();
  if (vertex_shader == 0 || pixel.Get() == 0) {
    return 0;
  }
  POST_SHADER_PROGRAM *program = PostShaderProgramPool.Allocate();
  program->vertex_shader = (u32)vertex_shader;
  program->pixel_shader = (u32)pixel.shader;
  return (nushaderprogram_s *)program;
}

nushaderprogram_s *Unk006fc180(i32 count, va_list shaders); // creates a program
// Shader bytecode blobs.
// GLOBAL: LEGOBATMAN 0x008731b8
u8 g_unk008731b8[] = {
#include "shaders/008731b8.h"
}; // shared fullscreen vertex shader
// GLOBAL: LEGOBATMAN 0x0088eee0
static u8 g_unk0088eee0[] = {
#include "shaders/0088eee0.h"
};
// GLOBAL: LEGOBATMAN 0x0088f030
static u8 g_unk0088f030[] = {
#include "shaders/0088f030.h"
};
// GLOBAL: LEGOBATMAN 0x0088f2f0
static u8 g_unk0088f2f0[] = {
#include "shaders/0088f2f0.h"
};
// GLOBAL: LEGOBATMAN 0x0088f500
static u8 g_unk0088f500[] = {
#include "shaders/0088f500.h"
};
// GLOBAL: LEGOBATMAN 0x0088f7b8
static u8 g_unk0088f7b8[] = {
#include "shaders/0088f7b8.h"
};
// GLOBAL: LEGOBATMAN 0x0088f948
static u8 g_unk0088f948[] = {
#include "shaders/0088f948.h"
};
// GLOBAL: LEGOBATMAN 0x0088f9e0
static u8 g_unk0088f9e0[] = {
#include "shaders/0088f9e0.h"
};
// GLOBAL: LEGOBATMAN 0x0088fc60
static u8 g_unk0088fc60[] = {
    1,   1,   254, 255, 254, 255, 22,  0,   67,  84,  65,  66,  28,  0,
    0,   0,   35,  0,   0,   0,   1,   1,   254, 255, 0,   0,   0,   0,
    0,   0,   0,   0,   32,  1,   0,   32,  28,  0,   0,   0,   118, 115,
    95,  49,  95,  49,  0,   77,  105, 99,  114, 111, 115, 111, 102, 116,
    32,  40,  82,  41,  32,  72,  76,  83,  76,  32,  83,  104, 97,  100,
    101, 114, 32,  67,  111, 109, 112, 105, 108, 101, 114, 32,  57,  46,
    49,  57,  46,  57,  52,  57,  46,  49,  49,  48,  52,  0,   81,  0,
    0,   0,   0,   0,   15,  160, 0,   0,   0,   63,  0,   0,   0,   191,
    0,   0,   0,   0,   0,   0,   0,   0,   31,  0,   0,   0,   0,   0,
    0,   128, 0,   0,   15,  144, 1,   0,   0,   0,   0,   0,   15,  192,
    0,   0,   228, 144, 4,   0,   0,   0,   0,   0,   3,   224, 0,   0,
    228, 144, 0,   0,   228, 160, 0,   0,   0,   160, 255, 255, 0,   0};
// GLOBAL: LEGOBATMAN 0x0088fd08
static u8 g_unk0088fd08[] = {
#include "shaders/0088fd08.h"
};
// GLOBAL: LEGOBATMAN 0x008930b0
static u8 g_unk008930b0[] = {
#include "shaders/008930b0.h"
};
// GLOBAL: LEGOBATMAN 0x0088fe58
static u8 g_unk0088fe58[] = {
#include "shaders/0088fe58.h"
};
// GLOBAL: LEGOBATMAN 0x0088ff68
static u8 g_unk0088ff68[] = {
#include "shaders/0088ff68.h"
};
// GLOBAL: LEGOBATMAN 0x00891028
static u8 g_unk00891028[] = {
#include "shaders/00891028.h"
};
// GLOBAL: LEGOBATMAN 0x00891f08
static u8 g_unk00891f08[] = {
#include "shaders/00891f08.h"
};
// GLOBAL: LEGOBATMAN 0x00892fc8
static u8 g_unk00892fc8[] = {
#include "shaders/00892fc8.h"
};

// Both take a shader count and that many shader bytecode pointers.
// FUNCTION: LEGOBATMAN 0x006fc310
nushaderprogram_s *Unk006fc310(i32 count, ...) {
  va_list args;
  va_start(args, count);
  return Unk006fc180(count, args);
}

// FUNCTION: LEGOBATMAN 0x006fc330
nushaderprogram_s *Unk006fc330(i32 count, ...) {
  va_list args;
  va_start(args, count);
  return Unk006fc180(count, args);
}

u8 g_unk00873120[] = {
#include "shaders/00873120.h"
};
u8 g_unk00873268[] = {
#include "shaders/00873268.h"
};
u8 g_unk008733b0[] = {
#include "shaders/008733b0.h"
};
u8 g_unk00873458[] = {
#include "shaders/00873458.h"
};
u8 g_unk00873598[] = {
#include "shaders/00873598.h"
};
u8 g_unk00873640[] = {
#include "shaders/00873640.h"
};
u8 g_unk008736f0[] = {
#include "shaders/008736f0.h"
};
u8 g_unk00873930[] = {
#include "shaders/00873930.h"
};
u8 g_unk00873b28[] = {
#include "shaders/00873b28.h"
};
u8 g_unk00873bf8[] = {
#include "shaders/00873bf8.h"
};
u8 g_unk00873ca8[] = {
#include "shaders/00873ca8.h"
};
u8 g_unk00873d78[] = {
#include "shaders/00873d78.h"
};
u8 g_unk00873ef8[] = {
#include "shaders/00873ef8.h"
};
u8 g_unk00874100[] = {
#include "shaders/00874100.h"
};
u8 g_unk00874260[] = {
#include "shaders/00874260.h"
};
extern nushaderprogram_s *g_unk029f3e38;
extern i32 g_unk029f3e3c;
extern nushaderprogram_s *g_unk029f3e44;
extern nushaderprogram_s *g_unk029f3e4c;
extern nushaderprogram_s *g_unk029f3e50;
extern nushaderprogram_s *g_unk029dcc00;
extern nushaderprogram_s *g_unk029dcc04;

// FUNCTION: LEGOBATMAN 0x006fc350
void InitPostFilterPrograms(u32 *, i32, u32, u32) {
  Unk_006ffb40();
  g_unk029f3e2c = Unk006fc310(2, g_unk00873120, g_unk00873640);
  g_unk029f3e3c = 0;
  (*(i32 *)&g_unk029f3e44) = 0;
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    g_unk029f3e48 = Unk006fc310(2, g_unk008736f0, g_unk00873930);
    g_unk029f3e4c = Unk006fc310(2, g_unk00873b28, g_unk00873bf8);
  }
  (*(i32 *)&g_unk029f3e38) = 0;
  g_unk029f3e54 = Unk006fc310(2, g_unk00873120, g_unk00873598);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    g_unk029f3e50 = Unk006fc310(2, g_unk00873268, g_unk008733b0);
  } else {
    g_unk029f3e50 = Unk006fc310(2, g_unk00873458, g_unk00873598);
  }
  NuPostFilter::blurSM1Program = Unk006fc310(2, g_unk00873d78, g_unk00873ef8);
  g_unk029dcbfc = Unk006fc310(2, g_unk00873ca8, g_unk00873bf8);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    g_unk029dcc00 = Unk006fc310(2, g_unk008731b8, g_unk00874100);
    g_unk029dcc04 = Unk006fc310(2, g_unk008731b8, g_unk00874260);
  }
}

u8 g_unk00874418[] = {
#include "shaders/00874418.h"
};
u8 g_unk008746b8[] = {
#include "shaders/008746b8.h"
};
u8 g_unk00874890[] = {
#include "shaders/00874890.h"
};
u8 g_unk008749b0[] = {
#include "shaders/008749b0.h"
};
u8 g_unk00874dc8[] = {
#include "shaders/00874dc8.h"
};
u8 g_unk00874ea8[] = {
#include "shaders/00874ea8.h"
};
u8 g_unk00875000[] = {
#include "shaders/00875000.h"
};
u8 g_unk00875118[] = {
#include "shaders/00875118.h"
};
u8 g_unk008753c8[] = {
#include "shaders/008753c8.h"
};
u8 g_unk008754f0[] = {
#include "shaders/008754f0.h"
};
u8 g_unk008755e0[] = {
#include "shaders/008755e0.h"
};
u8 g_unk00875a00[] = {
#include "shaders/00875a00.h"
};
u8 g_unk00875af8[] = {
#include "shaders/00875af8.h"
};
u8 g_unk00875cb8[] = {
#include "shaders/00875cb8.h"
};
u8 g_unk00875f60[] = {
#include "shaders/00875f60.h"
};
u8 g_unk00876120[] = {
#include "shaders/00876120.h"
};
u8 g_unk008763c8[] = {
#include "shaders/008763c8.h"
};
u8 g_unk00876548[] = {
#include "shaders/00876548.h"
};
u8 g_unk008767a0[] = {
#include "shaders/008767a0.h"
};
u8 g_unk00876920[] = {
#include "shaders/00876920.h"
};
u8 g_unk00876b78[] = {
#include "shaders/00876b78.h"
};
u8 g_unk00876d38[] = {
#include "shaders/00876d38.h"
};
u8 g_unk00876fe0[] = {
#include "shaders/00876fe0.h"
};
u8 g_unk008771a0[] = {
#include "shaders/008771a0.h"
};
u8 g_unk00877448[] = {
#include "shaders/00877448.h"
};
u8 g_unk00877540[] = {
#include "shaders/00877540.h"
};
u8 g_unk00877810[] = {
#include "shaders/00877810.h"
};
u8 g_unk00877c08[] = {
#include "shaders/00877c08.h"
};
u8 g_unk00877e30[] = {
#include "shaders/00877e30.h"
};
u8 g_unk00878138[] = {
#include "shaders/00878138.h"
};
u8 g_unk00878360[] = {
#include "shaders/00878360.h"
};
u8 g_unk00878668[] = {
#include "shaders/00878668.h"
};
u8 g_unk00878890[] = {
#include "shaders/00878890.h"
};
u8 g_unk00878b98[] = {
#include "shaders/00878b98.h"
};
u8 g_unk00878e58[] = {
#include "shaders/00878e58.h"
};
u8 g_unk00878fc0[] = {
#include "shaders/00878fc0.h"
};
u8 g_unk00879248[] = {
#include "shaders/00879248.h"
};
u8 g_unk008794d8[] = {
#include "shaders/008794d8.h"
};
u8 g_unk00879d60[] = {
#include "shaders/00879d60.h"
};
u8 g_unk0087a738[] = {
#include "shaders/0087a738.h"
};
u8 g_unk0087b2b8[] = {
#include "shaders/0087b2b8.h"
};
u8 g_unk0087bf80[] = {
#include "shaders/0087bf80.h"
};
u8 g_unk0087c6c0[] = {
#include "shaders/0087c6c0.h"
};
u8 g_unk0087cf50[] = {
#include "shaders/0087cf50.h"
};
u8 g_unk0087da20[] = {
#include "shaders/0087da20.h"
};
u8 g_unk0087e640[] = {
#include "shaders/0087e640.h"
};
u8 g_unk0087eeb8[] = {
#include "shaders/0087eeb8.h"
};
u8 g_unk0087f880[] = {
#include "shaders/0087f880.h"
};
u8 g_unk00880400[] = {
#include "shaders/00880400.h"
};
u8 g_unk008810c8[] = {
#include "shaders/008810c8.h"
};
u8 g_unk00881908[] = {
#include "shaders/00881908.h"
};
u8 g_unk00882298[] = {
#include "shaders/00882298.h"
};
u8 g_unk00882e18[] = {
#include "shaders/00882e18.h"
};
u8 g_unk00883ae0[] = {
#include "shaders/00883ae0.h"
};
u8 g_unk00884538[] = {
#include "shaders/00884538.h"
};
u8 g_unk00884e48[] = {
#include "shaders/00884e48.h"
};
u8 g_unk00885890[] = {
#include "shaders/00885890.h"
};
u8 g_unk008862a0[] = {
#include "shaders/008862a0.h"
};
u8 g_unk00886e20[] = {
#include "shaders/00886e20.h"
};
u8 g_unk00887858[] = {
#include "shaders/00887858.h"
};
u8 g_unk008883c8[] = {
#include "shaders/008883c8.h"
};
u8 g_unk00888f00[] = {
#include "shaders/00888f00.h"
};
u8 g_unk00889ac8[] = {
#include "shaders/00889ac8.h"
};
u8 g_unk0088a558[] = {
#include "shaders/0088a558.h"
};
u8 g_unk0088b120[] = {
#include "shaders/0088b120.h"
};
u8 g_unk0088bca0[] = {
#include "shaders/0088bca0.h"
};
u8 g_unk0088c990[] = {
#include "shaders/0088c990.h"
};
u8 g_unk0088d548[] = {
#include "shaders/0088d548.h"
};
u8 g_unk0088e238[] = {
#include "shaders/0088e238.h"
};
extern nushaderprogram_s *g_unk029f3e70;
extern nushaderprogram_s *g_unk029f3e74;
extern nushaderprogram_s *g_unk029f3e78;
extern nushaderprogram_s *g_unk029f3e7c;
extern nushaderprogram_s *g_unk029f3e80;
extern nushaderprogram_s *g_unk029f3e84;
extern nushaderprogram_s *g_unk029f3e90;
extern nushaderprogram_s *g_unk029f3e94;

// FUNCTION: LEGOBATMAN 0x006fc470
void NuMainFilter::initResources() {
  NuMainFilterGen::initResources();
  if (g_PCSettings.use_hires) {
    if (d3dCore.depth_texture != 0) {
      if (!d3dCore.f751) {
        programs[5] = Unk006fc310(2, g_unk00877448, g_unk00878668);
        programs[7] = Unk006fc310(2, g_unk00877540, g_unk00878890);
        programs[9] = Unk006fc310(2, g_unk00877810, g_unk00878890);
        programs[0] = Unk006fc310(2, g_unk00875a00, g_unk00876b78);
        programs[2] = Unk006fc310(2, g_unk00875a00, g_unk00876d38);
        programs[3] = Unk006fc310(2, g_unk00875a00, g_unk00876fe0);
        programs[4] = Unk006fc310(2, g_unk00875a00, g_unk008771a0);
      } else {
        programs[5] = Unk006fc310(2, g_unk00877448, g_unk00878138);
        programs[7] = Unk006fc310(2, g_unk00877540, g_unk00878360);
        programs[9] = Unk006fc310(2, g_unk00877810, g_unk00878360);
        programs[0] = Unk006fc310(2, g_unk00875a00, g_unk008763c8);
        programs[2] = Unk006fc310(2, g_unk00875a00, g_unk00876548);
        programs[3] = Unk006fc310(2, g_unk00875a00, g_unk008767a0);
        programs[4] = Unk006fc310(2, g_unk00875a00, g_unk00876920);
      }
    } else if (!g_PCSettings.allow_vendor_extensions || !d3dCore.f751) {
      programs[5] = Unk006fc310(2, g_unk00877448, g_unk00877c08);
      programs[7] = Unk006fc310(2, g_unk00877540, g_unk00877e30);
      programs[9] = Unk006fc310(2, g_unk00877810, g_unk00877e30);
      programs[0] = Unk006fc310(2, g_unk00875a00, g_unk00875af8);
      programs[2] = Unk006fc310(2, g_unk00875a00, g_unk00875cb8);
      programs[3] = Unk006fc310(2, g_unk00875a00, g_unk00875f60);
      programs[4] = Unk006fc310(2, g_unk00875a00, g_unk00876120);
    } else {
      NuErrorUnk006e40d0("");
    }
    programs[15] = Unk006fc310(2, g_unk008736f0, g_unk00878b98);
    if (g_PCSettings.use_hires) {
      programs[6] = Unk006fc310(2, g_unk00874418, g_unk008746b8);
      programs[8] = Unk006fc310(2, g_unk008749b0, g_unk008746b8);
      pc_programs[0] = Unk006fc310(2, g_unk00874418, g_unk00874890);
      pc_programs[1] = Unk006fc310(2, g_unk008749b0, g_unk00874890);
      programs[18] = Unk006fc310(2, g_unk00874dc8, g_unk00874ea8);
      programs[16] = Unk006fc310(2, g_unk00873120, g_unk00875000);
      constants[0] = 0x82;
      constants[1] = 0x88;
      constants[2] = 0x89;
      constants[3] = 0x8a;
      return;
    }
  }
  programs[6] = Unk006fc310(2, g_unk00875118, g_unk008753c8);
  programs[8] = Unk006fc310(2, g_unk008755e0, g_unk008753c8);
  pc_programs[0] = Unk006fc310(2, g_unk00875118, g_unk008754f0);
  pc_programs[1] = Unk006fc310(2, g_unk008755e0, g_unk008754f0);
  constants[0] = 0;
  constants[1] = 1;
  constants[2] = 2;
  constants[3] = 3;
}

// FUNCTION: LEGOBATMAN 0x006fc7b0
void NuDeferredFilter::initResources() {
  NuDeferredFilterGen::initResources();
  g_unk029f3e88 = g_unk029dcc14 = Unk006fc310(2, g_unk008731b8, g_unk00878fc0);
  if (d3dCore.depth_texture != 0) {
    if (!d3dCore.f750) {
      if (!d3dCore.f751) {
        g_unk029f3e70 = Unk006fc310(2, g_unk00878e58, g_unk0087e640);
        g_unk029f3e74 = Unk006fc310(2, g_unk00879248, g_unk00884e48);
        g_unk029f3e78 = Unk006fc310(2, g_unk00879248, g_unk0088a558);
        g_unk029f3e7c = Unk006fc310(2, g_unk00878e58, g_unk0087eeb8);
        g_unk029f3e80 = Unk006fc310(2, g_unk00879248, g_unk00887858);
        g_unk029f3e84 = Unk006fc310(2, g_unk00879248, g_unk0088d548);
        g_unk029f3e90 = Unk006fc310(2, g_unk00879248, g_unk0087f880);
        g_unk029f3e94 = Unk006fc310(2, g_unk00879248, g_unk00880400);
      } else {
        g_unk029f3e70 = Unk006fc310(2, g_unk00878e58, g_unk0087bf80);
        g_unk029f3e74 = Unk006fc310(2, g_unk00879248, g_unk00884538);
        g_unk029f3e78 = Unk006fc310(2, g_unk00879248, g_unk00889ac8);
        g_unk029f3e7c = Unk006fc310(2, g_unk00878e58, g_unk0087c6c0);
        g_unk029f3e80 = Unk006fc310(2, g_unk00879248, g_unk00886e20);
        g_unk029f3e84 = Unk006fc310(2, g_unk00879248, g_unk0088c990);
        g_unk029f3e90 = Unk006fc310(2, g_unk00879248, g_unk0087cf50);
        g_unk029f3e94 = Unk006fc310(2, g_unk00879248, g_unk0087da20);
      }
      return;
    }
  } else if (!d3dCore.f750 && !d3dCore.f751) {
    g_unk029f3e70 = Unk006fc310(2, g_unk00878e58, g_unk008810c8);
    g_unk029f3e74 = Unk006fc310(2, g_unk00879248, g_unk00885890);
    g_unk029f3e78 = Unk006fc310(2, g_unk00879248, g_unk0088b120);
    g_unk029f3e7c = Unk006fc310(2, g_unk00878e58, g_unk00881908);
    g_unk029f3e80 = Unk006fc310(2, g_unk00879248, g_unk008883c8);
    g_unk029f3e84 = Unk006fc310(2, g_unk00879248, g_unk0088e238);
    g_unk029f3e90 = Unk006fc310(2, g_unk00879248, g_unk00882298);
    g_unk029f3e94 = Unk006fc310(2, g_unk00879248, g_unk00882e18);
    return;
  }
  if (g_PCSettings.allow_vendor_extensions &&
      (d3dCore.depth_texture != 0 || !d3dCore.f750 || d3dCore.f751)) {
    NuErrorUnk006e40d0("");
    return;
  }
  g_unk029f3e70 = Unk006fc310(2, g_unk00878e58, g_unk008794d8);
  g_unk029f3e74 = Unk006fc310(2, g_unk00879248, g_unk00883ae0);
  g_unk029f3e78 = Unk006fc310(2, g_unk00879248, g_unk00888f00);
  g_unk029f3e7c = Unk006fc310(2, g_unk00878e58, g_unk00879d60);
  g_unk029f3e80 = Unk006fc310(2, g_unk00879248, g_unk008862a0);
  g_unk029f3e84 = Unk006fc310(2, g_unk00879248, g_unk0088bca0);
  g_unk029f3e90 = Unk006fc310(2, g_unk00879248, g_unk0087a738);
  g_unk029f3e94 = Unk006fc310(2, g_unk00879248, g_unk0087b2b8);
}

// FUNCTION: LEGOBATMAN 0x006fcad0
void NuMotionAccumFilter::initResources() {
  NuMotionAccumFilterGen::initResources();
  program = Unk006fc310(2, g_unk008731b8, g_unk0088eee0);
}

// FUNCTION: LEGOBATMAN 0x006fcb00
void NuSpeedBlurFilter::initResources() {
  NuSpeedBlurFilterGen::initResources();
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    program = Unk006fc310(2, g_unk0088f030, g_unk0088f2f0);
    constant = 0x80;
  } else {
    program = Unk006fc310(2, g_unk0088f500, g_unk0088f7b8);
    constant = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006fcb60
void NuProcessColourFilter::initResources() {
  NuProcessColourFilterGen::initResources();
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    program = Unk006fc310(2, g_unk0088f948, g_unk0088f9e0);
    constant = 0x1e;
  } else {
    program = Unk006fc310(2, g_unk0088fc60, g_unk0088fd08);
    constant = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006fcbc0
void NuSSAOFilter::initResources() {
  NuSSAOFilterGen::initResources();
  if (g_PCSettings.use_hires) {
    if (d3dCore.depth_texture) {
      if (!d3dCore.f751)
        program = Unk006fc310(2, g_unk0088fe58, g_unk0088ff68);
      else
        program = Unk006fc310(2, g_unk0088fe58, g_unk00891028);
    } else if (g_PCSettings.allow_vendor_extensions && d3dCore.f751) {
      NuErrorUnk006e40d0("");
    } else {
      program = Unk006fc310(2, g_unk0088fe58, g_unk00891f08);
    }
    program2 = Unk006fc310(2, g_unk008731b8, g_unk00892fc8);
  }
  if (program == 0)
    g_PCSettings.ssao_supported = 0;
}

// FUNCTION: LEGOBATMAN 0x006fcc50
void NuEdgeAAFilter::initResources() {
  NuEdgeAAFilterGen::initResources();
  program = Unk006fc310(2, g_unk008731b8, g_unk008930b0);
}
