// nu2api/nu3d, file unknown (just before NuMovieGrab_PC.cpp): NuEdgeAAFilter's
// texture resources (RTTI vtable 0x898334, slots 3 and 4).

#include "../nucore/common.h"
#include "nu3d_types.h"
#include "nutex.h"

#include "../../batman/cnuconsole_unk_api.h"
#include "../../batman/pc/d3dCore.h"
#include "../nucore/pc/nufile_pc_api.h"
#include "../nuwin32/d3dCalls_unk_api.h"
#include "pc/effectsurface.h"
#include "pc/nutex_pc_api.h"

struct NuPostFilterGen {
  virtual ~NuPostFilterGen();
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

struct NuMainFilterGen : NuPostFilterGen {
  virtual void destroyResources();
};

struct NuMainFilter : NuMainFilterGen {
  virtual void destroyResources();
};

struct NuDeferredFilterGen : NuPostFilterGen {
  virtual void destroyTextureResources();
};

struct NuDeferredFilter : NuDeferredFilterGen {
  virtual void destroyTextureResources();
};

struct NuSpeedBlurFilter : NuPostFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
};

struct NuEdgeAAFilterGen : NuPostFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
};

struct NuEdgeAAFilter : NuEdgeAAFilterGen {
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();

  PC_EFFECT_SURFACE attachment; // 0x0c
};

extern i32 g_unk009a18e8;
extern i32 g_unk009a18ec;

// FUNCTION: LEGOBATMAN 0x006e83b0
void FUN_006e83b0(u32 width, u32 height) {
  u32 w = width < 0x200 ? width : 0x200;
  (*(u32 *)&g_unk009a18e8) = w;
  u32 h = height < 0x200 ? height : 0x200;
  (*(u32 *)&g_unk009a18ec) = h;
  if (g_d3dCoreGrab.caps_10.TextureCaps & 2 ||
      g_d3dCoreGrab.caps_10.TextureCaps & 0x100) {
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
  PCGraphicsResizeEffectTexture(g_unk029dcc08, ((u32)g_unk009a18e8),
                                ((u32)g_unk009a18ec), -1);
  PCGraphicsResizeEffectTexture(g_unk029dcc0c, width, height, -1);
}

// FUNCTION: LEGOBATMAN 0x006e84a0
void FUN_006e84a0() { g_d3dCoreGrab.FUN_0052b200(); }

// FUNCTION: LEGOBATMAN 0x006e84b0
void FUN_006e84b0() { g_d3dCoreGrab.DrawGrid(); }

// FUNCTION: LEGOBATMAN 0x006e84c0
void FUN_006e84c0(char flag) { g_d3dCoreGrab.FUN_0052b2f0(flag); }

// FUNCTION: LEGOBATMAN 0x006e84d0
void FUN_006e84d0(char flag) { g_d3dCoreGrab.FUN_0052b3f0(flag); }

// FUNCTION: LEGOBATMAN 0x006e84e0
void FUN_006e84e0(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth,
                  char flag) {
  g_d3dCoreGrab.FUN_0052b470(mtx, fov, width, depth, farDepth, flag);
}

// FUNCTION: LEGOBATMAN 0x006e8520
void Unk_006e8520(void) { Unk_006e40d0(); }

// FUNCTION: LEGOBATMAN 0x006e8530
void Unk_006e8530(void) { Unk_006e40d0(); }

struct Unk006e8540Obj {
  char pad0[0x54];
  u8 flags[1]; // 0x54
  u8 Unk_006e8540(i32 i);
};

// FUNCTION: LEGOBATMAN 0x006e8540
u8 Unk006e8540Obj::Unk_006e8540(i32 i) { return flags[i]; }

extern char NuPostFilterGen_vtable[];

// FUNCTION: LEGOBATMAN 0x006e8550
void __fastcall Unk_006e8550(void **self) { *self = NuPostFilterGen_vtable; }

// FUNCTION: LEGOBATMAN 0x006e8560
void NuMainFilter::destroyResources() { NuMainFilterGen::destroyResources(); }

// FUNCTION: LEGOBATMAN 0x006e8570
void __stdcall Unk_006e8570(int a, int b) {}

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

extern i32 g_unk00adf68c;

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
      texture->f30 = g_unk00adf68c;
  }
}

// FUNCTION: LEGOBATMAN 0x006e86a0
void PC_EFFECT_SURFACE::CopyFrom(PC_EFFECT_SURFACE *source) {
  bool resize = width != source->width || height != source->height;
  PCDeviceStretchRect(source->surface, 0, surface, 0,
                      resize ? D3DTEXF_LINEAR : D3DTEXF_NONE);
}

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

