// nu2api/nu3d/nu3d_includes.cpp: placed by tools/new.py; file name unproven.


#include "../../batman/cnuconsole_unk_vars.h"

#include "../nucore/common.h"

#include "../nucore/nuthread.h"

#include "nu3d_includes_vars.h"

#include "../numath/nufloat.h"

#include "../numath/nutrig.h"

#include "../numath/nutrig_unk.h"

#include "../numath/nuvec4_state.h"

#include "nu3d_types.h"

#include <string.h>

#include "../../batman/cnuconsole_unk_api.h"

#include "../../batman/pc/d3dCore.h"

#include "../../batman/pcsettings.h"

#include "../gamelib/listman_gen_api.h"

#include "../nucore/numem_unk_api.h"

#include "../nucore/pc/nufile_pc_api.h"

#include "nu3d_includes_api.h"

#include "../numath/nutrig_gen_api.h"

#include "../numath/nuvec4_unk_api.h"

#include "../numath/nuvec_unk_api.h"

#include "../nustreamprocess/nustreamprocess.h"

#include "../nuwin32/d3dCalls_unk_api.h"

#include "numtl.h"

#include "nurndrstat.h"

#include "nutex.h"

#include "pc/NuMovieGrab_PC_api.h"

#include "pc/nutex_pc_api.h"

#include "pc/nutex_pc_vars.h"

#include "unk_00528e10_api.h"

#include "unk_006f3b70_api.h"

#include "../numath/nuvec.h"

// nu2api/nu3d: NuMainFilterGen (RTTI vtable 0x8982bc; saga
// nupostfilter_generic.cpp). File name by analogy with the
// nu3d_includes.cpp anchor at 0x701e80; unproven.

#include "../../gameapi/unk_0058b6d0_vars.h"

#include "../numath/nuinline_unk.h"

#include "../numath/numtx.h"

#include "../numath/numtx_api.h"

#include "../numath/numtx_identity.h"

#include "../numath/numtx_inline_unk.h"

#include <math.h>

#include "nupostfilter.h"

#include "nurndrstat_android_unk_api.h"

#include "../nuwin32/pcdevicestatecache.h"

#include "../numath/nuvec4.h"

// nu2api/nu3d_includes.cpp: placed by tools/new.py; file name unproven.

#include "unk_006f3b70_vars.h"

#include <stddef.h>

#include "../nu2api_types.h"

#include "../nucore/numem.h"

#include "../nucore/nustring.h"

#include "../numath/nuplane.h"

#include "nurndr_dbg.h"

#include "../nucore/nupad_gen_api.h"

#include "../nucore/nutime_unk_api.h"

#include "nucamera.h"

#include "../nucore/nuapi_unk.h"

// nu2api/nu3d: NuEdgeAAFilterGen (RTTI vtable 0x897d7c; saga
// nupostfilter_generic.cpp), after the nu3d_includes.cpp anchor
// at 0x701e80. File boundary unproven.

// nu2api/nu3d: NuSSAOFilterGen (RTTI vtable 0x897dc4; saga
// nupostfilter_generic.cpp). File boundary unproven.

#include <stdlib.h>

#include "../numath/nutrig_gen_vars.h"

// nu2api/nu3d/nu3d_includes.cpp is named by the allocations in
// NuMovieGrabBegin. The Mac symbols place NuFileWriteBlockHeader,
// NuFileEndBlock and WriteAVIIndexEntry immediately before the public
// NuMovieGrab functions.

#include "numoviegrab.h"

#include <stdio.h>

// nu2api/nu3d/nu3d_includes.cpp (leaked __FILE__ in Destroy).

#include "../../batman/unk_005be5b0_api.h"

#include "../../gameapi/gameobject_unk.h"

#include <xmmintrin.h>

#include "../nucore/nufile.h"

#include "../numath/numath_types.h"

#include "../numath/nufloat_unk_api.h"

#include "nuhgobj_unk.h"

#include "nuspecial.h"

#include "../numath/nuvec_api.h"

#include "nuqfnt.h"

#include <stdarg.h>

#include "../nufile/nufpar.h"

#include "../nufile/nufpar_com_unk_api.h"

