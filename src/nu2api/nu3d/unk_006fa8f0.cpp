// nu2api/nu3d, file unknown (between nugscn_dlist.cpp and numtl_dlist.cpp,
// after NuPostFilter::copy/blur7x7): NuDeferredFilter (RTTI vtable 0x89835c),
// the PC NuDeferredFilterGen.

#include "unk_006fa8f0_api.h"

#include "../../batman/pcsettings.h"
#include "../nucore/common.h"
#include "../numath/nuvec4_state.h"
#include "nucamera.h"
#include "nurndrstat_android_unk_vars.h"
#include "nutex.h"
#include <stdexcept>
#include <xutility>

#include "../../batman/cnuconsole_unk_api.h"
#include "../../batman/pc/d3dCore.h"
#include "../../batman/unk_0051e910_api.h"
#include "nu3d_includes_api.h"
#include "../numath/nuvec4_unk_api.h"
#include "nupostfilter.h"
#include "nurndrstat_android_unk_api.h"
#include "unk_00528e10_api.h"
#include "unk_006f3b70_api.h"
#include "../nucore/nuapi_unk.h"

struct nushaderprogram_s;

void Unk007002c0(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                 i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                 nushaderprogram_s *program); // shader model 2 path

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC; // pixel shader model

// GLOBAL: LEGOBATMAN 0x029f3e48
extern nushaderprogram_s *g_unk029f3e48; // blur program

