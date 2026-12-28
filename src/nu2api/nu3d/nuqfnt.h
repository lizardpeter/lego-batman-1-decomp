#pragma once
// Fonts. Layouts from saga-pc nu2api/nu3d/nuqfnt.h (TCS), checked against LB1.

#include "../nucore/common.h"
#include "../numath/numtx.h"
#include "nu3d_types.h"

typedef struct vufntchar_s { // size 0xc
  union {
    f32 x; // 0x0
    u32 a; // 0x0
  };
  union {
    f32 y; // 0x4
    u32 b; // 0x4
  };
  f32 width; // 0x8
} VUFNTCHAR;

struct numtl_s;

typedef struct nuqfnt_render_data_s { // size 0x58
  u32 colour;                         // 0x00
  f32 x;                              // 0x04
  f32 y;                              // 0x08
  f32 z;                              // 0x0c
  NUMTX matrix;                       // 0x10
  f32 x_scale;                        // 0x50
  f32 y_scale;                        // 0x54
} NUQFNT_RENDER_DATA;

struct vufntchar_s;
struct vucharidx_s;
struct vufntchar_s;
struct vufnt_s { // size 0x4c
  u8 pad_0[0x6 - 0x0];
  u16 flags;                                  // 0x6
  i32 size;                                   // 0x8
  i32 glyph_count;                            // 0xc
  i32 unicode_count;                          // 0x10
  f32 height;                                 // 0x14
  f32 baseline;                               // 0x18
  f32 space_width;                            // 0x1c
  i32 mode;                                   // 0x20
  f32 ic_gap;                                 // 0x24
  void *legacy_font;                          // 0x28
  f32 *x_scale;                               // 0x2c
  f32 *y_scale;                               // 0x30
  VUFNTCHAR *glyphs;                          // 0x34
  VUCHARIDX *unicode_map;                     // 0x38
  void *hdr;                                  // 0x3c
  struct numtl_s *material;                   // 0x40
  u32 *color_abgr;                            // 0x44
  struct nuqfnt_render_data_s *platform_data; // 0x48
};
typedef struct vufnt_s VUFNT;