#include "nugscn_unk.h"

#include <float.h>

#include "../../gameapi/ai/aisys_unk.h"

#include "nurndrstat_android_unk_vars.h"

#include "nuwind.h"

#include "../numath/numaths_unk_api.h"

#include "nuhspecial.h"

#include "pc/effectsurface.h"

#include "../../batman/job_occlusion_api.h"

#include "../nucore/virtualstackallocator.h"

#include "unk_006fa8f0_vars.h"

#include "unk_006fcad0_api.h"

struct Unk00693010Shader;

void NuShaderManagerReleaseShader(Unk00693010Shader *shader);

extern "C" void *NuShaderManagerRetrieveShader(const void *desc,
                                               const void *material);

extern "C" void *NuShaderManagerRetrieveShaderVariant(const void *desc,
                                                      const void *material,
                                                      i32 variant);

char *Unk_006930b0(u32 index);

i32 FUN_007a46d0(i32 a, i32 b);

// Debug reports, compiled to a lone ret. Their callers show that they are
// variadic, and that VC8 saw a body: it leaves out a call of an empty function.
// What the body was is not known. Names made up.
// FUNCTION: LEGOBATMAN 0x006e40c0
static void NuErrorUnk006e40c0(...) {
  i32 unused;
  i32 *out = &unused;
  *out = 0;
}

// FUNCTION: LEGOBATMAN 0x006e40d0
static void NuErrorUnk006e40d0(...) {
  i32 unused;
  i32 *out = &unused;
  *out = 0;
}

// FUNCTION: LEGOBATMAN 0x006e40e0
static void NuErrorUnk006e40e0(...) {
  i32 unused;
  i32 *out = &unused;
  *out = 0;
}

// FUNCTION: LEGOBATMAN 0x006e40f0
static void NuErrorUnk006e40f0(...) {
  i32 unused;
  i32 *out = &unused;
  *out = 0;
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
// inline: keeps VC8 from using this body's register use in NuMtlSpecialSetUV,
// whose callee is in another object in the original.
// FUNCTION: LEGOBATMAN 0x006efa40
__declspec(noinline) inline void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer,
                                                    f32 u, f32 v) {
  mtl->shader.animation_offsets[layer][0] = u;
  mtl->shader.animation_offsets[layer][1] = v;
}

extern f32 FrameShaderMaterialAnimationTime;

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