// FUNCTION: LEGOBATMAN 0x006fa830
void NuPostFilter::blur7x7(nueffecttex_s *src, i32 src_level,
                           nueffecttex_s *dst, i32 dst_level, i32 a, i32 b,
                           bool c, f32 scale, nushaderprogram_s *program) {
  if (PCDeviceHardwareVertexProcessingPC >= 2)
    Unk007002c0(src, src_level, dst, dst_level, a, b, c, scale, program);
  else
    blurSM1(src, src_level, dst, dst_level, a, b, c, scale, blurSM1Program);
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

#include <stdarg.h>
#include <stddef.h>
#include <vector>

#include "../numath/numtx.h"
#include "unk_006fa8f0_vars.h"

struct Blk28;
struct FilterParamsSrc;
struct Unk_006ff540Arg;
struct Unk6ff680Params;
struct Unk_VtObj;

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

// GLOBAL: LEGOBATMAN 0x009a2344
f32 g_unk009a2344 = 1.0f;
// GLOBAL: LEGOBATMAN 0x029e3dc0
Unk_029e3dc0_s g_unk029e3dc0;
// GLOBAL: LEGOBATMAN 0x029df988
extern i32 g_unk029df988;
// GLOBAL: LEGOBATMAN 0x029de408
extern f32 g_unk029de408;
// GLOBAL: LEGOBATMAN 0x009a1970
extern i32 g_dwa_limit;
// GLOBAL: LEGOBATMAN 0x009a1974
extern i32 g_dwa_count;
// GLOBAL: LEGOBATMAN 0x029dcc12
extern u8 g_unk029dcc12;
// GLOBAL: LEGOBATMAN 0x029d1040
extern void *g_unk029d1040;
// GLOBAL: LEGOBATMAN 0x029d106c
extern void *g_unk029d106c;
// GLOBAL: LEGOBATMAN 0x029dcbec
extern void *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
extern void *g_nutex_029dcbf0;
// GLOBAL: LEGOBATMAN 0x029f3f14
extern i32 nuspecial_vertex_noffsets;
// GLOBAL: LEGOBATMAN 0x029f3f18
extern u32 nuspecial_vertex_offsets;
// GLOBAL: LEGOBATMAN 0x00b0ba90
extern D3DVIEWPORT9 g_nutex_viewport;
// GLOBAL: LEGOBATMAN 0x029dcd08
extern void (*g_unk029dcd08)(void);
// GLOBAL: LEGOBATMAN 0x029dcac4
extern i32 g_unk029dcac4;
// GLOBAL: LEGOBATMAN 0x029ee87c
extern i32 g_unk029ee87c;
union variptr_u;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern variptr_u *NuDisplayListStreamCursor;
// GLOBAL: LEGOBATMAN 0x00b05ffc
extern char g_unk00b05ffc[];
// GLOBAL: LEGOBATMAN 0x029f3f80
extern i32 g_unk029f3f80;
// GLOBAL: LEGOBATMAN 0x029f3f84
extern i32 g_unk029f3f84;

void SetUnk029f3e1c_v(i32 v);
void Unk_006ede20(void);
void FUN_00733f50(void);
void Unk_ResetRndrState(void);
void FUN_0052fef0();
void FUN_00530350();
i32 FUN_00531520(Unk_VtObj *o);
extern "C" void PcInputEndFrame(void);
extern "C" void PCDeviceResetSamplerDefaults(void);
void FUN_00692d50(i32 a, i32 b, i32 c, i32 d);
struct ShaderPair;
void FUN_006ea9b0();
void FUN_006f5590(void);
void DrawBucketFlush_007330f0(i32 idx, u8 flag);

static void Unk_006e40d0(...) {}

void Unk_HookUser_006e40d0(void *p) { Unk_006e40d0(p); }

// Stand-in for 0x006f9820 (lives in unk_006f3b70.cpp): gives NuRndrSwapScreen
// its register convention.
static void FUN_006f9820(Unk00737dc0Scene *obj, char skip_post) {
  f32 v = g_unk009a2344;
  i32 mode = g_PCSettings.dynamic_light_quality;
  if (mode == 2) {
    return;
  }
  if (obj->filter3c[6] == 0) {
    f32 d = v - 1.0;
    *(u32 *)&d &= 0x7fffffff;
    if (0.001f > d) {
      return;
    }
  }
  if (mode == 1 && obj->filter3c[6] > 0) {
    d3dCore.FUN_0052d040();
    g_unk029dcc24 = 3;
    g_nutex_viewport.MinZ = 0.0f;
    g_nutex_viewport.MaxZ = 1.0f;
    g_nutex_viewport.X = 0;
    g_nutex_viewport.Y = 0;
    g_nutex_viewport.Width = d3dCore.pp.BackBufferWidth;
    g_nutex_viewport.Height = d3dCore.pp.BackBufferHeight;
    NuVpSubmit(&g_nutex_viewport);
    if (!skip_post) {
      PCDeviceSetTexture(0, 0);
      PCDeviceSetTexture(1, 0);
      d3dCore.FUN_0052b0e0(1);
    }
  } else {
    u32 flags = 0;
    if (g_unk029dcc24 != 4 || g_unk029dcc2c != 0) {
      flags = 4;
    }
    PCDeviceClear(0, 0, flags, 0, 0.0f, 0);
    d3dCore.FUN_0052b0e0(0);
  }
}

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
    Unk00737dc0Scene *s = &((Unk00737dc0Scene *)&g_unk029e3dc0)[i];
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
  PCDeviceSetTransform((_D3DTRANSFORMSTATETYPE)2, (const _D3DMATRIX *)NuCameraGetViewportMtx());
  PCDeviceSetTransform((_D3DTRANSFORMSTATETYPE)3, (const _D3DMATRIX *)NuCameraGetScissorMtx());
  NuShaderManagerBindShader(0);
  g_nutex_029dcbec = 0;
  g_nutex_029dcbf0 = 0;
  if (g_unk029d1040) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520((Unk_VtObj *)g_unk029d106c);
    NudxFw_D3DEndCriticalSection();
    g_unk029d1040 = 0;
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
    Unk00737dc0Scene *s = &((Unk00737dc0Scene *)&g_unk029e3dc0)[i];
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
      Unk_006e40d0();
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
      FUN_006f9820(s, last == 0 && done == 0);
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
            Unk_006e40d0();
            break;
          default:
            Unk_006e40d0();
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

#include "../numath/numtx.h"

struct numtl_s;
typedef struct numtl_s NUMTL;




extern "C" void __cdecl _invalid_parameter_noinfo(void);

// MSVC8 _SECURE_SCL checked vector iterator: the base ctor zeroes the
// container, the derived one validates the pointer and adopts it.
struct IterBase006fb4a0 {
  const void *cont;
  IterBase006fb4a0() : cont(0) {}
};

struct Iter006fb4a0 : IterBase006fb4a0 {
  u32 ptr;
  Iter006fb4a0(u32 p, u32 first, u32 last, const void *c) {
    if (!(first <= p && p <= last)) {
      _invalid_parameter_noinfo();
    }
    cont = c;
    ptr = p;
  }
};

struct Vec006fb4a0 {
  u32 pad0;
  u32 first;
  u32 last;
  Iter006fb4a0 Begin();
  Iter006fb4a0 End();
};

struct Vec006fb500 {
  u32 pad0;
  u32 first;
  u32 last;
  Iter006fb4a0 Begin();
  Iter006fb4a0 End();
};













struct VecTidy006fb7d0 {
  u32 pad0;
  void *first;
  void *last;
  void *end;
  void Tidy();
  void Tidy2();
  void Tidy3();
};

void operator delete(void *p);

struct Elem8_006fb5d0 {
  u32 a;
  u32 b;
};








struct Unk006fb6a0Obj {
  __declspec(noinline) u32 *Run(u32 *a, u32 b, u32 *c);
};


struct Unk006fb6e0Obj {
  __declspec(noinline) u32 *Run(u32 *a, u32 b, u32 *c);
};


struct VecDtor006fb7a0 {
  u32 pad0;
  void *first;
  void *last;
  void *end;
  ~VecDtor006fb7a0();
};








struct Unk006fb800Obj {
  __declspec(noinline) u32 *Run(u32 *a, u32 *b, u32 *c);
};


struct Unk006fb830Obj {
  __declspec(noinline) u32 *Run(u32 *a, u32 *b, u32 *c);
};






struct Unk006f33b0Entry {
  u32 f0;
  u32 f4;
};

// std::vector<T>::_Buy for two 8-byte element types.
struct Vec006fb9c0 {
  u32 pad0;
  POST_VERTEX_SHADER_CACHE_ENTRY *first;
  POST_VERTEX_SHADER_CACHE_ENTRY *last;
  POST_VERTEX_SHADER_CACHE_ENTRY *end;
  bool Buy(u32 n);
};

struct Vec006fba10 {
  u32 pad0;
  Unk006f33b0Entry *first;
  Unk006f33b0Entry *last;
  Unk006f33b0Entry *end;
  bool Buy(u32 n);
};



extern "C" void _invalid_parameter_noinfo(void);

struct Pair006fc060 {
  u32 a;
  u32 b;
};






namespace std {
template <class T> T *_Allocate(unsigned int n, T *);
}
struct Pair8 {
  u32 a;
  u32 b;
};
void FUN_006fa470(Pair8 *first, Pair8 *last, const Pair8 *value);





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
  POST_SHADER_PROGRAM *Allocate(void);
};