// GLOBAL: LEGOBATMAN 0x029dcc14
extern i32 g_unk029dcc14;
// GLOBAL: LEGOBATMAN 0x029dcc18
extern i32 g_unk029dcc18;
struct Unk006fe540Shaders;
// GLOBAL: LEGOBATMAN 0x029f3e88
extern Unk006fe540Shaders *g_unk029f3e88;

// FUNCTION: LEGOBATMAN 0x006e87e0
void Unk_006e87e0(bool flag) {
  if (flag)
    (*(i32 *)&g_unk029f3e88) = g_unk029dcc18;
  else
    (*(i32 *)&g_unk029f3e88) = g_unk029dcc14;
}

// GLOBAL: LEGOBATMAN 0x00897c00
extern i32 g_unk00897c00;
// GLOBAL: LEGOBATMAN 0x008510f4
extern const f32 g_unk008510f4;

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

struct Unk6ff9c0Obj {
  char pad0[0xc];
  nueffecttex_s *t0c;
  nueffecttex_s *t10;
  char pad14[0xc];
  nueffecttex_s *slot[8];
  void FUN_006e8810(i32, i32);
};

// FUNCTION: LEGOBATMAN 0x006e8800
void NuDeferredFilter::destroyTextureResources() {
  NuDeferredFilterGen::destroyTextureResources();
}

// FUNCTION: LEGOBATMAN 0x006e8810
void Unk6ff9c0Obj::FUN_006e8810(i32, i32) {
  i32 i;
  if (g_d3dCoreGrab.f750 != 0) {
    for (i = 0; i < g_unk00897c00; i++) {
      if (slot[2 + i] != 0)
        Unk6e8810ReleaseTex(slot[2 + i]);
    }
    if (slot[0] != 0)
      Unk6e8810ReleaseTex(slot[0]);
  } else {
    for (i = 0; i < g_unk00897c00; i++) {
      if (slot[i] != 0)
        Unk6e8810ReleaseTex(slot[i]);
    }
    if (slot[2] != 0)
      Unk6e8810ReleaseTex(slot[2]);
  }
  if (t0c != 0 && (void *)t0c != (void *)g_unk029dcc08)
    Unk6e8810ReleaseTex(t0c);
  if (t10 != 0 && (void *)t10 != (void *)g_unk029dcc08)
    Unk6e8810ReleaseTex(t10);
}

// FUNCTION: LEGOBATMAN 0x006e8c80
void NuSpeedBlurFilter::initTextureResources(i32 width, i32 height) {}

// FUNCTION: LEGOBATMAN 0x006e8c90
void NuSpeedBlurFilter::destroyTextureResources() {}

// FUNCTION: LEGOBATMAN 0x006e8ca0
void __stdcall Unk_006e8ca0(int, int) {}

// FUNCTION: LEGOBATMAN 0x006e8cb0
void __fastcall Unk_006e8cb0(void **self) { *self = NuPostFilterGen_vtable; }

// FUNCTION: LEGOBATMAN 0x006e8cc0
void __stdcall Unk_006e8cc0(int, int) {}

// FUNCTION: LEGOBATMAN 0x006e8cd0
void Unk_006e8cd0(void) {}

// FUNCTION: LEGOBATMAN 0x006e8ce0
void __stdcall Unk_006e8ce0(int, int) {}

// FUNCTION: LEGOBATMAN 0x006e8cf0
void __fastcall Unk_006e8cf0(void **self) { *self = NuPostFilterGen_vtable; }

#include <math.h>
#include <stdlib.h>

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

// A 64x64 BGRA image of random unit vectors (x, y in b, g, noise in r).
struct Unk006e8d00Obj {
  char pad0[0x14];
  i32 divisor; // 0x14
  void Unk006e8d00(i32 a, i32 b);
};

// FUNCTION: LEGOBATMAN 0x006e8d00
void Unk006e8d00Obj::Unk006e8d00(i32 a, i32 b) {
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
    f32 angle = r * (f64)6.2831855f / 32767.0 / divisor;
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
void Unk_006e8ea0(void) {}

// FUNCTION: LEGOBATMAN 0x006e8eb0
void __stdcall Unk_006e8eb0(i32 a, i32 b) {}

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
void __stdcall Unk_006e8f10(i32 a, i32 b) {}
