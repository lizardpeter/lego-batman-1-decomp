// nu2api/nu3d, file unknown (between nugscn_dlist.cpp and numtl_dlist.cpp):
// NuEffectTexCreate2D (inlined into NuMotionAccumFilter::initTextureResources,
// so one TU), NuMainFilter's texture resources (RTTI vtable 0x8979e4, slots 3
// and 4), NuMotionAccumFilter (RTTI vtable 0x8982e4).

#include "unk_006f3b70_api.h"

#include "../../batman/cnuconsole_unk_vars.h"
#include "../../gameapi/unk_0058b6d0_vars.h"
#include "../nucore/common.h"
#include "../nucore/nuthread.h"
#include "../nulgt_unk_vars.h"
#include "../numath/nufloat.h"
#include "../numath/numtx_identity.h"
#include "nu3d_types.h"
#include "nucamera_gen_vars.h"
#include "nu3d_includes_vars.h"
#include "nurndrstat.h"
#include "nurndrstat_android_unk_vars.h"
#include "nutex.h"
#include <math.h>
#include <stdio.h>
#include <xmemory>

#include "../../batman/cnuconsole_unk_api.h"
#include "../../batman/pc/d3dCore.h"
#include "../../batman/pcsettings.h"
#include "../nucore/numem_unk_api.h"
#include "../nulgt_unk_api.h"
#include "../numath/numaths_unk_api.h"
#include "../numath/nutrig_gen_api.h"
#include "../numath/nuvec4_unk_api.h"
#include "../numath/nuvec_unk_api.h"
#include "../nuportal_unk_api.h"
#include "../nuvp_unk_api.h"
#include "nuanim_gen_api.h"
#include "nucamera_gen_api.h"
#include "numainfilter_gen_unk_api.h"
#include "numtl.h"
#include "nu3d_includes_api.h"
#include "nurndrstat_android_unk_api.h"
#include "pc/NuMovieGrab_PC_api.h"
#include "pc/nutex_pc_api.h"
#include "pc/nutex_pc_vars.h"
#include "shader_uniforms.h"
#include "unk_00528e10_api.h"
#include "unk_006f3b70_vars.h"
#include "unk_007040c0_api.h"
#include <d3dx9math.h>

// Stand-in for 0x006e40d0 (lives in nucore/pc/nufile_pc.cpp): the empty error
// report; its callers know it clobbers nothing.
static void Unk_006e40d0(...) {}
void Unk_HookUser_006e40d0(void *p) { Unk_006e40d0(p); }

static inline nueffecttex_s *NuEffectTexAlloc() {
  for (i32 i = 0; i != 32; i++) {
    if (!g_unk0299656c[i]) {
      g_unk0299656c[i] = 1;
      return &g_unk00b10ad8[i];
    }
  }
  Unk_006e40d0();
  return 0;
}

#include "../numath/nuvec4.h"

#include "nugscn_unk.h"
#include "nupostfilter_inl.h"
#include "pc/effectsurface.h"
#include "../../batman/move_unk_api.h"
// GLOBAL: LEGOBATMAN 0x029f1ab0
g_movieGrabThreads_vars g_movieGrabThreads;

// GLOBAL: LEGOBATMAN 0x029dddd0
PC_EFFECT_SURFACE g_unk029dddd0;

// GLOBAL: LEGOBATMAN 0x029ddd94
PC_EFFECT_SURFACE g_unk029ddd94;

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
struct Unk006f0da0Scene {
  char pad0[0xc];
  void **materials;
  i32 material_count;
  char pad10[0x58];
  i32 max_portals;
  char pad70[0x160];
  Unk006f0da0Native *native;
};
struct Unk6f0f50Arg;
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);

// FUNCTION: LEGOBATMAN 0x006f0da0
void FUN_006f0da0(Unk006f0da0Scene *scene) {
  Unk006f0da0Native *native = scene->native;
  u8 dynamic = 0;
  for (u32 i = 0; i != native->geometry_count; ++i) {
    Unk006f0da0Geom *geometry = native->geometries[i];
    geometry->index_buffer = (void **)g_unk00b109a8.f_c[(u32)geometry->index_buffer];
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
  memcpy(native->vertex_buffers, g_unk00b109a8.f_4, g_unk00b109a8.SceneVideoResourcesPC * 4);
  memcpy(native->index_buffers, g_unk00b109a8.f_c, g_unk00b109a8.f_8 * 4);
  for (i32 m = 0; m < scene->material_count; ++m) {
    NuMtlUpdate((numtl_s *)scene->materials[m]);
  }
  NuPortalMaxDepth((NUGSCN_s *)scene, scene->max_portals);
}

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
extern "C" void PCDeviceReleaseTexture(void *texture);
char *Unk_006930b0(u32 index);

// FUNCTION: LEGOBATMAN 0x006f0f50
void FUN_006f0f50(Unk6f0f50Arg *arg) {
  Unk6f0f50Sub *sub = arg->sub;
  u32 i;
  for (i = 0; i != sub->count0; i++) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture(&sub->tex0[i]);
    NudxFw_D3DEndCriticalSection();
  }
  for (i = 0; i != sub->count1; i++) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture(&sub->tex1[i]);
    NudxFw_D3DEndCriticalSection();
  }
  for (i = 0; i != (u32)arg->count; i++) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture((void **)(arg->textures[i] + 0x7c));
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
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);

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

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct DWA_WEIGHT_BLOCK { // size 0x208
  u32 unknown_00[2];              // 0x000
  f32 values[128];                // 0x008
} DWA_WEIGHT_BLOCK;

#include "nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

#include <string.h>

extern void (**CurrentItemTable)(void *);

void FUN_006eb8c0(void);
void FUN_00732a40(int a, int b);
void FUN_00733f50(void);
void FUN_007216d0(void);
// GLOBAL: LEGOBATMAN 0x029f44c0
extern int g_unk029f44c0;
struct nudisplaysortnode_s;
// GLOBAL: LEGOBATMAN 0x029f452c
extern nudisplaysortnode_s *g_unk029f452c;
// GLOBAL: LEGOBATMAN 0x029f45f8
extern u8 *g_unk029f45f8;
struct DynItem732a40;
// GLOBAL: LEGOBATMAN 0x029f4514
char g_unk029f4514[20];
// GLOBAL: LEGOBATMAN 0x029dcac4
extern int g_unk029dcac4;
union variptr_u;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern variptr_u *NuDisplayListStreamCursor;
// GLOBAL: LEGOBATMAN 0x029ee87c
int g_unk029ee87c;
// GLOBAL: LEGOBATMAN 0x029f45f4
extern int g_unk029f45f4;
// GLOBAL: LEGOBATMAN 0x00b05ffc
char g_unk00b05ffc[4];