extern Unk_029f4018_s g_unk029f4018;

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
  char pad0[0x74];
  i16 s74;
  char pad76[0xb8 - 0x76];
  i32 f_b8;
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x006efb80
i32 Unk006efb80Obj::Get() {
  if (s74 != 0)
    return s74;
  return f_b8;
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

// Stand-in for 0x006e5bb0 (lives in pc/nutex_pc.cpp): gives FUN_006efba0 its
// register convention.
static void FUN_006e5bb0(i32 mode, u32 arg) {
  if (PCDeviceStateCacheEnabled != 0 && g_unk009d6978.state_key == mode && mode != 10) {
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

extern u32 g_unk009a21c4[4];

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

struct Unk006f6410Obj;

// GLOBAL: LEGOBATMAN 0x029dcbf4
extern Unk006f6410Obj *g_unk029dcbf4;

// GLOBAL: LEGOBATMAN 0x009a1e20
extern char g_unk009a1e20[];

// GLOBAL: LEGOBATMAN 0x009a1e30
char g_unk009a1e30[16] = {0, 0, -128, 63, 0, 0, -128, -65,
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

static inline void NuRndrStateSetFogState(f32 near_distance, f32 far_distance,
                                          i32 colour, f32 density, f32 h,
                                          f32 i) {
  (*(RenderStateFogView *)&render_state.global_id).fog_near = near_distance;
  (*(RenderStateFogView *)&render_state.global_id).fog_far = far_distance;
  (*(RenderStateFogView *)&render_state.global_id).fog_colour = colour;
  (*(RenderStateFogView *)&render_state.global_id).fog_density = density;
  (*(RenderStateFogView *)&render_state.global_id).fog_value_258 = h;
  (*(RenderStateFogView *)&render_state.global_id).fog_value_25c = i;
  (*(RenderStateFogView *)&render_state.global_id).fog_packet = 0;
  ++(*(RenderStateFogView *)&render_state.global_id).global_id;
  ++(*(RenderStateFogView *)&render_state.global_id).fog_id;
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
f32 g_unk00b097c0;

// GLOBAL: LEGOBATMAN 0x02995e4c
extern f32 g_unk02995e4c;

// FUNCTION: LEGOBATMAN 0x006f02d0
void Unk_006f02d0(f32 a, f32 b) {
  g_unk00b097c0 = a;
  g_unk02995e4c = b;
}

// GLOBAL: LEGOBATMAN 0x029dcdbc
extern i32 g_unk029dcdbc;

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

// Scene upload buffer (nugscn_dlist.cpp): start / cursor / end of the
// temporary read buffer.
// GLOBAL: LEGOBATMAN 0x029dcdd8
extern u8 *g_unk029dcdd8;

// GLOBAL: LEGOBATMAN 0x029dcddc
extern u8 *g_unk029dcddc;

// GLOBAL: LEGOBATMAN 0x029dcde0
extern u8 *g_unk029dcde0;

// GLOBAL: LEGOBATMAN 0x009a1e70
i32 g_unk009a1e70 = 0x2800000;

// GLOBAL: LEGOBATMAN 0x00b109a8
Unk_00b109a8_s g_unk00b109a8;

struct Unk6f0520Buf;

struct Unk6f0520Buf;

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

struct IDirect3DTexture9;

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

// Stand-in for 0x006e40e0 (nufile_pc.cpp): the visible empty
// body lets VC8 keep registers across the call.
static void NuPtlDmaSlotsExhausted006e40e0(...) {
  i32 length;
  i32 *out = &length;
  *out = 0;
}

extern "C" void *memset(void *, int, unsigned int);

extern "C" void *memset(void *p, int v, u32 n);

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
    Unk_006e40c0(a4);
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
  memset(&(*(SceneVideoResources *)&g_unk00b109a8), 0, sizeof((*(SceneVideoResources *)&g_unk00b109a8)));
  bytes_read = NuFileRead(file, &section_size, 4);
  if (scene != 0) {
    (*(SceneVideoResources *)&g_unk00b109a8).texture_count = (u16)scene->count;
    (*(SceneVideoResources *)&g_unk00b109a8).textures = (void **)g_unk029dcddc;
    g_unk029dcddc += scene->count * 4;
    memset((*(SceneVideoResources *)&g_unk00b109a8).textures, 0, scene->count * 4);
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
            (IDirect3DCubeTexture9 **)&(*(SceneVideoResources *)&g_unk00b109a8).textures[i]);
        NudxFw_D3DEndCriticalSection();
        i += 5;
      } else {
        (*(SceneVideoResources *)&g_unk00b109a8).textures[i] = 0;
        FUN_006e6920((Unk6e6920Info *)entry, (Unk6e6920Tex *)data, entry->size,
                     (IDirect3DTexture9 **)&(*(SceneVideoResources *)&g_unk00b109a8).textures[i]);
      }
      g_unk029dcddc -= entry->size;
    }
  } else {
    bytes_read += NuFileRead(file, &(*(SceneVideoResources *)&g_unk00b109a8).texture_count, 2);
    (*(SceneVideoResources *)&g_unk00b109a8).textures = (void **)g_unk029dcddc;
    g_unk029dcddc += (*(SceneVideoResources *)&g_unk00b109a8).texture_count * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      Unk_006e40c0(a4);
      return -1;
    }
    memset((*(SceneVideoResources *)&g_unk00b109a8).textures, 0,
           (*(SceneVideoResources *)&g_unk00b109a8).texture_count * 4);
    for (i = 0; i != (*(SceneVideoResources *)&g_unk00b109a8).texture_count; i++) {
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
        NuPtlDmaSlotsExhausted006e40e0();
        (*(SceneVideoResources *)&g_unk00b109a8).textures[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += hdr.size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          Unk_006e40c0(a4);
          return -1;
        }
        bytes_read += NuFileRead(file, data, hdr.size);
        if (hdr.width < 0) {
          hdr.width = -hdr.width;
          NudxFw_D3DBeginCriticalSection();
          PCDeviceUnk005313f0(
              data, hdr.size,
              (IDirect3DCubeTexture9 **)&(*(SceneVideoResources *)&g_unk00b109a8).textures[i]);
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
          PCDeviceCreateTextureFromMemoryEx(data, hdr.size, -3, -3, -1, 0, 0, 1,
                                            -1, ((skip & 0x1f) << 26) | 5, 0, 0,
                                            0,
                                            &(*(SceneVideoResources *)&g_unk00b109a8).textures[i]);
          NudxFw_D3DEndCriticalSection();
          if ((*(SceneVideoResources *)&g_unk00b109a8).textures[i] == 0) {
            Unk_006e40c0(a4);
            return -1;
          }
        }
        g_unk029dcddc -= hdr.size;
      }
    }
  }
  {
    void *locked = 0;
    bytes_read +=
        NuFileRead(file, &(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffer_count, 2);
    (*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers = (void **)g_unk029dcddc;
    g_unk029dcddc += (*(SceneVideoResources *)&g_unk00b109a8).vertex_buffer_count * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      Unk_006e40c0(a4);
      return -1;
    }
    for (i = 0; i != (*(SceneVideoResources *)&g_unk00b109a8).vertex_buffer_count; i++) {
      u32 size = 0;
      bytes_read += NuFileRead(file, &size, 4);
      if (size == 0) {
        NuPtlDmaSlotsExhausted006e40e0();
        (*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          Unk_006e40c0(a4);
          return -1;
        }
        bytes_read += NuFileRead(file, data, size);
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreateVertexBuffer(size, 0, 0, 1,
                                   &(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i]);
        ((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i])
            ->vtbl->Lock(
                (Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i], 0, 0,
                &locked, 0);
        memcpy(locked, data, size);
        ((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i])
            ->vtbl->Unlock(
                (Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).vertex_buffers[i]);
        NudxFw_D3DEndCriticalSection();
        g_unk029dcddc -= size;
      }
    }
  }
  {
    void *locked = 0;
    bytes_read +=
        NuFileRead(file, &(*(SceneVideoResources *)&g_unk00b109a8).index_buffer_count, 2);
    (*(SceneVideoResources *)&g_unk00b109a8).index_buffers = (void **)g_unk029dcddc;
    g_unk029dcddc += (*(SceneVideoResources *)&g_unk00b109a8).index_buffer_count * 4;
    if (g_unk029dcddc >= g_unk029dcde0) {
      Unk_006e40c0(a4);
      return -1;
    }
    for (i = 0; i != (*(SceneVideoResources *)&g_unk00b109a8).index_buffer_count; i++) {
      u32 size = 0;
      bytes_read += NuFileRead(file, &size, 4);
      if (size == 0) {
        NuPtlDmaSlotsExhausted006e40e0();
        (*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i] = 0;
      } else {
        data = g_unk029dcddc;
        g_unk029dcddc += size;
        if (g_unk029dcddc >= g_unk029dcde0) {
          goto fail;
        }
        bytes_read += NuFileRead(file, data, size);
        NudxFw_D3DBeginCriticalSection();
        PCDeviceCreateIndexBuffer(size, 0, 0x65, 1,
                                  &(*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i], 0);
        ((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i])
            ->vtbl->Lock((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i],
                         0, 0, &locked, 0);
        memcpy(locked, data, size);
        ((Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i])
            ->vtbl->Unlock(
                (Unk6f0520Buf *)(*(SceneVideoResources *)&g_unk00b109a8).index_buffers[i]);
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

// Its address taken, the stand-in keeps the stack arguments of 0x0070a550.
f32 (*Unk_CurveEvalUser_0070e0a0(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *) {
  return NuAnimCurveCalcVal2;
}

// Its address taken, the stand-in keeps the stack arguments of 0x0070a550.
f32 (*Unk_CurveEvalUser_00713250(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *) {
  return NuAnimCurveCalcVal2;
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

#define e (&g_unk029e6520[j])