// GLOBAL: LEGOBATMAN 0x029dd988
POST_SHADER_PROGRAM_POOL PostShaderProgramPool;
// The shaders that the filters use, with the token stream that each was compiled
// from. Mac: POST_VERTEX_SHADER_CACHE_ENTRY; the other's name follows it.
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
std::vector<POST_VERTEX_SHADER_CACHE_ENTRY> PostVertexShaderCache;
// GLOBAL: LEGOBATMAN 0x029dddc0
std::vector<POST_PIXEL_SHADER_CACHE_ENTRY> PostPixelShaderCache;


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

// SYNTHETIC: LEGOBATMAN 0x006f3350 std::_Allocate<POST_VERTEX_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f33b0 std::_Allocate<POST_PIXEL_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f3440 std::_Ptr_cat<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f3450 std::_Ptr_cat<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f3460 std::_Fill<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f3490 std::_Iter_random<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f34a0 std::_Move_cat<POST_VERTEX_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f34b0 std::_Fill<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f34e0 std::_Iter_random<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f34f0 std::_Move_cat<POST_PIXEL_SHADER_CACHE_ENTRY *>

// SYNTHETIC: LEGOBATMAN 0x006f3570 std::_Checked_base<POST_VERTEX_SHADER_CACHE_ENTRY *>(POST_VERTEX_SHADER_CACHE_ENTRY *&, std::_Unchanged_checked_iterator_base_type_tag)

// SYNTHETIC: LEGOBATMAN 0x006f3580 std::_Checked_base<POST_PIXEL_SHADER_CACHE_ENTRY *>(POST_PIXEL_SHADER_CACHE_ENTRY *&, std::_Unchanged_checked_iterator_base_type_tag)

// SYNTHETIC: LEGOBATMAN 0x006f3590 std::_Construct<POST_VERTEX_SHADER_CACHE_ENTRY, POST_VERTEX_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f35b0 std::_Destroy<POST_VERTEX_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f35c0 std::_Construct<POST_PIXEL_SHADER_CACHE_ENTRY, POST_PIXEL_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f35e0 std::_Destroy<POST_PIXEL_SHADER_CACHE_ENTRY>

// SYNTHETIC: LEGOBATMAN 0x006f35f0 std::_Copy_backward_opt<POST_VERTEX_SHADER_CACHE_ENTRY *, POST_VERTEX_SHADER_CACHE_ENTRY *, std::forward_iterator_tag>

// SYNTHETIC: LEGOBATMAN 0x006f3620 std::_Copy_backward_opt<POST_PIXEL_SHADER_CACHE_ENTRY *, POST_PIXEL_SHADER_CACHE_ENTRY *, std::forward_iterator_tag>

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

// SYNTHETIC: LEGOBATMAN 0x006fa350 std::_Vector_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::_Vector_iterator

// SYNTHETIC: LEGOBATMAN 0x006fa390 std::_Vector_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::_Vector_iterator

// SYNTHETIC: LEGOBATMAN 0x006fa3d0 std::_Vector_iterator<POST_VERTEX_SHADER_CACHE_ENTRY>::operator+

// SYNTHETIC: LEGOBATMAN 0x006fa410 std::_Vector_iterator<POST_PIXEL_SHADER_CACHE_ENTRY>::operator+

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
    PCDeviceCreateVertexShader((const unsigned long *)vertex.tokens, (IDirect3DVertexShader9 **)&vertex.shader);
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
    PCDeviceCreatePixelShader((const unsigned long *)pixel.tokens, (IDirect3DPixelShader9 **)&pixel.shader);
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