// FUNCTION: LEGOBATMAN 0x006f1440
void FUN_006f1440(int a, int b) {
  FUN_006eb8c0();
  g_unk029f4018.PCDisplaySceneList = 0;
  g_unk029f44c0 = 0;
  (*(i32 *)&g_unk029f452c) = 0;
  (*(i32 *)&g_unk029f45f8) = 0;
  (*(void **)&g_unk029f44d0.f_10) = g_unk029f4514;
  FUN_00732a40(a, b);
  g_unk029f441c.f_74 |= 0x10;
  g_unk029f441c.f_7c = 0;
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

struct Unk006f16d0Cursor {
  u8 *p;
};

union variptr_u;
extern variptr_u *NuDisplayListStreamCursor;

struct Unk006f1650List {
  u8 pad0[0x14];
  Unk006f16d0Cmd *mtl_last; // 0x14
  u8 *dynamic_geometry;     // 0x18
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

struct DLMtx {
  f32 m[16];
};
struct DLVec {
  f32 x, y, z;
};
struct DLVari {
  DLMtx *p;
};
// The original's 0x6e4320 (annotated in pc/nutex_pc.cpp, where its address
// lies): a static of the TU this caller came from, so it takes its arguments
// in ecx/eax. A second copy here gives the call below that convention.
static void PCSpecialTransposeMatrix(DLMtx *out, DLMtx *matrix) {
  f32 saved;
  out->m[0] = matrix->m[0];
  saved = matrix->m[1];
  out->m[1] = matrix->m[4];
  out->m[4] = saved;
  saved = matrix->m[2];
  out->m[2] = matrix->m[8];
  out->m[8] = saved;
  saved = matrix->m[3];
  out->m[3] = matrix->m[12];
  out->m[12] = saved;
  out->m[5] = matrix->m[5];
  saved = matrix->m[6];
  out->m[6] = matrix->m[9];
  out->m[9] = saved;
  saved = matrix->m[7];
  out->m[7] = matrix->m[13];
  out->m[13] = saved;
  out->m[10] = matrix->m[10];
  saved = matrix->m[11];
  out->m[11] = matrix->m[14];
  out->m[14] = saved;
  out->m[15] = matrix->m[15];
}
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
  PCSpecialTransposeMatrix(result, matrix);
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
struct Unk_VtObj2;
struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);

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
  sum = NuVecMagSqr((nuvec_s *)((u8 *)buffer->p + 0x10));
  sum = NuVecMagSqr((nuvec_s *)buffer->p) + sum;
  sum = NuVecMagSqr((nuvec_s *)((u8 *)buffer->p + 0x20)) + sum;
  f32 radius = NuFsqrt((f32)(sum * 0.3333333432674408));
  buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
  *(f32 *)buffer->p = radius;
  buffer->p = (DLMtx *)((u8 *)buffer->p + 4);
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

void FUN_006f5e60(Unk006efb80Obj *o);
// GLOBAL: LEGOBATMAN 0x009a1e78
void (*PCDisplayItemHandlerPrefix[2])(void *) = {(void (*)(void *))FUN_006f5e60};
struct Unk006f6410Obj;
void FUN_006f6410(Unk006f6410Obj *o);
// GLOBAL: LEGOBATMAN 0x009a1f40
void (*PCDisplayShadowItemHandlers[2])(void *) = {(void (*)(void *))FUN_006f6410};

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
  Unk_006e40d0(special, m);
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
    Unk_006e40d0();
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
i32 g_unk009a21d4 = -1;
i32 NuMotionAccum_Process();

struct Unk6f49e0Vp {
  u32 X;
  u32 Y;
  u32 Width;
  u32 Height;
  f32 MinZ;
  f32 MaxZ;
};
// GLOBAL: LEGOBATMAN 0x00b0ba90
extern Unk6f49e0Vp g_nutex_viewport;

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

#include "../numath/numtx_inline_unk.h"
#include "nucamera.h"

extern NUCAMERA global_camera;

struct Unk6f1e80Vp {
  char pad[0x80];
};
struct numtx_s;
// GLOBAL: LEGOBATMAN 0x009a7010
extern numtx_s vpc_sci_mtx;
struct numtx_s;
// GLOBAL: LEGOBATMAN 0x009a7050
extern numtx_s vpc_vport_mtx;

// FUNCTION: LEGOBATMAN 0x006f1e80
extern "C" void NuCameraSet(nucamera_s *a) {
  FUN_0072ffc0((Unk0072fd90Cam *)a, 0);
  FUN_0071a710((nuvpcurrent_s *)&(*(Unk6f1e80Vp *)&g_unk009a6f50));
  NuMtxMulH(&vpc_vport_mtx, &g_unk009a6fd0, (NUMTX *)&(*(Unk6f1e80Vp *)&g_unk009a6f50));
  vpc_sci_mtx = vpc_vport_mtx;
}

struct Unk6f1ed0Cam {
  NUMTX mtx;
  f32 f40;
  f32 pad44;
  f32 f48;
  f32 f4c;
  f32 f50;
  f32 pad54[2];
  f32 f5c;
  f32 pad60[3];
};
extern "C" void PCDeviceSetTransform(i32 state, const void *matrix);
// GLOBAL: LEGOBATMAN 0x009a6f10
extern NUMTX g_unk009a6f10;

// FUNCTION: LEGOBATMAN 0x006f1ed0
void FUN_006f1ed0(NUMTX *m, f32 a, f32 b, f32 c, f32 d, f32 e) {
  Unk6f1ed0Cam cam;
  cam.mtx = *m;
  cam.f40 = a;
  cam.f48 = b;
  cam.f4c = c;
  cam.f50 = d;
  cam.f5c = e;
  FUN_0072ffc0((Unk0072fd90Cam *)&cam, 0);
  FUN_0071a710((nuvpcurrent_s *)&(*(Unk6f1e80Vp *)&g_unk009a6f50));
  NuMtxMulH(&vpc_vport_mtx, &g_unk009a6fd0, (NUMTX *)&(*(Unk6f1e80Vp *)&g_unk009a6f50));
  vpc_sci_mtx = vpc_vport_mtx;
  PCDeviceSetTransform(2, &(*(NUMTX *)&g_unk009a6ed0));
  PCDeviceSetTransform(3, &g_unk009a6f10);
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
extern Unk006f1ff0Entry *g_unk009a2010;
// GLOBAL: LEGOBATMAN 0x029941f8
Unk006f1ff0Entry g_unk029941f8[64];

// FUNCTION: LEGOBATMAN 0x006f1fe0
void FUN_006f1fe0(void) { g_unk009a2010 = g_unk029941f8; }

// FUNCTION: LEGOBATMAN 0x006f1ff0
void FUN_006f1ff0(void) {
  if (g_unk009a2010 != g_unk029941f8 + 64) {
    g_unk009a2010->camera = global_camera;
    g_unk009a2010->camera_id = ((i16)render_state.camera_id);
    g_unk009a2010++;
  } else {
    Unk_006e40d0();
  }
}

// FUNCTION: LEGOBATMAN 0x006f2030
void FUN_006f2030(void) {
  if (g_unk009a2010 != g_unk029941f8) {
    g_unk009a2010--;
    if (g_unk009a2010->camera_id != ((i16)render_state.camera_id)) {
      FUN_0072ffc0((Unk0072fd90Cam *)&g_unk009a2010->camera, 0);
      (*(i16 *)&render_state.camera_id) = g_unk009a2010->camera_id;
    }
  } else {
    Unk_006e40d0();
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

// GLOBAL: LEGOBATMAN 0x009696f0
extern numtx_s numtx_identity;

struct NUVEC4BLOCK {
  f32 x[4];
  f32 y[4];
  f32 z[4];
};

// GLOBAL: LEGOBATMAN 0x009a2008
i32 PCClipExtentsEnabled = 1;
// GLOBAL: LEGOBATMAN 0x009d6c68
extern u32 CpuHasSse;
// GLOBAL: LEGOBATMAN 0x009a2020
u32 ClipOutcodeMask32[4] = {32, 32, 32, 32};
// GLOBAL: LEGOBATMAN 0x009a2030
u32 ClipOutcodeMask16[4] = {16, 16, 16, 16};
// GLOBAL: LEGOBATMAN 0x009a2040
u32 ClipOutcodeMask1[4] = {1, 1, 1, 1};
// GLOBAL: LEGOBATMAN 0x009a2050
u32 ClipOutcodeMask2[4] = {2, 2, 2, 2};
// GLOBAL: LEGOBATMAN 0x009a2060
u32 ClipOutcodeMask8[4] = {8, 8, 8, 8};
// GLOBAL: LEGOBATMAN 0x009a2070
u32 ClipOutcodeMask4[4] = {4, 4, 4, 4};
// GLOBAL: LEGOBATMAN 0x009a2190
int g_nutex_unresolved_tid = -1;
// GLOBAL: LEGOBATMAN 0x009a2194
i32 g_unk_009a2194 = -1;
// GLOBAL: LEGOBATMAN 0x009a21c0
i32 FrameShaderMaterialFirstCall = 1;
// GLOBAL: LEGOBATMAN 0x009a21c4
u32 g_unk009a21c4[4] = {0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000};
// GLOBAL: LEGOBATMAN 0x009a2080
f32 ClipOutcodeMinusOne[4] = {-1.0f, -1.0f, -1.0f, -1.0f};
// GLOBAL: LEGOBATMAN 0x009a20a0
f32 ClipFarLimits[4] = {1.0f, 1.0f, 1.0f, 1.0f};
// GLOBAL: LEGOBATMAN 0x029e640c
f32 zx;
// GLOBAL: LEGOBATMAN 0x029f3414
extern f32 zy;
// GLOBAL: LEGOBATMAN 0x02995e00
extern NUMTX clip_test_mtx;
// GLOBAL: LEGOBATMAN 0x029dcf80
NUVEC4BLOCK ClipCornerBlocks[2];
// GLOBAL: LEGOBATMAN 0x029dd000
NUVEC4BLOCK ClipTransformedBlocks[2];
// GLOBAL: LEGOBATMAN 0x00b06000
u32 clip_outcode_workspace_prefix[8];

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
    Unk_006e40d0();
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

#include "../numath/nutrig_unk.h"
// GLOBAL: LEGOBATMAN 0x029d1278
extern f32 g_unk029d1278;
// GLOBAL: LEGOBATMAN 0x00b0bab0
extern f32 g_unk00b0bab0;
// GLOBAL: LEGOBATMAN 0x00b0baf8
extern f32 g_unk00b0baf8;
// GLOBAL: LEGOBATMAN 0x00b1bf6c
extern f32 g_unk00b1bf6c;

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
// GLOBAL: LEGOBATMAN 0x029e3c70
f32 g_unk029e3c70[16];
// GLOBAL: LEGOBATMAN 0x029e3cb0
f32 g_unk029e3cb0[16];
// GLOBAL: LEGOBATMAN 0x029e3d40
f32 g_unk029e3d40[16];
// GLOBAL: LEGOBATMAN 0x029e3d80
f32 g_unk029e3d80[16];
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
// GLOBAL: LEGOBATMAN 0x029edc78
NUVEC NuRndrDebBase;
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
// GLOBAL: LEGOBATMAN 0x029ee870
i32 *g_unk029ee870;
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
// GLOBAL: LEGOBATMAN 0x029f1aa0
NUVEC NuRndrDebRange;
extern NUMTX g_unk009a6fd0;
struct numtx_s;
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
    *(NUMTX *)((u8 *)&(*(numtx_s *)((u8 *)&g_unk009a6f50 + 0x40))) = state->screen;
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
u8 *Unk_006f2c20(void) { return ((u8 *)&(*(numtx_s *)((u8 *)&g_unk009a6f50 + 0x40))); }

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

void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);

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

struct Unk006f2fc0Elem {
  u32 f0;
  u32 f4;
};
struct Unk006f2fc0Vec {
  u32 pad0;
  Unk006f2fc0Elem *first;
  Unk006f2fc0Elem *last;
  Unk006f2fc0Elem *end;
  i32 Capacity() const;
  i32 Size() const;
};

// FUNCTION: LEGOBATMAN 0x006f2fc0
i32 Unk006f2fc0Vec::Capacity() const {
  if (first == 0) {
    return 0;
  }
  return end - first;
}

// FUNCTION: LEGOBATMAN 0x006f2fe0
i32 Unk006f2fc0Vec::Size() const {
  if (first == 0) {
    return 0;
  }
  return last - first;
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct Unk006f3160Cont {
  u32 pad0;
  u32 pad4;
  u32 end;
};
struct Unk006f3160Iter {
  Unk006f3160Cont *cont;
  u32 ptr;
  Unk006f3160Iter *Next();
  Unk006f3160Iter *Next2();
  Unk006f3160Iter *Next3();
};

struct Unk006f3060Iter {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

struct Unk_006f3000_s {
  Unk_006f3000_s *Get();
};

// FUNCTION: LEGOBATMAN 0x006f3000
Unk_006f3000_s *Unk_006f3000_s::Get() { return this; }

struct Unk006f3010Vec {
  u32 pad0;
  Unk006f2fc0Elem *first;
  Unk006f2fc0Elem *last;
  Unk006f2fc0Elem *end;
  i32 Capacity() const;
  i32 Size() const;
};

// FUNCTION: LEGOBATMAN 0x006f3010
i32 Unk006f3010Vec::Capacity() const {
  if (first == 0) {
    return 0;
  }
  return end - first;
}

// FUNCTION: LEGOBATMAN 0x006f3030
i32 Unk006f3010Vec::Size() const {
  if (first == 0) {
    return 0;
  }
  return last - first;
}

struct Unk_006f3050_s {
  Unk_006f3050_s *Get();
};

// FUNCTION: LEGOBATMAN 0x006f3050
Unk_006f3050_s *Unk_006f3050_s::Get() { return this; }

// FUNCTION: LEGOBATMAN 0x006f3060
void **Unk006f3060Iter::Deref() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  return ptr;
}

struct Unk006f30c0Iter {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

struct Unk006f3090Iter {
  void *container;
  void **ptr;
  bool Equal(const Unk006f3090Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f3090
bool Unk006f3090Iter::Equal(const Unk006f3090Iter &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr == other.ptr;
}

// FUNCTION: LEGOBATMAN 0x006f30c0
void **Unk006f30c0Iter::Deref() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  return ptr;
}

struct Unk006f30f0Iter {
  void *container;
  void **ptr;
  bool Equal(const Unk006f30f0Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f30f0
bool Unk006f30f0Iter::Equal(const Unk006f30f0Iter &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr == other.ptr;
}

struct Unk006f3120 {
  Unk006f3120(i32 a);
};

// FUNCTION: LEGOBATMAN 0x006f3120
Unk006f3120::Unk006f3120(i32 a) {}

struct Unk006f3130 {
  void Free(void *p, u32 n);
};

// FUNCTION: LEGOBATMAN 0x006f3130
void Unk006f3130::Free(void *p, u32 n) { ::operator delete(p); }

struct Unk006f3140 {
  Unk006f3140(i32 a);
};

// FUNCTION: LEGOBATMAN 0x006f3140
Unk006f3140::Unk006f3140(i32 a) {}

struct Unk006f3150 {
  void Free(void *p, u32 n);
};

// FUNCTION: LEGOBATMAN 0x006f3150
void Unk006f3150::Free(void *p, u32 n) { ::operator delete(p); }

// FUNCTION: LEGOBATMAN 0x006f3160
Unk006f3160Iter *Unk006f3160Iter::Next() {
  if (cont == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < cont->end)) {
    _invalid_parameter_noinfo();
  }
  ptr += 8;
  return this;
}

// FUNCTION: LEGOBATMAN 0x006f3190
Unk006f3160Iter *Unk006f3160Iter::Next2() {
  if (cont == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < cont->end)) {
    _invalid_parameter_noinfo();
  }
  ptr += 8;
  return this;
}

struct Elem8A {
  u32 a;
  u32 b;
};

struct Unk006f3200Iter {
  void *container;
  Elem8A *ptr;
  i32 Diff(const Unk006f3200Iter &other) const;
};

struct Unk006f31c0 {
  i32 m0;
  Unk006f31c0();
};

// FUNCTION: LEGOBATMAN 0x006f31c0
Unk006f31c0::Unk006f31c0() : m0(0) {}

struct Unk006f31d0 {
  i32 m0;
  Unk006f31d0();
};

// FUNCTION: LEGOBATMAN 0x006f31d0
Unk006f31d0::Unk006f31d0() : m0(0) {}

// FUNCTION: LEGOBATMAN 0x006f31e0
i32 Unk_006f31e0(void) { return 0x1fffffff; }

// FUNCTION: LEGOBATMAN 0x006f31f0
i32 Unk_006f31f0(void) { return 0x1fffffff; }

// FUNCTION: LEGOBATMAN 0x006f3200
i32 Unk006f3200Iter::Diff(const Unk006f3200Iter &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr - other.ptr;
}

struct Elem8B {
  u32 a;
  u32 b;
};

struct Unk006f3230Iter {
  void *container;
  Elem8B *ptr;
  i32 Diff(const Unk006f3230Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f3230
i32 Unk006f3230Iter::Diff(const Unk006f3230Iter &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr - other.ptr;
}

struct PairIterAdd {
  struct Elem8 {
    u32 a, b;
  };
  struct View {
    char pad0[4];
    Elem8 *begin;
    Elem8 *end;
  } *container;
  Elem8 *ptr;
  PairIterAdd &Add(i32 n);
};

// FUNCTION: LEGOBATMAN 0x006f3260
PairIterAdd &PairIterAdd::Add(i32 n) {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  Elem8 *p = ptr + n;
  if (p > container->end || p < container->begin) {
    _invalid_parameter_noinfo();
  }
  ptr += n;
  return *this;
}

struct PairIterAdd2 {
  struct Elem8 {
    u32 a, b;
  };
  struct View {
    char pad0[4];
    Elem8 *begin;
    Elem8 *end;
  } *container;
  Elem8 *ptr;
  PairIterAdd2 &Add(i32 n);
};

// FUNCTION: LEGOBATMAN 0x006f32a0
PairIterAdd2 &PairIterAdd2::Add(i32 n) {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  Elem8 *p = ptr + n;
  if (p > container->end || p < container->begin) {
    _invalid_parameter_noinfo();
  }
  ptr += n;
  return *this;
}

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

struct POST_SHADER_PROGRAM {
  char pad[16];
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

// from saga-pc nu2api/nu3d_pc_includes.cpp
// FUNCTION: LEGOBATMAN 0x006f3330
POST_SHADER_PROGRAM_POOL *POST_SHADER_PROGRAM_POOL::ResetPrograms() {
  memset(occupied, 0, sizeof(occupied));
  cursor = 0;
  return this;
}

struct POST_VERTEX_SHADER_CACHE_ENTRY {
  u32 f0;
  u32 f4;
};
struct Unk006f33b0Entry {
  u32 f0;
  u32 f4;
};

// FUNCTION: LEGOBATMAN 0x006f3350
template POST_VERTEX_SHADER_CACHE_ENTRY *
std::_Allocate<POST_VERTEX_SHADER_CACHE_ENTRY>(
    unsigned int, POST_VERTEX_SHADER_CACHE_ENTRY *);

// FUNCTION: LEGOBATMAN 0x006f33b0
template Unk006f33b0Entry *std::_Allocate<Unk006f33b0Entry>(unsigned int,
                                                            Unk006f33b0Entry *);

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

// Empty tag types (as the STL's iterator categories), returned uninitialised.
struct Unk006f3440Cat {};

// FUNCTION: LEGOBATMAN 0x006f3440
Unk006f3440Cat Unk_006f3440(void) {
  Unk006f3440Cat cat;
  return cat;
}

// FUNCTION: LEGOBATMAN 0x006f3450
Unk006f3440Cat Unk_006f3450(void) {
  Unk006f3440Cat cat;
  return cat;
}

// FUNCTION: LEGOBATMAN 0x006f3460
void Unk_006f3460(POST_VERTEX_SHADER_CACHE_ENTRY *first,
                  POST_VERTEX_SHADER_CACHE_ENTRY *last,
                  const POST_VERTEX_SHADER_CACHE_ENTRY *value) {
  for (; first != last; ++first) {
    *first = *value;
  }
}

// FUNCTION: LEGOBATMAN 0x006f3490
i32 Unk_006f3490(i32 a) { return a; }

// FUNCTION: LEGOBATMAN 0x006f34a0
Unk006f3440Cat Unk_006f34a0(void) {
  Unk006f3440Cat cat;
  return cat;
}

// FUNCTION: LEGOBATMAN 0x006f34b0
void Unk_006f34b0(Unk006f33b0Entry *first, Unk006f33b0Entry *last,
                  const Unk006f33b0Entry *value) {
  for (; first != last; ++first) {
    *first = *value;
  }
}

// FUNCTION: LEGOBATMAN 0x006f34e0
i32 Unk_006f34e0(i32 a) { return a; }

// FUNCTION: LEGOBATMAN 0x006f34f0
Unk006f3440Cat Unk_006f34f0(void) {
  Unk006f3440Cat cat;
  return cat;
}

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

typedef struct Unk_006f3570_s {
  i32 value; // 0x0
} Unk_006f3570_t;

// FUNCTION: LEGOBATMAN 0x006f3570
i32 Unk_006f3570(Unk_006f3570_t *p) { return p->value; }

typedef struct Unk_006f3580_s {
  i32 value; // 0x0
} Unk_006f3580_t;

// FUNCTION: LEGOBATMAN 0x006f3580
i32 Unk_006f3580(Unk_006f3580_t *p) { return p->value; }

struct Unk006f3590Pair {
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x006f3590
template void
std::_Construct<Unk006f3590Pair, Unk006f3590Pair>(Unk006f3590Pair *,
                                                  const Unk006f3590Pair &);

// FUNCTION: LEGOBATMAN 0x006f35b0
void Unk_006f35b0(void) {}

struct Unk006f35c0Pair {
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x006f35c0
template void
std::_Construct<Unk006f35c0Pair, Unk006f35c0Pair>(Unk006f35c0Pair *,
                                                  const Unk006f35c0Pair &);

// FUNCTION: LEGOBATMAN 0x006f35e0
void Unk_006f35e0(void) {}

struct Unk006f35f0Pair {
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x006f35f0
template Unk006f35f0Pair *
std::_Copy_backward_opt<Unk006f35f0Pair *, Unk006f35f0Pair *,
                        std::forward_iterator_tag>(
    Unk006f35f0Pair *, Unk006f35f0Pair *, Unk006f35f0Pair *,
    std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);

struct Unk006f3620Pair {
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x006f3620
template Unk006f3620Pair *
std::_Copy_backward_opt<Unk006f3620Pair *, Unk006f3620Pair *,
                        std::forward_iterator_tag>(
    Unk006f3620Pair *, Unk006f3620Pair *, Unk006f3620Pair *,
    std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);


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
    Unk_006e40d0();
    return 0;
  }
  FUN_006e4eb0(tex, width, height, levels, format, 0, usage);
  return tex;
}

// GLOBAL: LEGOBATMAN 0x029f1b38
nueffecttex_s *g_nuInstSurfGeomUnk029f1b38;
// GLOBAL: LEGOBATMAN 0x029f1b3c
nueffecttex_s *g_nuInstSurfGeomUnk029f1b3c;

extern "C" void PCDeviceSetTexture(u32 stage, void *texture);

// GLOBAL: LEGOBATMAN 0x029dd080
Unk006f6a30Pool g_Unk029dd080;
// GLOBAL: LEGOBATMAN 0x029de270
NUMTX g_unk029de270;
// GLOBAL: LEGOBATMAN 0x029de2b0
NUMTX g_unk029de2b0;
// GLOBAL: LEGOBATMAN 0x029de2f0
NUMTX g_unk029de2f0;
// GLOBAL: LEGOBATMAN 0x029de330
f32 g_rndr_f_29de330;
// GLOBAL: LEGOBATMAN 0x029de340
f32 FrameShaderMaterialAnimationTime;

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
      Unk_006e40d0();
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
// GLOBAL: LEGOBATMAN 0x00b105a8
PC_EFFECT_SURFACE *PcSurfaceRegistry[256];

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
extern "C" void PCDeviceCreateVertexDeclaration(const VtxElem *elements,
                                                void **decl);
// GLOBAL: LEGOBATMAN 0x029dcc40
extern void *g_unk029dcc40;
void FUN_006f4b90(void);

void Unk_006ea580(i32 *width, i32 *height);

extern "C" void PCDeviceCreateVertexShader(const u32 *function, void **shader);
extern "C" void PCDeviceCreatePixelShader(const u32 *function, void **shader);
// GLOBAL: LEGOBATMAN 0x008933b0
extern const u32 g_unk008933b0[] = {0xfffe0300, 0x0053fffe, 0x42415443, 0x0000001c, 0x00000117, 0xfffe0300, 0x00000007, 0x0000001c, 0x20000100, 0x00000110, 0x000000a8, 0x00c80002, 0x03220001, 0x000000b4, 0x00000000, 0x000000c4, 0x00c90002, 0x03260001, 0x000000b4, 0x00000000, 0x000000ce, 0x00000002, 0x00020004, 0x000000d8, 0x00000000, 0x000000e8, 0x002d0002, 0x00b60001, 0x000000b4, 0x00000000, 0x000000f6, 0x000c0002, 0x00320003, 0x000000d8, 0x00000000, 0x000000fe, 0x00100002, 0x00420004, 0x000000d8, 0x00000000, 0x00000104, 0x00270002, 0x009e0001, 0x000000b4, 0x00000000, 0x61505356, 0x736d6172, 0xababab00, 0x00030001, 0x00040001, 0x00000001, 0x00000000, 0x61505356, 0x736d6172, 0x69760032, 0x72507765, 0xab006a6f, 0x00030003, 0x00040004, 0x00000001, 0x00000000, 0x735f7376, 0x65657263, 0x7a69536e, 0x73760065, 0x6569765f, 0x6f770077, 0x00646c72, 0x6c726f77, 0x6d614364, 0x00736f50, 0x335f7376, 0x4d00305f, 0x6f726369, 0x74666f73, 0x29522820, 0x534c4820, 0x6853204c, 0x72656461, 0x6d6f4320, 0x656c6970, 0x2e392072, 0x392e3931, 0x312e3934, 0x00343031, 0x05000051, 0xa00f0004, 0xc0400000, 0x41100000, 0xc1100000, 0x40400000, 0x05000051, 0xa00f0005, 0x40c00000, 0xc1400000, 0x00000000, 0x38d1b717, 0x05000051, 0xa00f0006, 0x3f800000, 0x40400000, 0xc0400000, 0x3f000000, 0x05000051, 0xa00f0007, 0x3f800000, 0x40000000, 0x00000000, 0x00000000, 0x0200001f, 0x80000000, 0x900f0000, 0x0200001f, 0x80010000, 0x900f0001, 0x0200001f, 0x80020000, 0x900f0002, 0x0200001f, 0x80030000, 0x900f0003, 0x0200001f, 0x80040000, 0x900f0004, 0x0200001f, 0x80050000, 0x900f0005, 0x0200001f, 0x80000000, 0xe00f0000, 0x0200001f, 0x80000005, 0xe0070001, 0x0200001f, 0x80010005, 0xe00f0002, 0x0200001f, 0x80020005, 0xe0070003, 0x0200001f, 0x80030005, 0xe0070004, 0x0200001f, 0x80040005, 0xe00f0005, 0x0200001f, 0x80050005, 0xe00f0006, 0x0200001f, 0x80060005, 0xe00f0007, 0x03000005, 0x80070000, 0xa0550006, 0x90e40002, 0x03000002, 0x80080000, 0xa0000006, 0x91000000, 0x03000005, 0x80010001, 0x80ff0000, 0x80ff0000, 0x03000005, 0x80020001, 0x80000001, 0x90000000, 0x03000005, 0x80010001, 0x80ff0000, 0x80000001, 0x03000005, 0x80070000, 0x80e40000, 0x80550001, 0x04000004, 0x80070000, 0x90e40001, 0x80000001, 0x80e40000, 0x03000005, 0x80070001, 0xa0550006, 0x90e40003, 0x03000005, 0x80080001, 0x90000000, 0x90000000, 0x03000005, 0x80010002, 0x80ff0000, 0x80ff0001, 0x04000004, 0x80070000, 0x80e40001, 0x80000002, 0x80e40000, 0x03000005, 0x80010001, 0x80ff0001, 0x90000000, 0x03000005, 0x800f0002, 0x80ff0001, 0xa0e40004, 0x04000004, 0x80070001, 0x90e40004, 0x80000001, 0x80e40000, 0x03000002, 0x80070000, 0x81d20001, 0xa0d20027, 0x03000008, 0x80010003, 0x80e40000, 0x80e40000, 0x02000007, 0x80010003, 0x80000003, 0x02000006, 0xe0080006, 0x80000003, 0x03000005, 0x80070000, 0x80e40000, 0x80000003, 0x02000001, 0x80080001, 0xa0000006, 0x03000009, 0x80010003, 0x80e40001, 0xa0e40003, 0x02000006, 0x80010003, 0x80000003, 0x03000009, 0x80020003, 0x80e40001, 0xa0e40000, 0x03000009, 0x80040003, 0x80e40001, 0xa0e40001, 0x03000005, 0x80030003, 0x80000003, 0x80e90003, 0x02000001, 0x80010004, 0x90000000, 0x03000005, 0x80080001, 0x80000004, 0x90ff0004, 0x04000004, 0x80080000, 0x90ff0003, 0x80ff0000, 0x80ff0001, 0x03000005, 0x80080000, 0x80ff0000, 0x90550000, 0x03000008, 0x80080001, 0x90e40005, 0x90e40005, 0x02000007, 0x80080001, 0x80ff0001, 0x03000005, 0x80070004, 0x80ff0001, 0x90d20005, 0x04000012, 0x80070005, 0xa05500c8, 0x80e40004, 0x80e40000, 0x04000004, 0x800f0002, 0x90000000, 0xa0840005, 0x80e40002, 0x03000002, 0x80030000, 0x80e40002, 0xa0e60006, 0x03000005, 0x80070004, 0x80550000, 0x90e40002, 0x04000004, 0x80070000, 0x90e40001, 0x80000000, 0x80e40004, 0x04000004, 0x80070000, 0x90e40003, 0x80aa0002, 0x80e40000, 0x04000004, 0x80070000, 0x90e40004, 0x80ff0002, 0x80e40000, 0x02000024, 0x80070002, 0x80e40000, 0x03000005, 0x80070000, 0x80e40005, 0x80c90002, 0x04000004, 0x80070000, 0x80d20005, 0x80d20002, 0x81e40000, 0x02000024, 0x80070004, 0x80e40000, 0x04000004, 0x80070005, 0x80e40004, 0x81ff0000, 0x80e40001, 0x02000001, 0x80080005, 0xa0000006, 0x03000009, 0x80010000, 0x80e40005, 0xa0e40003, 0x02000006, 0x80010000, 0x80000000, 0x03000009, 0x80020000, 0x80e40005, 0xa0e40000, 0x03000009, 0x80040000, 0x80e40005, 0xa0e40001, 0x04000004, 0x80030000, 0x80e90000, 0x80000000, 0x81e40003, 0x03000005, 0x80030000, 0x80e40000, 0xa0e4002d, 0x03000005, 0x80030000, 0x80e40000, 0xa0ff0006, 0x03000005, 0x80030000, 0x80e40000, 0x80e40000, 0x03000002, 0x80010000, 0x80550000, 0x80000000, 0x02000007, 0x80010000, 0x80000000, 0x02000006, 0x80010000, 0x80000000, 0x0300000b, 0x80010000, 0x80000000, 0xa0ff0005, 0x03000005, 0x80120000, 0x80000000, 0xa00000c9, 0x0300000a, 0x80010000, 0x80000000, 0xa0000006, 0x04000012, 0x80040000, 0x90000000, 0xa0ff00c8, 0xa0aa00c8, 0x03000005, 0xe0080005, 0x80550000, 0x80aa0000, 0x03000008, 0xe0010001, 0x80e40002, 0xa0e4000c, 0x03000008, 0xe0020001, 0x80e40002, 0xa0e4000d, 0x03000008, 0xe0040001, 0x80e40002, 0xa0e4000e, 0x03000008, 0xe0010002, 0x80e40004, 0xa0e4000c, 0x03000008, 0xe0020002, 0x80e40004, 0xa0e4000d, 0x03000008, 0xe0040002, 0x80e40004, 0xa0e4000e, 0x02000006, 0x80010000, 0x80000000, 0x03000002, 0x80020000, 0x81000000, 0xa0000006, 0x04000004, 0x80010000, 0xa05500c8, 0x80550000, 0x80000000, 0x03000005, 0x80010000, 0x80ff0000, 0x80000000, 0x04000004, 0x80070000, 0x80e40004, 0x81000000, 0x80e40001, 0x02000001, 0x80080000, 0xa0000006, 0x03000009, 0xe0010003, 0x80e40000, 0xa0e4000c, 0x03000009, 0xe0020003, 0x80e40000, 0xa0e4000d, 0x03000009, 0xe0040003, 0x80e40000, 0xa0e4000e, 0x03000008, 0xe0010004, 0x90e40005, 0xa0e4000c, 0x03000008, 0xe0020004, 0x90e40005, 0xa0e4000d, 0x03000008, 0xe0040004, 0x90e40005, 0xa0e4000e, 0x03000009, 0x80010001, 0x80e40000, 0xa0e40010, 0x03000009, 0x80040001, 0x80e40000, 0xa0e40012, 0x03000009, 0x80080001, 0x80e40000, 0xa0e40013, 0x03000009, 0x80020001, 0x80e40000, 0xa0e40011, 0x03000009, 0x80010000, 0x80e40001, 0xa0e40000, 0x03000009, 0x80020000, 0x80e40001, 0xa0e40001, 0x03000009, 0x80040000, 0x80e40001, 0xa0e40002, 0x03000009, 0x80080000, 0x80e40001, 0xa0e40003, 0x02000001, 0xe0080002, 0x80550001, 0x02000001, 0xe00f0000, 0x80e40000, 0x02000001, 0xe00f0007, 0x80e40000, 0x04000004, 0xe0070005, 0x90c40000, 0xa0e40007, 0xa0ca0007, 0x02000001, 0xe0010006, 0x90ff0001, 0x02000001, 0xe0020006, 0x90ff0002, 0x02000001, 0xe0040006, 0x90ff0003, 0x0000ffff};
// GLOBAL: LEGOBATMAN 0x00894a68
extern const u32 g_unk00894a68[] = {0xffff0300, 0x0139fffe, 0x42415443, 0x0000001c, 0x000004ad, 0xffff0300, 0x0000001f, 0x0000001c, 0x20000100, 0x000004a6, 0x00000288, 0x00d30002, 0x034e0001, 0x00000294, 0x00000000, 0x000002a4, 0x00d40002, 0x03520001, 0x00000294, 0x00000000, 0x000002ae, 0x00d50002, 0x03560001, 0x00000294, 0x00000000, 0x000002b8, 0x00da0002, 0x036a0001, 0x00000294, 0x00000000, 0x000002c8, 0x00000003, 0x00020001, 0x000002d8, 0x00000000, 0x000002e8, 0x00050003, 0x00160001, 0x000002d8, 0x00000000, 0x000002f5, 0x00060003, 0x001a0001, 0x00000304, 0x00000000, 0x00000314, 0x00d60002, 0x035a0003, 0x0000031c, 0x00000000, 0x0000032c, 0x00310002, 0x00c60001, 0x00000294, 0x00000000, 0x00000341, 0x002d0002, 0x00b60001, 0x00000294, 0x00000000, 0x0000034f, 0x00cc0002, 0x03320001, 0x00000364, 0x00000000, 0x00000374, 0x00ca0002, 0x032a0001, 0x00000364, 0x00000000, 0x00000380, 0x00ce0002, 0x033a0001, 0x00000364, 0x00000000, 0x00000395, 0x00cd0002, 0x03360001, 0x00000364, 0x00000000, 0x000003a7, 0x00cb0002, 0x032e0001, 0x00000364, 0x00000000, 0x000003b2, 0x001d0002, 0x00760001, 0x00000294, 0x00000000, 0x000003be, 0x001e0002, 0x007a0001, 0x00000294, 0x00000000, 0x000003ca, 0x001f0002, 0x007e0001, 0x00000294, 0x00000000, 0x000003d6, 0x00200002, 0x00820001, 0x00000294, 0x00000000, 0x000003e5, 0x00210002, 0x00860001, 0x00000294, 0x00000000, 0x000003f4, 0x00220002, 0x008a0001, 0x00000294, 0x00000000, 0x00000403, 0x001c0002, 0x00720001, 0x00000294, 0x00000000, 0x00000415, 0x00510002, 0x01460001, 0x00000294, 0x00000000, 0x00000425, 0x00520002, 0x014a0001, 0x00000294, 0x00000000, 0x00000435, 0x00530002, 0x014e0001, 0x00000294, 0x00000000, 0x00000445, 0x00540002, 0x01520001, 0x00000294, 0x00000000, 0x00000458, 0x00550002, 0x01560001, 0x00000294, 0x00000000, 0x0000046b, 0x00560002, 0x015a0001, 0x00000294, 0x00000000, 0x0000047e, 0x00020003, 0x000a0001, 0x000002d8, 0x00000000, 0x0000048b, 0x00040003, 0x00120001, 0x000002d8, 0x00000000, 0x00000499, 0x00030003, 0x000e0001, 0x000002d8, 0x00000000, 0x61505350, 0x736d6172, 0xababab00, 0x00030001, 0x00040001, 0x00000001, 0x00000000, 0x61505350, 0x736d6172, 0x53500032, 0x61726150, 0x0033736d, 0x65525350, 0x63656c66, 0x72615074, 0x00736d61, 0x65736162, 0x6669645f, 0x65745f66, 0xabab0078, 0x000c0004, 0x00010001, 0x00000001, 0x00000000, 0x74706564, 0x75625f68, 0x72656666, 0x66696400, 0x766e6566, 0x7865745f, 0xababab00, 0x000e0004, 0x00010001, 0x00000001, 0x00000000, 0x4d766e65, 0xab007874, 0x00030003, 0x00040004, 0x00000001, 0x00000000, 0x705f7366, 0x656a6f72, 0x6f697463, 0x61705f6e, 0x736d6172, 0x5f736600, 0x65726373, 0x69536e65, 0x6b00657a, 0x65736142, 0x69626d41, 0x43746e65, 0x756f6c6f, 0xabab0072, 0x00030001, 0x00030001, 0x00000001, 0x00000000, 0x7361426b, 0x6c6f4365, 0x0072756f, 0x706e496b, 0x70537475, 0x6c756365, 0x6f437261, 0x72756f6c, 0x69546b00, 0x626d4170, 0x746e6569, 0x6f6c6f43, 0x6b007275, 0x43706954, 0x756f6c6f, 0x696c0072, 0x43746867, 0x726f6c6f, 0x696c0030, 0x43746867, 0x726f6c6f, 0x696c0031, 0x43746867, 0x726f6c6f, 0x696c0032, 0x50746867, 0x7469736f, 0x306e6f69, 0x67696c00, 0x6f507468, 0x69746973, 0x00316e6f, 0x6867696c, 0x736f5074, 0x6f697469, 0x7300326e, 0x656e6563, 0x69626d41, 0x43746e65, 0x726f6c6f, 0x65707300, 0x67694c63, 0x6f437468, 0x30726f6c, 0x65707300, 0x67694c63, 0x6f437468, 0x31726f6c, 0x65707300, 0x67694c63, 0x6f437468, 0x32726f6c, 0x65707300, 0x67694c63, 0x6f507468, 0x69746973, 0x00306e6f, 0x63657073, 0x6867694c, 0x736f5074, 0x6f697469, 0x7300316e, 0x4c636570, 0x74686769, 0x69736f50, 0x6e6f6974, 0x70730032, 0x6c756365, 0x745f7261, 0x73007865, 0x5f667275, 0x63657073, 0x7865745f, 0x70697400, 0x6669645f, 0x65745f66, 0x73700078, 0x305f335f, 0x63694d00, 0x6f736f72, 0x28207466, 0x48202952, 0x204c534c, 0x64616853, 0x43207265, 0x69706d6f, 0x2072656c, 0x39312e39, 0x3934392e, 0x3031312e, 0xabab0034, 0x05000051, 0xa00f0000, 0x3f000000, 0x3f800000, 0x447a0000, 0x3a83126f, 0x05000051, 0xa00f0001, 0x00000000, 0x3f800000, 0x3e99999a, 0xbf800000, 0x05000051, 0xa00f0002, 0x3f000000, 0xbf800000, 0x3f800000, 0x00000000, 0x0200001f, 0x80000005, 0x90070000, 0x0200001f, 0x80010005, 0x90080001, 0x0200001f, 0x80020005, 0x90070002, 0x0200001f, 0x80030005, 0x90070003, 0x0200001f, 0x80040005, 0x900b0004, 0x0200001f, 0x80050005, 0x90030005, 0x0200001f, 0x80060005, 0x900f0006, 0x0200001f, 0x90000000, 0xa00f0800, 0x0200001f, 0x90000000, 0xa00f0802, 0x0200001f, 0x90000000, 0xa00f0803, 0x0200001f, 0x90000000, 0xa00f0804, 0x0200001f, 0x90000000, 0xa00f0805, 0x0200001f, 0x98000000, 0xa00f0806, 0x02000006, 0x80010000, 0x90ff0006, 0x03000005, 0x80070000, 0x80000000, 0x90e40006, 0x03000005, 0x80070001, 0x80e40000, 0xa0d00000, 0x02000001, 0x800f0002, 0xa0e40000, 0x04000004, 0x80010000, 0x80aa0000, 0xa1ff0031, 0x80550002, 0x02000001, 0x80080001, 0x81550001, 0x03000002, 0x80060000, 0x80f00001, 0xa0000000, 0x02000001, 0x800f0803, 0x80aa0001, 0x04000004, 0x80060000, 0xa0f8002d, 0x80000002, 0x80e40000, 0x03000042, 0x800f0001, 0x80e90000, 0xa0e40805, 0x04000004, 0x80060000, 0x80000001, 0x80aa0002, 0xa0d000d5, 0x02000006, 0x80010000, 0x80000000, 0x04000004, 0x80010001, 0xa0000031, 0x80000000, 0x81550000, 0x04000004, 0x800e0001, 0xa0000031, 0x81000000, 0x80aa0000, 0x04000004, 0x800f0000, 0x80e40001, 0xa0fe00d5, 0x80ff0002, 0x0300000a, 0x80010001, 0x80ff0000, 0x80000000, 0x01000041, 0x800f0000, 0x02000024, 0x80070000, 0x90e40000, 0x03000008, 0x80020001, 0x80e40000, 0xa0e40020, 0x03000008, 0x80040001, 0x80e40000, 0xa0e40021, 0x03000008, 0x80080001, 0x80e40000, 0xa0e40022, 0x04000004, 0x800e0001, 0x80e40001, 0x81e40001, 0xa0550000, 0x02000007, 0x80080000, 0x80550001, 0x02000006, 0x80110002, 0x80ff0000, 0x02000007, 0x80080000, 0x80aa0001, 0x02000007, 0x80020001, 0x80ff0001, 0x02000006, 0x80120002, 0x80ff0000, 0x02000006, 0x80140002, 0x80550001, 0x02000001, 0x80040001, 0xa0aa0001, 0x03000005, 0x80080000, 0x80aa0001, 0xa00000d4, 0x02000024, 0x80070003, 0x90e40003, 0x03000008, 0x80020001, 0x80e40003, 0xa0e40020, 0x03000008, 0x80040001, 0x80e40003, 0xa0e40021, 0x03000008, 0x80080001, 0x80e40003, 0xa0e40022, 0x04000004, 0x80170004, 0x80f90001, 0x80ff0000, 0xa0550000, 0x0300000b, 0x80070005, 0x80f90001, 0xa0000001, 0x03000005, 0x800e0001, 0x80900002, 0x80900004, 0x03000005, 0x80070002, 0x80aa0001, 0xa0e4001e, 0x04000004, 0x80070002, 0xa0e4001d, 0x80550001, 0x80e40002, 0x04000004, 0x800e0001, 0xa090001f, 0x80ff0001, 0x80900002, 0x03000005, 0x80070002, 0x80550003, 0xa0e400d7, 0x04000004, 0x80070002, 0xa0e400d6, 0x80000003, 0x80e40002, 0x04000004, 0x80070002, 0xa0e400d8, 0x80aa0003, 0x80e40002, 0x03000042, 0x800f0002, 0x80e40002, 0xa0e40806, 0x04000004, 0x800e0001, 0x80900002, 0xa05500d4, 0x80e40001, 0x02000001, 0x80070002, 0xa0e400ca, 0x03000002, 0x80070002, 0x81e40002, 0xa0e400cb, 0x04000004, 0x80070002, 0x90000004, 0x80e40002, 0xa0e400ca, 0x04000004, 0x800f0004, 0x90040005, 0xa00d0001, 0xa0040001, 0x0300005f, 0x800f0006, 0x80e40004, 0xa0e40800, 0x0300005f, 0x800f0007, 0x80e40004, 0xa0e40803, 0x0300005f, 0x800f0004, 0x80e40004, 0xa0e40804, 0x04000012, 0x80070008, 0x90000004, 0x80e40007, 0x80e40006, 0x03000005, 0x80070002, 0x80e40002, 0x80e40008, 0x02000024, 0x80070006, 0x90e40002, 0x03000008, 0x80080000, 0x80e40006, 0x80e40003, 0x03000002, 0x80080002, 0x80ff0000, 0x80ff0000, 0x03000002, 0x80080000, 0x8cff0000, 0xa0550000, 0x04000004, 0x80070007, 0x80e40003, 0x81ff0002, 0x80e40006, 0x03000008, 0x80080002, 0x80e40006, 0x80e40000, 0x04000004, 0x80030003, 0x80e40003, 0xa0000000, 0xa0000000, 0x03000005, 0x80070006, 0x80550007, 0xa0e400d7, 0x04000004, 0x80070006, 0xa0e400d6, 0x80000007, 0x80e40006, 0x04000004, 0x80070006, 0xa0e400d8, 0x80aa0007, 0x80e40006, 0x03000042, 0x800f0006, 0x80e40006, 0xa0e40806, 0x03000005, 0x80070006, 0x80e40006, 0xa0aa00d4, 0x03000020, 0x80080003, 0x80ff0000, 0xa0ff00d4, 0x03000005, 0x80070006, 0x80e40006, 0x80ff0003, 0x04000004, 0x800e0001, 0x80900002, 0x80e40001, 0x80900006, 0x03000008, 0x80010006, 0x80e40000, 0xa0e40054, 0x03000008, 0x80020006, 0x80e40000, 0xa0e40055, 0x03000008, 0x80040006, 0x80e40000, 0xa0e40056, 0x03000005, 0x80070000, 0x80ff0002, 0x80e40006, 0x04000004, 0x80070006, 0x80e40006, 0x81e40006, 0xa0550000, 0x04000004, 0x80080000, 0x80ff0002, 0x81ff0002, 0xa0550000, 0x02000007, 0x80080002, 0x80000006, 0x02000006, 0x80110007, 0x80ff0002, 0x02000007, 0x80080002, 0x80550006, 0x02000007, 0x80080003, 0x80aa0006, 0x02000006, 0x80120007, 0x80ff0002, 0x02000006, 0x80140007, 0x80ff0003, 0x02000007, 0x80080000, 0x80ff0000, 0x02000006, 0x80080000, 0x80ff0000, 0x04000004, 0x80070000, 0x80e40007, 0x80ff0000, 0x80e40000, 0x0300000b, 0x80070006, 0x80e40000, 0xa0000001, 0x0200000f, 0x80010000, 0x80000006, 0x0200000f, 0x80020000, 0x80550006, 0x0200000f, 0x80040000, 0x80aa0006, 0x03000005, 0x80070000, 0x80e40000, 0xa00000d3, 0x0200000e, 0x80010006, 0x80000000, 0x0200000e, 0x80020006, 0x80550000, 0x0200000e, 0x80040006, 0x80aa0000, 0x03000005, 0x80070000, 0x80e40005, 0x80e40006, 0x03000005, 0x80070005, 0x80550000, 0xa0e40052, 0x04000004, 0x800b0000, 0xa0a40051, 0x80000000, 0x80a40005, 0x04000004, 0x80070000, 0xa0e40053, 0x80aa0000, 0x80f40000, 0x04000004, 0x80030005, 0x90e10004, 0xa0e40002, 0xa0e80002, 0x03000042, 0x800f0005, 0x80e40005, 0xa0e40802, 0x03000005, 0x80070005, 0x80e40005, 0xa0e400ce, 0x03000005, 0x80070004, 0x80e40004, 0x80e40005, 0x04000004, 0x80070000, 0x80e40004, 0x80e40000, 0x80f90001, 0x02000001, 0x80070004, 0xa0e400cc, 0x03000002, 0x800e0001, 0x81900004, 0xa09000cd, 0x04000004, 0x800e0001, 0x90000004, 0x80e40001, 0xa09000cc, 0x03000005, 0x800e0001, 0x80900008, 0x80e40001, 0x04000004, 0x80070000, 0x80f90001, 0xa0e4001c, 0x80e40000, 0x03000002, 0x80080000, 0xa00000da, 0x90ff0001, 0x02000006, 0x80020001, 0xa00000da, 0x03000005, 0x80180000, 0x80ff0000, 0x80550001, 0x03000020, 0x80020001, 0x80ff0000, 0xa05500da, 0x03000005, 0x80080000, 0x80550001, 0xa0aa00da, 0x04000058, 0x80020001, 0x90ff0001, 0xa0550001, 0xa0000001, 0x0300000b, 0x80080002, 0x80550001, 0x80ff0000, 0x03000005, 0x80070000, 0x80e40000, 0x80ff0002, 0x0300000a, 0x80080002, 0x80000001, 0xa0550000, 0x02000023, 0x80110001, 0x90550004, 0x03000020, 0x80080003, 0x80000001, 0xa05500d3, 0x03000002, 0x80010001, 0x81ff0003, 0xa0550000, 0x03000005, 0x80110001, 0x80000001, 0x90ff0004, 0x03000005, 0x80080000, 0x80ff0002, 0x80000001, 0x03000002, 0x80010001, 0x81ff0002, 0xa0ff0000, 0x04000058, 0x800f0800, 0x80000001, 0xa0150001, 0x80e40000, 0x02000001, 0x80040003, 0xa0550000, 0x04000058, 0x800b0801, 0x80000001, 0xa0600001, 0x80a40003, 0x04000058, 0x80070802, 0x80000001, 0xa0000001, 0x80e40002, 0x04000058, 0x80010000, 0x80000001, 0xa0000001, 0xa0550001, 0x02000001, 0x80040801, 0x80000000, 0x02000001, 0x80080802, 0x80000000, 0x0000ffff};
// GLOBAL: LEGOBATMAN 0x00893be0
extern const u32 g_unk00893be0[] = {0xffff0300, 0x0141fffe, 0x42415443, 0x0000001c, 0x000004cc, 0xffff0300, 0x00000020, 0x0000001c, 0x20000100, 0x000004c5, 0x0000029c, 0x00d30002, 0x034e0001, 0x000002a8, 0x00000000, 0x000002b8, 0x00d40002, 0x03520001, 0x000002a8, 0x00000000, 0x000002c2, 0x00d50002, 0x03560001, 0x000002a8, 0x00000000, 0x000002cc, 0x00da0002, 0x036a0001, 0x000002a8, 0x00000000, 0x000002dc, 0x00050003, 0x00160001, 0x000002ec, 0x00000000, 0x000002fc, 0x00060003, 0x001a0001, 0x00000308, 0x00000000, 0x00000318, 0x00000003, 0x00020001, 0x000002ec, 0x00000000, 0x00000324, 0x00d60002, 0x035a0003, 0x0000032c, 0x00000000, 0x0000033c, 0x00310002, 0x00c60001, 0x000002a8, 0x00000000, 0x00000351, 0x002d0002, 0x00b60001, 0x000002a8, 0x00000000, 0x0000035f, 0x00cc0002, 0x03320001, 0x00000374, 0x00000000, 0x00000384, 0x00ca0002, 0x032a0001, 0x00000374, 0x00000000, 0x00000390, 0x00ce0002, 0x033a0001, 0x00000374, 0x00000000, 0x000003a5, 0x00cd0002, 0x03360001, 0x00000374, 0x00000000, 0x000003b7, 0x00cb0002, 0x032e0001, 0x00000374, 0x00000000, 0x000003c2, 0x001d0002, 0x00760001, 0x000002a8, 0x00000000, 0x000003ce, 0x001e0002, 0x007a0001, 0x000002a8, 0x00000000, 0x000003da, 0x001f0002, 0x007e0001, 0x000002a8, 0x00000000, 0x000003e6, 0x00200002, 0x00820001, 0x000002a8, 0x00000000, 0x000003f5, 0x00210002, 0x00860001, 0x000002a8, 0x00000000, 0x00000404, 0x00220002, 0x008a0001, 0x000002a8, 0x00000000, 0x00000413, 0x00010003, 0x00060001, 0x000002ec, 0x00000000, 0x00000421, 0x001c0002, 0x00720001, 0x000002a8, 0x00000000, 0x00000433, 0x00510002, 0x01460001, 0x000002a8, 0x00000000, 0x00000443, 0x00520002, 0x014a0001, 0x000002a8, 0x00000000, 0x00000453, 0x00530002, 0x014e0001, 0x000002a8, 0x00000000, 0x00000463, 0x00540002, 0x01520001, 0x000002a8, 0x00000000, 0x00000476, 0x00550002, 0x01560001, 0x000002a8, 0x00000000, 0x00000489, 0x00560002, 0x015a0001, 0x000002a8, 0x00000000, 0x0000049c, 0x00020003, 0x000a0001, 0x000002ec, 0x00000000, 0x000004a9, 0x00030003, 0x000e0001, 0x000002ec, 0x00000000, 0x000004b7, 0x00040003, 0x00120001, 0x000002ec, 0x00000000, 0x61505350, 0x736d6172, 0xababab00, 0x00030001, 0x00040001, 0x00000001, 0x00000000, 0x61505350, 0x736d6172, 0x53500032, 0x61726150, 0x0033736d, 0x65525350, 0x63656c66, 0x72615074, 0x00736d61, 0x74706564, 0x75625f68, 0x72656666, 0xababab00, 0x000c0004, 0x00010001, 0x00000001, 0x00000000, 0x66666964, 0x5f766e65, 0x00786574, 0x000e0004, 0x00010001, 0x00000001, 0x00000000, 0x66666964, 0x5f657375, 0x00786574, 0x4d766e65, 0xab007874, 0x00030003, 0x00040004, 0x00000001, 0x00000000, 0x705f7366, 0x656a6f72, 0x6f697463, 0x61705f6e, 0x736d6172, 0x5f736600, 0x65726373, 0x69536e65, 0x6b00657a, 0x65736142, 0x69626d41, 0x43746e65, 0x756f6c6f, 0xabab0072, 0x00030001, 0x00030001, 0x00000001, 0x00000000, 0x7361426b, 0x6c6f4365, 0x0072756f, 0x706e496b, 0x70537475, 0x6c756365, 0x6f437261, 0x72756f6c, 0x69546b00, 0x626d4170, 0x746e6569, 0x6f6c6f43, 0x6b007275, 0x43706954, 0x756f6c6f, 0x696c0072, 0x43746867, 0x726f6c6f, 0x696c0030, 0x43746867, 0x726f6c6f, 0x696c0031, 0x43746867, 0x726f6c6f, 0x696c0032, 0x50746867, 0x7469736f, 0x306e6f69, 0x67696c00, 0x6f507468, 0x69746973, 0x00316e6f, 0x6867696c, 0x736f5074, 0x6f697469, 0x6e00326e, 0x616d726f, 0x70616d6c, 0x7865745f, 0x65637300, 0x6d41656e, 0x6e656962, 0x6c6f4374, 0x7300726f, 0x4c636570, 0x74686769, 0x6f6c6f43, 0x73003072, 0x4c636570, 0x74686769, 0x6f6c6f43, 0x73003172, 0x4c636570, 0x74686769, 0x6f6c6f43, 0x73003272, 0x4c636570, 0x74686769, 0x69736f50, 0x6e6f6974, 0x70730030, 0x694c6365, 0x50746867, 0x7469736f, 0x316e6f69, 0x65707300, 0x67694c63, 0x6f507468, 0x69746973, 0x00326e6f, 0x63657073, 0x72616c75, 0x7865745f, 0x72757300, 0x69645f66, 0x745f6666, 0x73007865, 0x5f667275, 0x63657073, 0x7865745f, 0x5f737000, 0x00305f33, 0x7263694d, 0x666f736f, 0x52282074, 0x4c482029, 0x53204c53, 0x65646168, 0x6f432072, 0x6c69706d, 0x39207265, 0x2e39312e, 0x2e393439, 0x34303131, 0xababab00, 0x05000051, 0xa00f0000, 0x3f000000, 0x3f800000, 0x447a0000, 0x3a83126f, 0x05000051, 0xa00f0001, 0x00000000, 0x3f800000, 0x3e99999a, 0xbf800000, 0x05000051, 0xa00f0002, 0x3f000000, 0xbf800000, 0x3f800000, 0xbb800000, 0x0200001f, 0x80000005, 0x90070000, 0x0200001f, 0x80010005, 0x900f0001, 0x0200001f, 0x80020005, 0x90070002, 0x0200001f, 0x80030005, 0x90070003, 0x0200001f, 0x80040005, 0x90030004, 0x0200001f, 0x80050005, 0x90030005, 0x0200001f, 0x80060005, 0x900f0006, 0x0200001f, 0x90000000, 0xa00f0800, 0x0200001f, 0x90000000, 0xa00f0801, 0x0200001f, 0x90000000, 0xa00f0802, 0x0200001f, 0x90000000, 0xa00f0803, 0x0200001f, 0x90000000, 0xa00f0804, 0x0200001f, 0x90000000, 0xa00f0805, 0x0200001f, 0x98000000, 0xa00f0806, 0x02000006, 0x80010000, 0x90ff0006, 0x03000005, 0x80070000, 0x80000000, 0x90e40006, 0x03000005, 0x80070001, 0x80e40000, 0xa0d00000, 0x02000001, 0x800f0002, 0xa0e40000, 0x04000004, 0x80010000, 0x80aa0000, 0xa1ff0031, 0x80550002, 0x02000001, 0x80080001, 0x81550001, 0x03000002, 0x80060000, 0x80f00001, 0xa0000000, 0x02000001, 0x800f0803, 0x80aa0001, 0x04000004, 0x80060000, 0xa0f8002d, 0x80000002, 0x80e40000, 0x03000042, 0x800f0001, 0x80e90000, 0xa0e40805, 0x04000004, 0x80060000, 0x80000001, 0x80aa0002, 0xa0d000d5, 0x02000006, 0x80010000, 0x80000000, 0x04000004, 0x80010001, 0xa0000031, 0x80000000, 0x81550000, 0x04000004, 0x800e0001, 0xa0000031, 0x81000000, 0x80aa0000, 0x04000004, 0x800f0000, 0x80e40001, 0xa0fe00d5, 0x80ff0002, 0x0300000a, 0x80010001, 0x80ff0000, 0x80000000, 0x01000041, 0x800f0000, 0x0300000a, 0x80010000, 0x80000001, 0xa0550000, 0x03000002, 0x80020000, 0x81000000, 0xa0ff0000, 0x04000058, 0x80040000, 0x80550000, 0xa0000001, 0xa0550001, 0x04000004, 0x800f0001, 0x90040005, 0xa00d0001, 0xa0040001, 0x0300005f, 0x800f0002, 0x80e40001, 0xa0e40803, 0x0300005f, 0x800f0001, 0x80e40001, 0xa0e40804, 0x03000002, 0x80080000, 0x80ff0002, 0xa0ff0002, 0x03000005, 0x800f0003, 0x80aa0000, 0x80ff0000, 0x01000041, 0x800f0003, 0x02000024, 0x80070003, 0x90e40000, 0x04000004, 0x80030004, 0x90e10004, 0xa0e40002, 0xa0e80002, 0x03000042, 0x800f0005, 0x80e40004, 0xa0e40801, 0x03000002, 0x80080000, 0x80000005, 0xa1000000, 0x03000002, 0x80080000, 0x80ff0000, 0x80ff0000, 0x03000002, 0x80080001, 0x8cff0000, 0xa0550000, 0x02000007, 0x80080001, 0x80ff0001, 0x02000006, 0x80080001, 0x80ff0001, 0x02000024, 0x80070005, 0x90e40001, 0x03000005, 0x80070005, 0x80ff0000, 0x80e40005, 0x04000004, 0x80070003, 0x80e40003, 0x80ff0001, 0x80e40005, 0x02000024, 0x80070005, 0x80e40003, 0x03000008, 0x80010003, 0x80e40005, 0xa0e40020, 0x03000008, 0x80020003, 0x80e40005, 0xa0e40021, 0x03000008, 0x80040003, 0x80e40005, 0xa0e40022, 0x04000004, 0x80070003, 0x80e40003, 0x81e40003, 0xa0550000, 0x02000007, 0x80080000, 0x80000003, 0x02000006, 0x80110006, 0x80ff0000, 0x02000007, 0x80080000, 0x80550003, 0x02000007, 0x80080001, 0x80aa0003, 0x02000006, 0x80120006, 0x80ff0000, 0x02000006, 0x80140006, 0x80ff0001, 0x02000001, 0x80040003, 0xa0aa0001, 0x03000005, 0x80080000, 0x80aa0003, 0xa00000d4, 0x02000024, 0x80070003, 0x90e40003, 0x03000008, 0x80010007, 0x80e40003, 0xa0e40020, 0x03000008, 0x80020007, 0x80e40003, 0xa0e40021, 0x03000008, 0x80040007, 0x80e40003, 0xa0e40022, 0x04000004, 0x80170008, 0x80e40007, 0x80ff0000, 0xa0550000, 0x0300000b, 0x80070009, 0x80e40007, 0xa0000001, 0x03000005, 0x80070006, 0x80e40006, 0x80e40008, 0x03000005, 0x80070007, 0x80550006, 0xa0e4001e, 0x04000004, 0x800b0006, 0xa0a4001d, 0x80000006, 0x80a40007, 0x04000004, 0x80070006, 0xa0e4001f, 0x80aa0006, 0x80f40006, 0x03000005, 0x80070007, 0x80550003, 0xa0e400d7, 0x04000004, 0x80070007, 0xa0e400d6, 0x80000003, 0x80e40007, 0x04000004, 0x80070007, 0xa0e400d8, 0x80aa0003, 0x80e40007, 0x03000042, 0x800f0007, 0x80e40007, 0xa0e40806, 0x04000004, 0x80070006, 0x80e40007, 0xa05500d4, 0x80e40006, 0x03000042, 0x800f0007, 0x80e40004, 0xa0e40800, 0x03000042, 0x800f0004, 0x80e40004, 0xa0e40802, 0x03000005, 0x800f0002, 0x80e40002, 0x80e40007, 0x02000001, 0x80070007, 0xa0e400ca, 0x03000002, 0x80070007, 0x81e40007, 0xa0e400cb, 0x04000004, 0x80070007, 0x90000004, 0x80e40007, 0xa0e400ca, 0x02000001, 0x80080007, 0xa0550000, 0x03000005, 0x800f0007, 0x80930002, 0x80930007, 0x02000024, 0x80070008, 0x90e40002, 0x03000008, 0x80080000, 0x80e40008, 0x80e40003, 0x03000002, 0x80080001, 0x80ff0000, 0x80ff0000, 0x03000002, 0x80080000, 0x8cff0000, 0xa0550000, 0x04000004, 0x8007000a, 0x80e40003, 0x81ff0001, 0x80e40008, 0x03000008, 0x80080001, 0x80e40008, 0x80e40005, 0x04000004, 0x80030003, 0x80e40003, 0xa0000000, 0xa0000000, 0x03000005, 0x80070008, 0x8055000a, 0xa0e400d7, 0x04000004, 0x80070008, 0xa0e400d6, 0x8000000a, 0x80e40008, 0x04000004, 0x80070008, 0xa0e400d8, 0x80aa000a, 0x80e40008, 0x03000042, 0x800f0008, 0x80e40008, 0xa0e40806, 0x03000005, 0x80070008, 0x80e40008, 0xa0aa00d4, 0x03000020, 0x80080002, 0x80ff0000, 0xa0ff00d4, 0x03000005, 0x80070008, 0x80e40008, 0x80ff0002, 0x04000004, 0x80070006, 0x80f90007, 0x80e40006, 0x80e40008, 0x03000005, 0x80070001, 0x80e40001, 0x80e40004, 0x03000005, 0x80070001, 0x80e40001, 0xa0e400ce, 0x03000008, 0x80010004, 0x80e40005, 0xa0e40054, 0x03000008, 0x80020004, 0x80e40005, 0xa0e40055, 0x03000008, 0x80040004, 0x80e40005, 0xa0e40056, 0x03000005, 0x80070005, 0x80ff0001, 0x80e40004, 0x04000004, 0x80070004, 0x80e40004, 0x81e40004, 0xa0550000, 0x04000004, 0x80080000, 0x80ff0001, 0x81ff0001, 0xa0550000, 0x02000007, 0x80080001, 0x80000004, 0x02000006, 0x80110008, 0x80ff0001, 0x02000007, 0x80080001, 0x80550004, 0x02000007, 0x80080002, 0x80aa0004, 0x02000006, 0x80120008, 0x80ff0001, 0x02000006, 0x80140008, 0x80ff0002, 0x02000007, 0x80080000, 0x80ff0000, 0x02000006, 0x80080000, 0x80ff0000, 0x04000004, 0x80070004, 0x80e40008, 0x80ff0000, 0x80e40005, 0x0300000b, 0x80070005, 0x80e40004, 0xa0000001, 0x0200000f, 0x80010004, 0x80000005, 0x0200000f, 0x80020004, 0x80550005, 0x0200000f, 0x80040004, 0x80aa0005, 0x03000005, 0x80070004, 0x80e40004, 0xa00000d3, 0x0200000e, 0x80010005, 0x80000004, 0x0200000e, 0x80020005, 0x80550004, 0x0200000e, 0x80040005, 0x80aa0004, 0x03000005, 0x80070004, 0x80e40009, 0x80e40005, 0x03000005, 0x80070005, 0x80550004, 0xa0e40052, 0x04000004, 0x800b0004, 0xa0a40051, 0x80000004, 0x80a40005, 0x04000004, 0x80070004, 0xa0e40053, 0x80aa0004, 0x80f40004, 0x04000004, 0x80070001, 0x80e40001, 0x80e40004, 0x80e40006, 0x02000001, 0x80070004, 0xa0e400cc, 0x03000002, 0x80070004, 0x81e40004, 0xa0e400cd, 0x04000004, 0x80070004, 0x90000004, 0x80e40004, 0xa0e400cc, 0x03000005, 0x80070002, 0x80e40002, 0x80e40004, 0x04000004, 0x80070001, 0x80e40002, 0xa0e4001c, 0x80e40001, 0x03000002, 0x80080000, 0xa00000da, 0x90ff0001, 0x02000006, 0x80080001, 0xa00000da, 0x03000005, 0x80180000, 0x80ff0000, 0x80ff0001, 0x03000020, 0x80080001, 0x80ff0000, 0xa05500da, 0x03000005, 0x80080000, 0x80ff0001, 0xa0aa00da, 0x04000058, 0x80080001, 0x90ff0001, 0xa0550001, 0xa0000001, 0x0300000b, 0x80010002, 0x80ff0001, 0x80ff0000, 0x03000005, 0x80070001, 0x80e40001, 0x80000002, 0x02000001, 0x80110007, 0x80000007, 0x04000058, 0x80070802, 0x80550000, 0xa0000001, 0x80f90007, 0x03000005, 0x80080001, 0x80000000, 0x80000007, 0x04000058, 0x800f0800, 0x80550000, 0xa0150001, 0x80e40001, 0x02000001, 0x80040003, 0xa0550000, 0x04000058, 0x800b0801, 0x80550000, 0xa0600001, 0x80a40003, 0x02000001, 0x80040801, 0x80aa0000, 0x02000001, 0x80080802, 0x80aa0000, 0x0000ffff};
// GLOBAL: LEGOBATMAN 0x00895a20
extern const u32 g_unk00895a20[] = {0xffff0300, 0x0025fffe, 0x42415443, 0x0000001c, 0x0000005f, 0xffff0300, 0x00000001, 0x0000001c, 0x20000100, 0x00000058, 0x00000030, 0x00310002, 0x00c60001, 0x00000048, 0x00000000, 0x705f7366, 0x656a6f72, 0x6f697463, 0x61705f6e, 0x736d6172, 0xababab00, 0x00030001, 0x00040001, 0x00000001, 0x00000000, 0x335f7370, 0x4d00305f, 0x6f726369, 0x74666f73, 0x29522820, 0x534c4820, 0x6853204c, 0x72656461, 0x6d6f4320, 0x656c6970, 0x2e392072, 0x392e3931, 0x312e3934, 0x00343031, 0x05000051, 0xa00f0000, 0x3f800000, 0x3a83126f, 0x00000000, 0x00000000, 0x0200001f, 0x80060005, 0x900c0000, 0x02000006, 0x80010000, 0x90ff0000, 0x03000005, 0x80010000, 0x80000000, 0x90aa0000, 0x02000001, 0x80010001, 0xa0000000, 0x04000004, 0x80010000, 0x80000000, 0xa1ff0031, 0x80000001, 0x02000006, 0x80010000, 0x80000000, 0x03000005, 0x80010000, 0x80000000, 0xa0000031, 0x03000005, 0x800f0800, 0x80000000, 0xa0550000, 0x02000001, 0x800f0801, 0xa0aa0000, 0x02000001, 0x800f0802, 0xa0aa0000, 0x02000001, 0x800f0803, 0xa0aa0000, 0x0000ffff};
// GLOBAL: LEGOBATMAN 0x00895830
extern const u32 g_unk00895830[] = {0xffff0300, 0x0031fffe, 0x42415443, 0x0000001c, 0x0000008f, 0xffff0300, 0x00000002, 0x0000001c, 0x20000100, 0x00000088, 0x00000044, 0x00000003, 0x00020001, 0x00000050, 0x00000000, 0x00000060, 0x00310002, 0x00c60001, 0x00000078, 0x00000000, 0x66666964, 0x5f657375, 0x00786574, 0x000c0004, 0x00010001, 0x00000001, 0x00000000, 0x705f7366, 0x656a6f72, 0x6f697463, 0x61705f6e, 0x736d6172, 0xababab00, 0x00030001, 0x00040001, 0x00000001, 0x00000000, 0x335f7370, 0x4d00305f, 0x6f726369, 0x74666f73, 0x29522820, 0x534c4820, 0x6853204c, 0x72656461, 0x6d6f4320, 0x656c6970, 0x2e392072, 0x392e3931, 0x312e3934, 0x00343031, 0x05000051, 0xa00f0000, 0x3f000000, 0xbf800000, 0x3f800000, 0xbb800000, 0x05000051, 0xa00f0001, 0x3a83126f, 0x00000000, 0x00000000, 0x00000000, 0x0200001f, 0x80040005, 0x90030000, 0x0200001f, 0x80060005, 0x900c0001, 0x0200001f, 0x90000000, 0xa00f0800, 0x04000004, 0x80030000, 0x90e10000, 0xa0e40000, 0xa0e80000, 0x03000042, 0x800f0000, 0x80e40000, 0xa0e40800, 0x03000002, 0x800f0000, 0x80ff0000, 0xa0ff0000, 0x01000041, 0x800f0000, 0x02000006, 0x80010000, 0x90ff0001, 0x03000005, 0x80010000, 0x80000000, 0x90aa0001, 0x02000001, 0x80040000, 0xa0aa0000, 0x04000004, 0x80010000, 0x80000000, 0xa1ff0031, 0x80aa0000, 0x02000006, 0x80010000, 0x80000000, 0x03000005, 0x80010000, 0x80000000, 0xa0000031, 0x03000005, 0x800f0800, 0x80000000, 0xa0000001, 0x02000001, 0x800f0801, 0xa0550001, 0x02000001, 0x800f0802, 0xa0550001, 0x02000001, 0x800f0803, 0xa0550001, 0x0000ffff};
// GLOBAL: LEGOBATMAN 0x009a18f0
VtxElem g_unk009a18f0[7] = {{0, 0, 3},           {1, 0, 3, 0, 0, 1},
                            {1, 16, 3, 0, 0, 2}, {1, 32, 3, 0, 0, 3},
                            {1, 48, 3, 0, 0, 4}, {1, 64, 3, 0, 0, 5},
                            {255, 0, 17}};
struct Unk006e92e0Geom;
// GLOBAL: LEGOBATMAN 0x029f1b04
Unk006e92e0Geom *g_unk029f1b04;
// GLOBAL: LEGOBATMAN 0x029f1b08
void *g_unk029f1b08;
// GLOBAL: LEGOBATMAN 0x029f1b0c
void *g_unk029f1b0c;
struct PC_DYNAMIC_GEOMETRY;
// GLOBAL: LEGOBATMAN 0x029f1b14
PC_DYNAMIC_GEOMETRY *g_unk029f1b14;
struct Unk006e9c90Arg;
// GLOBAL: LEGOBATMAN 0x029f1b18
Unk006e9c90Arg *g_unk029f1b18;
// GLOBAL: LEGOBATMAN 0x029f1b1c
void *g_unk029f1b1c;
// GLOBAL: LEGOBATMAN 0x029f1b20
void *g_unk029f1b20;
// GLOBAL: LEGOBATMAN 0x029f1b24
void *g_unk029f1b24;
// GLOBAL: LEGOBATMAN 0x029f1b28
void *g_unk029f1b28;
// GLOBAL: LEGOBATMAN 0x029f1b2c
void *g_unk029f1b2c;
// GLOBAL: LEGOBATMAN 0x029f1b30
void *g_unk029f1b30;
// GLOBAL: LEGOBATMAN 0x029f1b34
void *g_unk029f1b34;

struct Unk6f3d80Fx {
  char pad0[0x20];
  u32 flags;
};
// GLOBAL: LEGOBATMAN 0x009a227c
f32 g_unk009a227c = 1.0f;
f32 g_unk009a2288 = 0.5f;
f32 g_unk009a2284 = 12.0f;
f32 g_unk009a2280 = 0.99f;
// GLOBAL: LEGOBATMAN 0x029de3c8
char g_unk029de3c8;
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);

extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

// Stand-in for 0x006e7020 (lives in pc/nutex_pc.cpp): gives the draw setup
// callers below its register convention.
static void FUN_006e7020(void **pair) {
  if (pair) {
    if (g_nutex_029dcbec != pair[0]) {
      PCDeviceSetVertexShader(pair[0]);
      g_nutex_029dcbec = pair[0];
    }
    if (g_nutex_029dcbf0 != pair[1]) {
      PCDeviceSetPixelShader(pair[1]);
      g_nutex_029dcbf0 = pair[1];
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
}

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
  FUN_006e7020((void **)program);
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
  PCDeviceCreateVertexShader(g_unk008933b0, &g_unk029f1b20);
  PCDeviceCreatePixelShader(g_unk00894a68, &g_unk029f1b24);
  PCDeviceCreatePixelShader(g_unk00893be0, &g_unk029f1b28);
  PCDeviceCreatePixelShader(g_unk00895a20, &g_unk029f1b2c);
  PCDeviceCreatePixelShader(g_unk00895830, &g_unk029f1b30);
  PCDeviceCreateVertexDeclaration(g_unk009a18f0, &g_unk029f1b34);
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
// GLOBAL: LEGOBATMAN 0x029f3ecc
extern Unk006f3fe0Out *g_unk029f3ecc;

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
    Unk_006e40d0();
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
    Unk_006e40d0();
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

struct UnkIBuf;
struct UnkIBufVtbl {
  void *pad0[2];
  u32(__stdcall *Release)(UnkIBuf *self);
  void *pad3[8];
  i32(__stdcall *Lock)(UnkIBuf *self, u32 offset, u32 size, void **data,
                       u32 flags);
  i32(__stdcall *Unlock)(UnkIBuf *self);
};
struct UnkIBuf {
  UnkIBufVtbl *vtbl;
};
// GLOBAL: LEGOBATMAN 0x029dcc44
UnkIBuf *g_unk029dcc44;
// GLOBAL: LEGOBATMAN 0x029dcc48
UnkIBuf *g_unk029dcc48;
extern "C" void PCDeviceReleaseTexture(void *texture);
extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format,
                                          i32 pool, UnkIBuf **out,
                                          void *handle);

struct Unk006f4a80Vp {
  i32 x, y, w, h;
  f32 minz, maxz;
};
// GLOBAL: LEGOBATMAN 0x00adf68c
extern i32 g_unkadf68c;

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
    color->f30 = ((u32)g_unkadf68c);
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
  PCDeviceReleaseTexture(&g_unk029dcc44);
  MovieGrab_CreateQuadVB();
  PCDeviceCreateIndexBuffer(0xc000, 0, 0x65, 1, &g_unk029dcc48, 0);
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
  PCDeviceCreateVertexDeclaration(elems, &g_unk029dcc40);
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
struct RndrList {
  u8 pad0[8];
  RndrListState *state; // 0x08
};
struct RndrGlobal {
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
  u8 pad22[2];
  void *cache24;
  u8 pad28[0x1f0 - 0x28];
  void *cache1f0;
  DLMtx camera_matrix; // 0x1f4
  f32 proj_m00;        // 0x234
  f32 proj_m11;
  f32 proj_m22;
  f32 proj_m23;
  f32 proj_m32;
  f32 proj_m33;
  void *cache24c;
  u8 pad250[0x26c - 0x250];
  void *cache26c;
  f32 viewport[4]; // 0x270
  u8 pad280[4];
  void *cache284;
  u8 pad288[0x298 - 0x288];
  void *cache298;
};
struct Unk006f4d60Blk {
  u32 w[8];
};
void *FUN_006eb4c0(RndrGlobal *g);
void *DisplayListBuildVertexGroupPacket(void *unused);
// GLOBAL: LEGOBATMAN 0x00adf68c
extern i32 g_unkadf68c;
struct Blk8;
// GLOBAL: LEGOBATMAN 0x029f1920
Unk_029f1920_s g_unk029f1920;

// FUNCTION: LEGOBATMAN 0x006f4d60
void FUN_006f4d60(PartList_s *list_in, void *global_in) {
  RndrList *list = (RndrList *)list_in;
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
                          ((u32)g_unkadf68c);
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
      *(Unk006f4d60Blk *)global->cache298 = (*(Unk006f4d60Blk *)&(*(Blk8 *)&g_unk029f1920));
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
struct Unk006f5070List {
  u8 pad0[8];
  Unk006f5070State *state;
};

// FUNCTION: LEGOBATMAN 0x006f5070
void Unk_006f5070(Unk006f5070List *list, Unk006f5070State *src) {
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

struct Unk006f6410Obj;
extern Unk006f6410Obj *g_unk029dcbf4;
extern void *g_unk029d106c;
// GLOBAL: LEGOBATMAN 0x029dcc60
extern i32 g_rndr_size_c;
// GLOBAL: LEGOBATMAN 0x029dcc64
extern i32 g_rndr_size_8;
i32 g_unk009a1a7c = -1;
void FUN_006ec890(void);
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride);
extern "C" void PCDeviceSetIndices(void *indices);
extern "C" void PCDeviceDrawPrimitive(i32 type, u32 start, u32 count);
extern "C" void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex,
                                             u32 minimum_vertex,
                                             u32 vertex_count, u32 start_index,
                                             u32 primitive_count);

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
    PCDeviceSetStreamSource(0, g_unk029d106c, 0, 0x18);
  }
  switch (item->type) {
  case 6: {
    u32 flags = item->flags;
    i32 base = item->first;
    if (flags & 0xf000) {
      PCDeviceSetStreamSource(0, item->vertices, 0, item->stride);
      PCDeviceSetStreamSource(1, item->morph[g_rndr_size_c], 0, 0xc);
      PCDeviceSetStreamSource(2, item->morph[g_rndr_size_8], 0, 0xc);
      PCDeviceSetIndices(item->indices);
    } else if (flags != 0 && item->source != 0) {
      void *data;
      FUN_005314f0(0, 0, (i32)&data, 0x2000, (Unk_VtObj2 *)item->dynamic);
      NuMemCpy(data, item->source, item->stride * item->count);
      FUN_00531520(item->dynamic);
      PCDeviceSetStreamSource(0, item->dynamic, 0, item->stride);
      PCDeviceSetStreamSource(1, 0, 0, 0);
      PCDeviceSetStreamSource(2, 0, 0, 0);
      PCDeviceSetIndices(item->indices);
      base = 0;
    } else {
      PCDeviceSetStreamSource(0, item->vertices, 0, item->stride);
      PCDeviceSetStreamSource(1, 0, 0, 0);
      PCDeviceSetStreamSource(2, 0, 0, 0);
      PCDeviceSetIndices(item->indices);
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
    PCDeviceDrawPrimitive(4, item->first, item->count / 3);
    break;
  case 13:
    if (item->count >= 3) {
      PCDeviceDrawPrimitive(5, item->first, item->count - 2);
    }
    break;
  case 14:
    PCDeviceDrawPrimitive(2, item->first, item->count >> 1);
    break;
  case 15:
    PCDeviceDrawPrimitive(3, item->first, item->count - 1);
    break;
  case 17:
    if (item->count >= 3) {
      PCDeviceDrawPrimitive(6, item->first, item->count - 2);
    }
    break;
  case 18:
    PCDeviceSetRenderState(0x9a, FtoDW6f50d0(32.0f));
    PCDeviceDrawPrimitive(1, item->first, item->count);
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

struct Unk006f6730Iter {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

unsigned int NuDebrisIdealDynamicVBSize = 0x40000;
// GLOBAL: LEGOBATMAN 0x029dcd20
unsigned int NuDebrisMaxVertexCount;
extern i32 NuDebrisVertexBufferSize;
extern unsigned int NuDebrisSystemBuffers[8];
void FUN_006ee350(void);

struct VpDevViewF {
  i32 x, y, width, height;
  f32 f[12];
};
// GLOBAL: LEGOBATMAN 0x029e3ae0
vpCurrent_vars vpCurrent;
// GLOBAL: LEGOBATMAN 0x029edbb0
VpDevViewF vpDevice_29edbb0;
// GLOBAL: LEGOBATMAN 0x029df930
NUMTX NuPortalLocalView;
// GLOBAL: LEGOBATMAN 0x029df970
unsigned char g_dynamicLightUsed[20];
// GLOBAL: LEGOBATMAN 0x029df984
u32 g_unk029df984;
// GLOBAL: LEGOBATMAN 0x029df988
i32 g_unk029df988;
// GLOBAL: LEGOBATMAN 0x029e3a90
i32 NuQFntCSModeStack[16];
// GLOBAL: LEGOBATMAN 0x029e3ad4
i32 g_unk029e3ad4;
// GLOBAL: LEGOBATMAN 0x029e3c24
i16 NuPortalRoomsVisited[16];
// GLOBAL: LEGOBATMAN 0x029e3c58
u32 *g_unk029e3c58;
// GLOBAL: LEGOBATMAN 0x029e3c5c
NUMTL *g_unk029e3c5c;
// GLOBAL: LEGOBATMAN 0x029e3c64
// GLOBAL: LEGOBATMAN 0x029f3f74
extern i32 PS2_REZ_W;
// GLOBAL: LEGOBATMAN 0x029f3f78
extern i32 PS2_REZ_H;

// GLOBAL: LEGOBATMAN 0x029de424
i32 vport_inval;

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

extern "C" void PCDeviceClear(u32 count, const void *rectangles, u32 flags,
                              u32 color, f32 z, u32 stencil);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);
void FUN_006f49e0(i32 mode);
// GLOBAL: LEGOBATMAN 0x029dcd7c
nushaderprogram_s *g_unk029dcd7c_shaders;
// GLOBAL: LEGOBATMAN 0x029dcd80
nushaderprogram_s *g_unk029dcd80;
// GLOBAL: LEGOBATMAN 0x029dcbec
extern void *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
extern void *g_nutex_029dcbf0;


// FUNCTION: LEGOBATMAN 0x006f5590
void FUN_006f5590(void) {
  f32 white[4];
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
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
    FUN_006e7020((void **)g_unk029dcd7c_shaders);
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
            g_unk029dcc28->f34 = ((u32)g_unkadf68c);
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
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
    FUN_006e7020((void **)g_unk029dcd80);
    white[0] = 1.0f;
    white[1] = 1.0f;
    white[2] = 1.0f;
    white[3] = 1.0f;
    PCDeviceSetPixelShaderConstantsF(0x85, white, 1);
    if (((char)g_PCSettings.shadows_enabled)) {
      PCDeviceSetRenderState(0xa8, 1);
      PCDeviceSetRenderState(0x3a, 0x80);
      d3dCore.FUN_0052b200();
      if (((char)g_PCSettings.shadows_enabled)) {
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
        f32 c[4];
        c[0] = 1.0f;
        c[1] = 1.0f;
        c[2] = 0.6666667f;
        c[3] = 1.0f;
        PCDeviceSetPixelShaderConstantsF(0x85, c, 1);
      }
      PCDeviceSetRenderState(0x3a, 0x20);
      d3dCore.FUN_0052b200();
      {
        f32 c[4];
        c[0] = 1.0f;
        c[1] = 1.0f;
        c[2] = 0.33333334f;
        c[3] = 1.0f;
        PCDeviceSetPixelShaderConstantsF(0x85, c, 1);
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
        f32 c[4];
        c[0] = 1.0f;
        c[1] = 1.0f;
        c[2] = 1.0f;
        c[3] = (f32)(1 << i) / 15.0;
        PCDeviceSetPixelShaderConstantsF(0x85, c, 1);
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
struct PartList_s {
  PartScene_s *scene;
  i32 material_id;
  u8 pad0[0x14 - 8];
  Unk006f16d0Cmd *mtl_last;
  u8 *dynamic_geometry;
  u8 pad1[0x24 - 0x1c];
  u8 *items;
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

struct DLCtx71ff40;
struct DLMtl71ff40;
void FUN_0071ff40(DLCtx71ff40 *ctx, DLMtl71ff40 *mtl);
struct PrimMtl {
  u8 pad0[0x3c];
  PartList_s *display_list; // 0x3c
  u8 pad40[0x74 - 0x40];
  u16 texture_id; // 0x74
  u8 pad76[0x99 - 0x76];
  u8 kind; // 0x99
};
struct PrimPacket { // 0x38
  u32 primitive_type;
  u8 pad4[0x14 - 4];
  u32 buffer_offset; // 0x14
  i32 vertex_count;  // 0x18
  u8 pad1c[0x24 - 0x1c];
  void *vertex_buffer; // 0x24
  u8 pad28[0x38 - 0x28];
};
struct Unk_VtObj2;

// GLOBAL: LEGOBATMAN 0x029d1040
extern void *g_unk029d1040;
// GLOBAL: LEGOBATMAN 0x029dcd54
i32 g_unk029dcd54;
struct PrimStream_s;
struct PrimStream_s;
// GLOBAL: LEGOBATMAN 0x029dcd34
Unk029dcd34 **g_unk029dcd34;
// GLOBAL: LEGOBATMAN 0x029d106c
extern void *g_unk029d106c;
struct numtl_s;
// GLOBAL: LEGOBATMAN 0x029edb64
numtl_s *g_unk029edb64;
struct numtl_s;
// GLOBAL: LEGOBATMAN 0x029de420
numtl_s *g_unk029de420;
// GLOBAL: LEGOBATMAN 0x029dcc13
extern u8 g_unk029dcc13;
// GLOBAL: LEGOBATMAN 0x029dcd38
i32 g_unk029dcd38;
// GLOBAL: LEGOBATMAN 0x029dcd3c
static i32 *g_unk029dcd3c = 0;
// GLOBAL: LEGOBATMAN 0x029dcd40
i32 NuPrimCSPos;
// GLOBAL: LEGOBATMAN 0x009a1a2c
static u32 g_unk009a1a2c = 10000;
// GLOBAL: LEGOBATMAN 0x009a1e40
i32 PS2_VREZ_W = 640;
// GLOBAL: LEGOBATMAN 0x009a1e44
i32 PS2_VREZ_H = 224;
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
struct PrimStream_s;
f32 NuPrimXScale = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a1a74
f32 NuPrimYScale = 1.0f;
f32 NuPrimXBias;
// GLOBAL: LEGOBATMAN 0x029dcd48
f32 NuPrimYBias;

// 0x006ef210 to 0x006ef800 are here, not with their neighbours in
// nurndrstat_android_unk.cpp: they share the two statics above with the
// functions below (one unit in the original).
// FUNCTION: LEGOBATMAN 0x006ef210
void NuPrimFlushCount(void) {
  *g_unk029dcd3c = g_unk029dcd38;
  (*(u32 *)&g_unk029dcd54) += g_unk029dcd38;
  g_unk029dcd38 = 0;
}

// FUNCTION: LEGOBATMAN 0x006ef240
void NuPrimFlushCount2(void) {
  *g_unk029dcd3c = g_unk029dcd38;
  (*(u32 *)&g_unk029dcd54) += g_unk029dcd38;
  g_unk029dcd38 = 0;
}

// FUNCTION: LEGOBATMAN 0x006ef270
// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z) {
  ((NUPRIM_SBP *)(*(PrimStream_s **)&g_unk029dcd34))->vertex_ptr->x =
      NuPrimXScale * x + NuPrimXBias;
  ((NUPRIM_SBP *)(*(PrimStream_s **)&g_unk029dcd34))->vertex_ptr->y =
      NuPrimYScale * y + NuPrimYBias;
  ((NUPRIM_SBP *)(*(PrimStream_s **)&g_unk029dcd34))->vertex_ptr->z = z;
  ((NUPRIM_SBP *)(*(PrimStream_s **)&g_unk029dcd34))->addr += sizeof(NULGTVERTEX);
  g_unk029dcd38++;

  if (g_unk009a1a2c == 0x10 && (g_unk029dcd38 & 1) == 0) {
    /* Expand the two sprite corners just written into two triangles. */
    NULGTVERTEX *next = ((NUPRIM_SBP *)(*(PrimStream_s **)&g_unk029dcd34))->vertex_ptr;
    ((NUPRIM_SBP *)(*(PrimStream_s **)&g_unk029dcd34))->void_ptr = next + 4;
    g_unk029dcd38 += 4;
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

extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);
u32 g_unk029dcd4c;
extern void *g_unk029d106c;

u32 g_unk009a1a78 = 0x80000;
u32 g_unk029dcd50;

// FUNCTION: LEGOBATMAN 0x006ef3a0
void NuRndrRoundDownTo24(u32 *, i32) {
  u32 q = g_unk009a1a78 / 24;
  g_unk029dcd50 = q;
  g_unk029dcd4c = q * 24;
}

struct Unk_VtObj;
i32 FUN_00531520(Unk_VtObj *o);
extern void *g_unk029d1040;




// FUNCTION: LEGOBATMAN 0x006ef3d0
void FUN_006ef3d0(i32 mode) {
  g_unk00b0bab8[NuPrimCSPos] = mode;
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
  if (g_unk029d1040 != 0) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531520((Unk_VtObj *)g_unk029d106c);
    NudxFw_D3DEndCriticalSection();
    g_unk029d1040 = 0;
  }
  PCDeviceReleaseTexture(&g_unk029d106c);
}

// FUNCTION: LEGOBATMAN 0x006ef490
void FUN_006ef490(void) {
  PCDeviceCreateVertexBuffer(g_unk029dcd4c, 0x208, 0, 0, &g_unk029d106c);
}

u8 NuPortalVisibilityBits[632];

// FUNCTION: LEGOBATMAN 0x006ef4b0
extern "C" void Initialise_PS(void *state) {
  *(u8 **)((u8 *)state + 0x13c) = NuPortalVisibilityBits;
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

// FUNCTION: LEGOBATMAN 0x006f5b20
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, PrimMtl *material) {
  PartList_s *list;
  Unk006f16d0Cursor *primitive_buffer;
  Unk006f16d0Cursor *cursor;
  PrimPacket *packet;
  if (g_unk029d1040 == 0) {
    (*(u32 *)&g_unk029dcd54) = 0;
    NudxFw_D3DBeginCriticalSection();
    FUN_005314f0(0, 0, (i32)&g_unk029d1040, 0x2000,
                 (Unk_VtObj2 *)g_unk029d106c);
    NudxFw_D3DEndCriticalSection();
    (*(void ***)(NUPRIM_SBP **)&(*(PrimStream_s **)&g_unk029dcd34)) = &g_unk029d1040;
  }
  if (material == 0) {
    material = ((PrimMtl *)g_unk029edb64);
  }
  if (material->texture_id != 0 || material->kind == 0xa8) {
    g_unk029dcc13 = 1;
  } else {
    g_unk029dcc13 = 0;
  }
  ((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)((Unk006f16d0Cursor *)NuDisplayListStreamCursor)->p + 15) &
             ~15);
  list = material->display_list;
  primitive_buffer = ((Unk006f16d0Cursor *)NuDisplayListStreamCursor);
  if (list != 0) {
    list->scene->render_flags |= 2;
    list->scene->material_used[(list->scene->render_flags >> 15) & 1]
                              [list->material_id / 8] |=
        (u8)(1 << (list->material_id % 8));
  } else {
    list = &(*(PartList_s *)&g_unk029f44d0);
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
  g_unk029dcd38 = 0;
  g_unk009a1a2c = primitive_type;
  packet->vertex_buffer = g_unk029d106c;
  packet->buffer_offset = (*(u32 *)&g_unk029dcd54);
  list->items[0] = 0x93;
  list->items[1] = 3;
  *(void **)(list->items + 4) = packet;
  list->items += 0x10;
}

// GLOBAL: LEGOBATMAN 0x009a1a30
DLMtx g_unk009a1a30 = {{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                        0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f}};

// FUNCTION: LEGOBATMAN 0x006f5cc0
void FUN_006f5cc0(u32 primitive_type, u32 vertex_format, PrimMtl *material,
                  DLMtx *world_matrix) {
  PartList_s *list;
  Unk006f16d0Cursor *primitive_buffer;
  Unk006f16d0Cursor *cursor;
  void *transform;
  PrimPacket *packet;
  if (g_unk029d1040 == 0) {
    (*(u32 *)&g_unk029dcd54) = 0;
    NudxFw_D3DBeginCriticalSection();
    FUN_005314f0(0, 0, (i32)&g_unk029d1040, 0x2000,
                 (Unk_VtObj2 *)g_unk029d106c);
    NudxFw_D3DEndCriticalSection();
    (*(void ***)(NUPRIM_SBP **)&(*(PrimStream_s **)&g_unk029dcd34)) = &g_unk029d1040;
  }
  if (material == 0) {
    material = ((PrimMtl *)g_unk029de420);
  }
  if (material->texture_id != 0 || material->kind == 0xa8) {
    g_unk029dcc13 = 1;
  } else {
    g_unk029dcc13 = 0;
  }
  list = material->display_list;
  if (list != 0) {
    list->scene->render_flags |= 2;
    list->scene->material_used[(list->scene->render_flags >> 15) & 1]
                              [list->material_id / 8] |=
        (u8)(1 << (list->material_id % 8));
  } else {
    Unk_006e40d0();
    list = ((PrimMtl *)g_unk029de420)->display_list;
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
  packet->vertex_buffer = g_unk029d106c;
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
Unk006f6660Entry g_unk00b1ba88[8];
// GLOBAL: LEGOBATMAN 0x009a1e5c
i32 g_unk009a1e5c = 8;
// GLOBAL: LEGOBATMAN 0x009a1e60
i32 g_unk009a1e60 = -1;
// GLOBAL: LEGOBATMAN 0x009a1e64
i32 g_unk009a1e64 = -1;
// GLOBAL: LEGOBATMAN 0x029dcdb8
i32 g_unk029dcdb8;
// GLOBAL: LEGOBATMAN 0x029dcdbc
i32 g_unk029dcdbc;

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
extern "C" void PCDeviceSetVertexDeclaration(i32);
void FUN_006964a0(char *, Unk006f6410Obj *);
// GLOBAL: LEGOBATMAN 0x029dcbf4
extern Unk006f6410Obj *g_unk029dcbf4;
// GLOBAL: LEGOBATMAN 0x009d6b64
extern i32 g_unk009d6b64;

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
#define Unk6f5e60Res(id) (NuTextureGetDimensions(id)->resource)
struct NuTexMat16;
extern NuTexMat16 g_unk00b109d0;
struct numtx_s;
extern numtx_s g_unk029965b0;
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
extern i32 PCDeviceHardwareVertexProcessingPC;
i32 NuTexAnm_GetUnk009a6ea4();
struct Unk6f5e60Cache {
  i32 enabled;
  i32 color;
  f32 f8, fc, f10, f14;
};

// Stand-in for 0x006e5cf0 (lives in pc/nutex_pc.cpp): gives FUN_006f5e60 its
// register convention.
static void FUN_006e5cf0(Unk6f5e60Cache *t, i32 zero) {
  f32 m[12];
  if (t->enabled != 0) {
    i32 c = t->color;
    m[4] = (c & 0xff) / 255.0;
    m[5] = ((c >> 8) & 0xff) / 255.0;
    m[6] = ((c >> 16) & 0xff) / 255.0;
    m[7] = ((c >> 24) & 0xff) / 255.0;
    m[8] = t->f8;
    m[9] = t->fc;
    m[10] = t->f14;
    m[11] = t->f10;
    m[0] = 0.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 1.0f;
    FUN_00692d10(0x43, zero != 0 ? &m[0] : &m[4]);
    FUN_00692d10(0x44, &m[8]);
  } else {
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 0.0f;
    m[11] = 0.0f;
    FUN_00692d10(0x44, &m[8]);
  }
}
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
// GLOBAL: LEGOBATMAN 0x029dcd9c
i32 g_unk029dcd9c;
struct NuTexMat16;
// GLOBAL: LEGOBATMAN 0x009a1e20
char g_unk009a1e20[16] = {0, 0, -128, 63, 0, 0, -128, 63,
                          0, 0, -128, 63, 0, 0, -128, 63};
// GLOBAL: LEGOBATMAN 0x009a18c8
extern i32 g_unk009a18c8;

static __forceinline void Unk6f5e60Mtx(void) {
  f32 a[16];
  NuMtxTranspose((numtx_s *)a, (numtx_s *)((char *)&(*(NuTexMat16 *)&g_unk00b08080)));
  PCDeviceSetVertexShaderConstantsF(0, a, 4);
  NuMtxTranspose((numtx_s *)a, (numtx_s *)((char *)&g_unk00b109d0));
  PCDeviceSetVertexShaderConstantsF(0xc, a, 4);
  PCDeviceSetVertexShaderConstantsF(0x30, ShaderUniformRecords[68].values, 1);
}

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
    PCDeviceSetVertexDeclaration(((i32)g_unk029dcd88));
    void *sh = g_unk029dcd5c;
    if (o->f99 != 0x97) {
      sh = g_unk029dcd58;
    }
    FUN_006e7020((void **)sh);
    if (g_PCSettings.use_hires == 0 ||
        PCDeviceHardwareVertexProcessingPC != 4) {
      Unk6f5e60Mtx();
    }
    PCDeviceSetPixelShaderConstantsF(0, ShaderUniformRecords[67].values, 1);
    if (o->f99 == 0x97) {
      if (g_unk029dcc08) {
        g_unk029dcc08->f30 = ((u32)g_unkadf68c);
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
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
    PCDeviceSetVertexDeclaration(((i32)g_unk029dcd8c));
    void *sh = d3dCore.render_textures[1] && (o->f268 & 0xf) ? g_unk029dcd60
                                                             : g_unk029dcd64;
    FUN_006e7020((void **)sh);
    if (PCDeviceHardwareVertexProcessingPC != 4) {
      Unk6f5e60Mtx();
    }
    PCDeviceSetPixelShaderConstantsF(0, ShaderUniformRecords[67].values, 1);
    i32 id = o->f74 ? (i32)o->f74 : o->fb8;
    if (id) {
      PCDeviceSetTexture(0, Unk6f5e60Res(o->f74 ? (i32)o->f74 : o->fb8));
    }
  } else if (o->f270 & 0x2000) {
    PCDeviceSetVertexDeclaration(o->f2bc);
    if (PCDeviceHardwareVertexProcessingPC != 4) {
      FUN_006e7280((numtx_s *)((char *)&g_unk00b109d0),
                   (numtx_s *)((char *)&g_unk029965b0));
      PCDeviceSetVertexShaderConstantsF(0x10, ShaderUniformRecords[17].values, 4);
    }
    NuShaderManagerBindShader(0);
    FUN_006e7020((void **)g_unk029dcd74);
  } else if (o->f99 == 0xab) {
    NuShaderManagerBindShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
    FUN_006e7020((void **)g_unk029dcd78);
    PCDeviceSetVertexDeclaration(((i32)g_unk029dcd90));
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
    PCDeviceSetVertexDeclaration(o->f2bc);
    if (o->f99 == 0xa8) {
      NuShaderManagerBindShader(0);
      FUN_006e7020((void **)g_unk029dcd68);
      if (PCDeviceHardwareVertexProcessingPC != 4) {
        FUN_006e7280((numtx_s *)((char *)&g_unk00b109d0),
                     (numtx_s *)((char *)&g_unk029965b0));
        PCDeviceSetVertexShaderConstantsF(0x10, ShaderUniformRecords[17].values, 4);
      }
    } else {
      generic = true;
    }
  } else {
    PCDeviceSetVertexDeclaration(o->f2bc);
    if (o->f99 == 0xa8) {
      NuShaderManagerBindShader(0);
      FUN_006e7020((void **)g_unk029dcd6c);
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
    char *sel =
        NuTexAnm_GetUnk009a6ea4() ? ((char *)&g_unk00b10a18.f_60) : g_unk00b10a18.f_0;
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
      FUN_00692d10(0x75, sel);
    }
  }
  g_unk029dcd9c = 0;
  FUN_00692d10(0x49, g_unk009a1e20);
  i32 two = (o->f40 & 0xf) == 2;
  if (g_unk009a18c8 != two) {
    g_unk009a18c8 = two;
    FUN_006e5cf0(&(*(Unk6f5e60Cache *)&g_unk009a18cc), two);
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
    PCDeviceSetVertexDeclaration(o->f2bc);
  }
  u32 m = o->f40 & 0xc000;
  if (m == 0x4000) {
    o->f40 = (o->f40 & 0xffff7fff) | 0x4000;
  }
  FUN_006efba0((Unk006efba0Mtl *)o);
  if (PCDeviceStateCacheEnabled == 0 || g_unk009d6b64 != 0) {
    PCDeviceSetRenderState(0xce, 0);
    PCDeviceSetRenderState(0x1b, 0);
    g_unk009d6b64 = 0;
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
f32 g_unk029dcda4;
// GLOBAL: LEGOBATMAN 0x029dcda8
f32 g_unk029dcda8;
// GLOBAL: LEGOBATMAN 0x029dcdac
u32 g_unk029dcdac;
// GLOBAL: LEGOBATMAN 0x029dcdb0
u32 g_unk029dcdb0;
// GLOBAL: LEGOBATMAN 0x029dcdd4
u32 g_unk029dcdd4;
// GLOBAL: LEGOBATMAN 0x029dcdd8
u8 *g_unk029dcdd8;
// GLOBAL: LEGOBATMAN 0x029dcddc
u8 *g_unk029dcddc;
// GLOBAL: LEGOBATMAN 0x029dcde0
u8 *g_unk029dcde0;
// GLOBAL: LEGOBATMAN 0x009a1e50
f32 g_unk009a1e50 = 0.015f;
// GLOBAL: LEGOBATMAN 0x029965ac
extern u32 g_unk029965ac;
// GLOBAL: LEGOBATMAN 0x029dccb8
extern i32 g_unk029dccb8;

// Stand-ins for the fog setters NuRndrSetFog inlines (PCFogSetColour lives in
// nurndrstat_android_unk.cpp).
static inline void PCFogSetColour(u32 colour) {
  g_unk029965ac = colour & 0xffffff;
  PCDeviceSetRenderState(0x22, colour);
  (*(u32 *)&g_unk029dccb8) = 0;
}
static inline void PCFogSetRange(f32 start, f32 end) {
  PCDeviceSetRenderState(0x24, *(u32 *)&start);
  PCDeviceSetRenderState(0x25, *(u32 *)&end);
}
static inline void PCFogSetDensity(f32 density) {
  PCDeviceSetRenderState(0x26, *(u32 *)&density);
}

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

// FUNCTION: LEGOBATMAN 0x006f6730
void **Unk006f6730Iter::Deref() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  return ptr;
}

struct Unk006f6790Iter {
  struct View {
    char pad0[8];
    void **end;
  } *container;
  void **ptr;
  void **Deref();
};

struct Unk006f6760Iter {
  void *container;
  void **ptr;
  bool NotEqual(const Unk006f6760Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f6760
bool Unk006f6760Iter::NotEqual(const Unk006f6760Iter &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr != other.ptr;
}

// FUNCTION: LEGOBATMAN 0x006f6790
void **Unk006f6790Iter::Deref() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  return ptr;
}

struct Unk006f67c0Iter {
  void *container;
  void **ptr;
  bool NotEqual(const Unk006f67c0Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f67c0
bool Unk006f67c0Iter::NotEqual(const Unk006f67c0Iter &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr != other.ptr;
}

struct Unk006f67f0 {
  Unk006f67f0(i32 a);
};

// FUNCTION: LEGOBATMAN 0x006f67f0
Unk006f67f0::Unk006f67f0(i32 a) {}

struct Unk006f6800 {
  Unk006f6800(i32 a);
};

// FUNCTION: LEGOBATMAN 0x006f6800
Unk006f6800::Unk006f6800(i32 a) {}

// FUNCTION: LEGOBATMAN 0x006f6810
Unk006f3160Iter *Unk006f3160Iter::Next3() {
  if (cont == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < cont->end)) {
    _invalid_parameter_noinfo();
  }
  ptr += 8;
  return this;
}

struct Unk006f6840Iter {
  struct View {
    char pad0[8];
    char *end;
  } *container;
  char *ptr;
  Unk006f6840Iter &Next8();
};

// FUNCTION: LEGOBATMAN 0x006f6840
Unk006f6840Iter &Unk006f6840Iter::Next8() {
  if (container == 0) {
    _invalid_parameter_noinfo();
  }
  if (!(ptr < container->end)) {
    _invalid_parameter_noinfo();
  }
  ptr += 8;
  return *this;
}

struct Elem8C {
  u32 a;
  u32 b;
};

struct Unk006f68d0Iter {
  void *container;
  Elem8C *ptr;
  i32 Diff(const Unk006f68d0Iter &other) const;
};

// FUNCTION: LEGOBATMAN 0x006f6870
i32 Unk_006f6870(void) { return 0x1fffffff; }

struct Unk006f6880Alloc {
  POST_VERTEX_SHADER_CACHE_ENTRY *Allocate(u32 count);
};

// FUNCTION: LEGOBATMAN 0x006f6880
POST_VERTEX_SHADER_CACHE_ENTRY *Unk006f6880Alloc::Allocate(u32 count) {
  return std::_Allocate(count, (POST_VERTEX_SHADER_CACHE_ENTRY *)0);
}

// FUNCTION: LEGOBATMAN 0x006f68a0
i32 Unk_006f68a0(void) { return 0x1fffffff; }

struct Unk006f68b0Alloc {
  Unk006f33b0Entry *Allocate(u32 count);
};

// FUNCTION: LEGOBATMAN 0x006f68b0
Unk006f33b0Entry *Unk006f68b0Alloc::Allocate(u32 count) {
  return std::_Allocate(count, (Unk006f33b0Entry *)0);
}

// FUNCTION: LEGOBATMAN 0x006f68d0
i32 Unk006f68d0Iter::Diff(const Unk006f68d0Iter &other) const {
  if (container == 0 || container != other.container) {
    _invalid_parameter_noinfo();
  }
  return ptr - other.ptr;
}

struct Unk006f69b0Cont {
  int f0;
  char *lo;
  char *hi;
};

struct Unk006f6900Iter {
  Unk006f69b0Cont *cont;
  char *ptr;
  Unk006f6900Iter(char *p, Unk006f69b0Cont *c);
};

// FUNCTION: LEGOBATMAN 0x006f6900
Unk006f6900Iter::Unk006f6900Iter(char *p, Unk006f69b0Cont *c) : cont(0) {
  if (c == 0 || c->lo > p || p > c->hi) {
    _invalid_parameter_noinfo();
  }
  cont = c;
  ptr = p;
}

struct Unk006f6940Iter {
  void *cont;
  char *ptr;
  int Diff(const Unk006f6940Iter &o);
};

// FUNCTION: LEGOBATMAN 0x006f6940
int Unk006f6940Iter::Diff(const Unk006f6940Iter &o) {
  if (cont == 0 || cont != o.cont) {
    _invalid_parameter_noinfo();
  }
  return (ptr - o.ptr) >> 3;
}

struct Unk006f6970Iter {
  Unk006f69b0Cont *cont;
  char *ptr;
  Unk006f6970Iter(char *p, Unk006f69b0Cont *c);
};

// FUNCTION: LEGOBATMAN 0x006f6970
Unk006f6970Iter::Unk006f6970Iter(char *p, Unk006f69b0Cont *c) : cont(0) {
  if (c == 0 || c->lo > p || p > c->hi) {
    _invalid_parameter_noinfo();
  }
  cont = c;
  ptr = p;
}

struct Unk006f69b0Iter {
  Unk006f69b0Cont *cont;
  char *ptr;
  Unk006f69b0Iter &Add(int n);
};

// FUNCTION: LEGOBATMAN 0x006f69b0
Unk006f69b0Iter &Unk006f69b0Iter::Add(int n) {
  if (cont == 0) {
    _invalid_parameter_noinfo();
  }
  char *p = ptr + n * 8;
  if (p > cont->hi || p < cont->lo) {
    _invalid_parameter_noinfo();
  }
  ptr += n * 8;
  return *this;
}

struct Unk006f69f0Iter {
  Unk006f69b0Cont *cont;
  char *ptr;
  Unk006f69f0Iter &Add(int n);
};

// FUNCTION: LEGOBATMAN 0x006f69f0
Unk006f69f0Iter &Unk006f69f0Iter::Add(int n) {
  if (cont == 0) {
    _invalid_parameter_noinfo();
  }
  char *p = ptr + n * 8;
  if (p > cont->hi || p < cont->lo) {
    _invalid_parameter_noinfo();
  }
  ptr += n * 8;
  return *this;
}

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

typedef struct Unk_006f6bb0_s {
  i32 value; // 0x0
} Unk_006f6bb0_t;

// FUNCTION: LEGOBATMAN 0x006f6bb0
i32 Unk_006f6bb0(Unk_006f6bb0_t *p) { return p->value; }

typedef struct Unk_006f6bc0_s {
  i32 value; // 0x0
} Unk_006f6bc0_t;

// FUNCTION: LEGOBATMAN 0x006f6bc0
i32 Unk_006f6bc0(Unk_006f6bc0_t *p) { return p->value; }

struct Unk_006f6bd0_Pair {
  u32 a; // 0x0
  u32 b; // 0x4
};

// FUNCTION: LEGOBATMAN 0x006f6bd0
void __stdcall Unk_006f6bd0(Unk_006f6bd0_Pair *dst,
                            const Unk_006f6bd0_Pair &src) {
  if (dst != NULL) {
    *dst = src;
  }
}

// FUNCTION: LEGOBATMAN 0x006f6bf0
void __stdcall Unk_006f6bf0(i32 a) {}

struct Unk_006f6c00_Pair {
  u32 a; // 0x0
  u32 b; // 0x4
};

// FUNCTION: LEGOBATMAN 0x006f6c00
void __stdcall Unk_006f6c00(Unk_006f6c00_Pair *dst,
                            const Unk_006f6c00_Pair &src) {
  if (dst != NULL) {
    *dst = src;
  }
}

// FUNCTION: LEGOBATMAN 0x006f6c20
void __stdcall Unk_006f6c20(i32 a) {}

struct Unk006f6c30Pair {
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x006f6c30
template Unk006f6c30Pair *
stdext::_Unchecked_move_backward<Unk006f6c30Pair *, Unk006f6c30Pair *>(
    Unk006f6c30Pair *, Unk006f6c30Pair *, Unk006f6c30Pair *);

struct Unk006f6c70Pair {
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x006f6c70
template Unk006f6c70Pair *
stdext::_Unchecked_move_backward<Unk006f6c70Pair *, Unk006f6c70Pair *>(
    Unk006f6c70Pair *, Unk006f6c70Pair *, Unk006f6c70Pair *);

// FUNCTION: LEGOBATMAN 0x006f6cb0
u32 *CopyPairs(u32 *first, u32 *last, u32 *dest, void *, Unk006fbCat,
               Unk006fbTag) {
  for (; first != last; first += 2, dest += 2) {
    if (dest) {
      dest[0] = first[0];
      dest[1] = first[1];
    }
  }
  return dest;
}

// FUNCTION: LEGOBATMAN 0x006f6ce0
u32 *CopyPairs2(u32 *first, u32 *last, u32 *dest, void *, Unk006fbCat,
                Unk006fbTag) {
  for (; first != last; first += 2, dest += 2) {
    if (dest) {
      dest[0] = first[0];
      dest[1] = first[1];
    }
  }
  return dest;
}

extern "C" void PCDeviceClear(u32 count, const void *rectangles, u32 flags,
                              u32 color, f32 z, u32 stencil);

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
              g_unk029dcc28->f34 = ((u32)g_unkadf68c);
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
u8 g_unk009a228c = 1;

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
  Unk_006e40d0();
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
  FUN_006e4eb0(t, ((u32)g_unk009a18e8), ((u32)g_unk009a18ec), 0, 1, 0, 2);
  g_unk029dcc08 = t;
  t = Alloc6f6f50();
  FUN_006e4eb0(t, a, b, 1, 1, 0, 2);
  g_unk029dcc0c = t;
}

// FUN_006e7020 as the blur's loop inlines it.
static __forceinline void BindPrograms6f7080(void **pair) {
  if (pair) {
    if (g_nutex_029dcbec != pair[0]) {
      PCDeviceSetVertexShader(pair[0]);
      g_nutex_029dcbec = pair[0];
    }
    if (g_nutex_029dcbf0 != pair[1]) {
      PCDeviceSetPixelShader(pair[1]);
      g_nutex_029dcbf0 = pair[1];
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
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
f32 g_unk009a2290 = 1.0f;
// GLOBAL: LEGOBATMAN 0x009a2294
f32 g_unk009a2294 = -1.0f;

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
  FUN_006e7020((void **)program);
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
      BindPrograms6f7080((void **)g_unk029dcbfc);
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
      BindPrograms6f7080((void **)program);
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
  void **directional_plain; // 0x20
  char pad24[4];
  void **directional_program; // 0x28
  char pad2c[0x70 - 0x2c];
  f32 program_scale; // 0x70
  char pad74[0x7c - 0x74];
  Unk6f7b30Params *bloom; // 0x7c
  char pad80[0x150 - 0x80];
  void **plain;    // 0x150
  void **program;  // 0x154
  u32 uniforms[4]; // 0x158
};

// GLOBAL: LEGOBATMAN 0x029dcbf8
extern nushaderprogram_s *blurSM1Program;
void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar);
void NuMtxGetFrustumD3D(NUMTX *matrix, f32 *left, f32 *right, f32 *bottom,
                        f32 *top, f32 *z_near_out, f32 *z_far_out);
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
                        blurSM1Program);
  FUN_006f49e0(mode);
  void **program;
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
i32 g_unk00897bf0 = 1024;
// GLOBAL: LEGOBATMAN 0x00897bf4
i32 g_unk00897bf4 = 1024;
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

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
extern "C" f64 tan(f64 x);
void NuMtxGetPerspectiveD3D(NUMTX *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar);

// GLOBAL: LEGOBATMAN 0x029965b0
extern NUMTX g_unk029965b0;
// GLOBAL: LEGOBATMAN 0x029de3c9
char g_unk029de3c9;
// GLOBAL: LEGOBATMAN 0x029de408
f32 g_unk029de408;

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
    FUN_006e7020((void **)g_unk029f3e2c);
    BindStageChecked6f7080(0, d3dCore.render_textures[0]);
    d3dCore.FUN_0052b200();
  }
  FUN_006e7020((void **)program);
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
  Unk6f8c00Size size = *(Unk6f8c00Size *)&PS2_REZ_W;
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
  if (!PCDeviceStateCacheEnabled || g_unk009d6b64 != 1) {
    PCDeviceSetRenderState(0xce, 0);
    PCDeviceSetRenderState(0x1b, 1);
    PCDeviceSetRenderState(0xab, 1);
    PCDeviceSetRenderState(0x13, 5);
    PCDeviceSetRenderState(0x14, 6);
    g_unk009d6b64 = 1;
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
    if (g_nutex_029dcbec != s->vertex) {
      PCDeviceSetVertexShader(s->vertex);
      g_nutex_029dcbec = s->vertex;
    }
    if (g_nutex_029dcbf0 != s->pixel) {
      PCDeviceSetPixelShader(s->pixel);
      g_nutex_029dcbf0 = s->pixel;
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
}

static __forceinline void Unk6f8280Target(nueffecttex_s *tex) {
  CD3DCore *core = &d3dCore;
  nueffecttex_s *color = tex;
  nueffecttex_s *zero = 0;
  if (color) {
    color->f30 = ((u32)g_unkadf68c);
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

struct Pair8 {
  u32 a;
  u32 b;
};

struct PairIterPostInc {
  struct View {
    char pad0[8];
    Pair8 *end;
  } *container;
  Pair8 *ptr;
  PairIterPostInc PostInc(int);
};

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
struct DebrisParticle { // 0x20
  NUVEC position;       // 0x00
  f32 start_time;       // 0x0c
  NUVEC momentum;       // 0x10
  f32 inverse_lifetime; // 0x1c
};
struct DebrisChunk {
  u8 pad0[0x20];
  DebrisParticle particles[32];
};
struct DebrisMaterial {
  u8 pad0[0x99];
  u8 kind;
};
struct DebrisVertex { // 0x18
  NUVEC position;
  u32 colour;
  f32 u;
  f32 v;
};
struct DebrisPacket { // 0x14
  u8 use_system_memory;
  u8 pad1[3];
  u32 buffer_index;
  i32 first_vertex;
  i32 vertex_count;
  void *material;
};
struct DebrisPlane {
  f32 x, y, z, w;
};

void NuRndrParticleSetRepeat(NUVEC *position);
i32 FUN_006ee460(void);

// GLOBAL: LEGOBATMAN 0x00b097c8
NUMTX NuRndr_DebrisMtx;
// GLOBAL: LEGOBATMAN 0x029dcd10
static u32 NuDebrisCurrentBufferIndex;
// GLOBAL: LEGOBATMAN 0x029dcd14
static i32 NuDebrisUseSystemMemory = 0;
// GLOBAL: LEGOBATMAN 0x029dcd18
static u32 NuDebrisCurrentVertexCount = 0;
// GLOBAL: LEGOBATMAN 0x029dcd24
DebrisVertex *NuDebrisVertexData;
// GLOBAL: LEGOBATMAN 0x029dcd28
static DebrisPacket *NuDebrisCurrentPacket = 0;
// GLOBAL: LEGOBATMAN 0x029dcd2c
DebrisPartHeader *NuDebrisLastHeader;
// GLOBAL: LEGOBATMAN 0x029dcd30
i32 NuDebrisFrameVertexCount;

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

struct Unk006fa350Iter {
  Unk006f69b0Cont *cont;
  char *ptr;
  Unk006fa350Iter(char *p, Unk006f69b0Cont *c);
};

// FUNCTION: LEGOBATMAN 0x006fa350
Unk006fa350Iter::Unk006fa350Iter(char *p, Unk006f69b0Cont *c) : cont(0) {
  if (c == 0 || c->lo > p || p > c->hi) {
    _invalid_parameter_noinfo();
  }
  cont = c;
  ptr = p;
}

struct Unk006fa390Iter {
  Unk006f69b0Cont *cont;
  char *ptr;
  Unk006fa390Iter(char *p, Unk006f69b0Cont *c);
};

// FUNCTION: LEGOBATMAN 0x006fa390
Unk006fa390Iter::Unk006fa390Iter(char *p, Unk006f69b0Cont *c) : cont(0) {
  if (c == 0 || c->lo > p || p > c->hi) {
    _invalid_parameter_noinfo();
  }
  cont = c;
  ptr = p;
}

struct Unk006fa3d0Iter {
  Unk006f69b0Cont *cont;
  char *ptr;
  Unk006fa3d0Iter &operator+=(int n) {
    if (cont == 0) {
      _invalid_parameter_noinfo();
    }
    char *p = ptr + n * 8;
    if (p > cont->hi || p < cont->lo) {
      _invalid_parameter_noinfo();
    }
    ptr += n * 8;
    return *this;
  }
  Unk006fa3d0Iter operator+(int n) const;
};

// FUNCTION: LEGOBATMAN 0x006fa3d0
Unk006fa3d0Iter Unk006fa3d0Iter::operator+(int n) const {
  Unk006fa3d0Iter tmp = *this;
  return tmp += n;
}

struct Unk006fa410Iter {
  Unk006f69b0Cont *cont;
  char *ptr;
  Unk006fa410Iter &operator+=(int n) {
    if (cont == 0) {
      _invalid_parameter_noinfo();
    }
    char *p = ptr + n * 8;
    if (p > cont->hi || p < cont->lo) {
      _invalid_parameter_noinfo();
    }
    ptr += n * 8;
    return *this;
  }
  Unk006fa410Iter operator+(int n) const;
};

// FUNCTION: LEGOBATMAN 0x006fa410
Unk006fa410Iter Unk006fa410Iter::operator+(int n) const {
  Unk006fa410Iter tmp = *this;
  return tmp += n;
}

// FUNCTION: LEGOBATMAN 0x006fa450
Unk006f6a30Item *FUN_006fa450(i32 a, Unk006f6a30Pool *pool) {
  return pool->Alloc();
}

// FUNCTION: LEGOBATMAN 0x006fa460
POST_SHADER_PROGRAM *FUN_006fa460(i32 a, POST_SHADER_PROGRAM_POOL *pool) {
  return pool->Allocate();
}

// FUNCTION: LEGOBATMAN 0x006fa470
void FUN_006fa470(Pair8 *first, Pair8 *last, const Pair8 *value) {
  while (first != last) {
    *first = *value;
    ++first;
  }
}

struct Pair8B {
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x006fa4a0
void FUN_006fa4a0(Pair8B *first, Pair8B *last, const Pair8B *value) {
  while (first != last) {
    *first = *value;
    ++first;
  }
}

// FUNCTION: LEGOBATMAN 0x006fa4d0
void FillPairs(u32 *dest, u32 count, u32 *src, void *, Unk006fbCat,
               Unk006fbTag) {
  for (; count > 0; --count, dest += 2) {
    if (dest) {
      dest[0] = src[0];
      dest[1] = src[1];
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006fa500
void FillPairs2(u32 *dest, u32 count, u32 *src, void *, Unk006fbCat,
                Unk006fbTag) {
  for (; count > 0; --count, dest += 2) {
    if (dest) {
      dest[0] = src[0];
      dest[1] = src[1];
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006fa530
void Unk_006fa530(void) {}

struct Unk006fa540Pair {
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x006fa540
template Unk006fa540Pair *
stdext::_Unchecked_move_backward<Unk006fa540Pair *, Unk006fa540Pair *>(
    Unk006fa540Pair *, Unk006fa540Pair *, Unk006fa540Pair *);

// FUNCTION: LEGOBATMAN 0x006fa580
void Unk_006fa580(void) {}

struct Unk006fa590Pair {
  u32 a;
  u32 b;
};

// FUNCTION: LEGOBATMAN 0x006fa590
template Unk006fa590Pair *
stdext::_Unchecked_move_backward<Unk006fa590Pair *, Unk006fa590Pair *>(
    Unk006fa590Pair *, Unk006fa590Pair *, Unk006fa590Pair *);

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

struct Unk6f9820Obj {
  char pad0[0x50];
  void **items; // 0x50
  i32 count;    // 0x54
};
// GLOBAL: LEGOBATMAN 0x009a22d4
f32 g_unk009a22d4 = 40000.0f;

struct Unk6f87d0Cam {
  char pad0[0x88];
  f32 scale; // 0x88
};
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
    FUN_006e7020((void **)g_unk029f3e2c);
    PCGraphicsBindStageTexture(0, src);
    d3dCore.FUN_0052b200();
  }
  FUN_006e7020((void **)program);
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
  FUN_006e7020((void **)program);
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
Unk6f9060Peel g_unk009a1928 = {0.1f, 1.35f, 20.0f, -1, -1, 50};
// GLOBAL: LEGOBATMAN 0x009a1940
Unk6f9060Peel g_unk009a1940 = {0.1f, 1.35f, 20.0f, -1, -1, 50};
// GLOBAL: LEGOBATMAN 0x009a18b8
f32 g_unk009a18b8 = 1.0f;
// GLOBAL: LEGOBATMAN 0x029dcbcc
extern f32 g_unk029dcbcc;
// GLOBAL: LEGOBATMAN 0x029dcbd0
extern f32 g_unk029dcbd0;
struct NuTexMat16;
// GLOBAL: LEGOBATMAN 0x00b109d0
extern NuTexMat16 g_unk00b109d0;

void NuRndrGetFogParams(f32 *a, f32 *b, f32 *c);
extern "C" void PCDeviceSetStreamSourceFreq(u32 stream, u32 setting);

// Draws the last instanced surface of a list, depth-peeled in slabs when
// NuInstSurfGeom asks for it.
// FUNCTION: LEGOBATMAN 0x006f9060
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
  PCDeviceSetIndices(obj->index_buffer);
  i32 vertices = segments * 2 + 2;
  i32 primitives = vertices - 2;
  if (layered) {
    if (translucent) {
      PCDeviceSetPixelShader(g_unk029f1b30);
    } else {
      PCDeviceSetPixelShader(g_unk029f1b2c);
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
      PCDeviceSetPixelShader(g_unk029f1b28);
    } else {
      PCDeviceSetPixelShader(g_unk029f1b24);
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
      PCDeviceSetPixelShader(g_unk029f1b28);
    } else {
      PCDeviceSetPixelShader(g_unk029f1b24);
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

// GLOBAL: LEGOBATMAN 0x009a2344
extern f32 g_unk009a2344;
// GLOBAL: LEGOBATMAN 0x0085caec
extern f32 g_unk0085caec;
// GLOBAL: LEGOBATMAN 0x009a22d8
char g_unk009a22d8 = 1;
// GLOBAL: LEGOBATMAN 0x029dcbf8
extern nushaderprogram_s *blurSM1Program;
// GLOBAL: LEGOBATMAN 0x029dcd84
nushaderprogram_s *g_unk029dcd84;
// GLOBAL: LEGOBATMAN 0x029f3e54
extern nushaderprogram_s *g_unk029f3e54;
// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC;
struct numtx_s;
// GLOBAL: LEGOBATMAN 0x029965b0
extern numtx_s g_unk029965b0;

static void Unk6f9820Bind1(nueffecttex_s *tex) {
  if (tex) {
    const u32 *tuple = tex->sampler;
    if (PCDeviceSamplerInvalidation[1][0] != tuple[0] ||
        PCDeviceSamplerInvalidation[1][1] != tuple[1]) {
      PCGraphicsSetSamplerTuple(1, tuple);
    }
    PCDeviceSetTexture(1, tex->resource);
  } else {
    PCDeviceSetTexture(1, 0);
  }
}

static __forceinline f32 Unk6f9820Abs(f32 f) {
  u32 u = *(u32 *)&f;
  u &= 0x7fffffff;
  return *(f32 *)&u;
}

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
            g_unk029dcc28->f34 = ((u32)g_unkadf68c);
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
                            1.0f, blurSM1Program);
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
      FUN_006e7020((void **)g_unk029f3e2c);
      PCGraphicsBindStageTexture(0, g_unk029dcc08);
      d3dCore.FUN_0052bb00(0, 1, 0);
      d3dCore.FUN_0052b200();
    } else {
      BindBackBuffer6f9820();
      PCDeviceSetRenderState(0x1b, 0);
      FUN_006e7020((void **)g_unk029dcd84);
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
      FUN_006e7020((void **)g_unk029f3e54);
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

void Unk_InlineUser_006f9820(Unk6f9820Obj *obj, char skip_post) {
  FUN_006f9820(obj, skip_post);
}

// GLOBAL: LEGOBATMAN 0x009a1e74
void (**CurrentItemTable)(void *) =
    (void (**)(void *)) & PCDisplayItemHandlerPrefix;

// GLOBAL: LEGOBATMAN 0x009a2010
Unk006f1ff0Entry *g_unk009a2010 = (Unk006f1ff0Entry *)&g_unk029941f8;

struct DdMaterial {
  u8 pad0[0x40];
  u32 attribs_low : 16;
  u32 lighting : 2;
  u32 vertex_colour : 1;
  u32 attribs_high : 13;
  u8 pad44[0x99 - 0x44];
  u8 kind;
};
struct Unk7162f0Block {
  u32 d[27]; // starts with the camera matrix
};
void NuMtxCalcDebrisFaceOn(NUMTX *m);
void GetUnk7162f0(Unk7162f0Block *out);
struct DebrisChunk;
struct DebrisMaterial;
struct DebrisVertex;
struct ParticleChunk {
  i8 command;
  ParticleChunk *next;
};
struct Unk_VtObj2;
struct PartPacket_s;

// GLOBAL: LEGOBATMAN 0x00b097c8
extern NUMTX NuRndr_DebrisMtx;
// GLOBAL: LEGOBATMAN 0x029dcd0c
extern NUMTX *g_unk_029dcd0c; // NuRndr_DebrisRotMtxPtr
// GLOBAL: LEGOBATMAN 0x029dcd1c
extern i32 NuDebrisVertexBufferSize;
// GLOBAL: LEGOBATMAN 0x029dcd24
extern DebrisVertex *NuDebrisVertexData;
// GLOBAL: LEGOBATMAN 0x029dcd2c
extern DebrisPartHeader *NuDebrisLastHeader;
// GLOBAL: LEGOBATMAN 0x02996158
extern Unk_VtObj2 *NuDebrisVertexBuffers[];
union variptr_u;
extern variptr_u *NuDisplayListStreamCursor;

// from saga-pc nu2api/nu3d_pc_includes.cpp (NuRndrParticleGroup)
// FUNCTION: LEGOBATMAN 0x006fb1e0
void FUN_006fb1e0(void *chunks, void *header_p, DdMaterial *material, f32 time,
                  NUMTX *matrix, i32 particle_type, f32 a, f32 b, f32 c,
                  f32 near_clip) {
  DebrisPartHeader *header = (DebrisPartHeader *)header_p;
  ParticleChunk *chunk;
  ParticleChunk *data;
  i32 count;
  i32 done;
  i32 command;
  ParticleChunk *next;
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
    GetUnk7162f0((Unk7162f0Block *)&camera);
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
  chunk = (ParticleChunk *)chunks;
  data = (ParticleChunk *)chunks;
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
      Unk_006e40d0();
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

