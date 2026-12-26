#pragma once

#include "../../nucore/common.h"

struct IDirect3DSurface9;
struct nueffecttex_s;

// PC_EFFECT_SURFACE is the saga-pc name. The registry slot at 0x18 and
// alignment bring the size to 0x1c. The attachment at 0x029ddd94 ends
// where the post-filter shader cache begins (0x029dddb0).
struct PC_EFFECT_SURFACE {
  nueffecttex_s *texture;     // 0x00
  u8 owns_texture;            // 0x04
  IDirect3DSurface9 *surface; // 0x08
  u16 level;                  // 0x0c
  u16 unknown_0e;
  u32 face;           // 0x10
  u16 width;          // 0x14
  u16 height;         // 0x16
  i16 registry_index; // 0x18

  PC_EFFECT_SURFACE();
  ~PC_EFFECT_SURFACE();
  void Reset();
  void AttachTex2D(nueffecttex_s *tex, u32 level, char owns);
  static void ReleaseResources();
  static void RestoreResources();
  u16 GetWidth();
  u16 GetHeight();
  void CopyFrom(PC_EFFECT_SURFACE *source);
};

extern PC_EFFECT_SURFACE *PcSurfaceRegistry[256];
extern PC_EFFECT_SURFACE g_unk029ddd94;
extern PC_EFFECT_SURFACE g_unk029dddd0;
