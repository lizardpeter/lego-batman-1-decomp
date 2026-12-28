#pragma once

#include "nu3d/nu3d_includes_vars.h"
#include "nucore/common.h"

struct numtl_s;
struct nushadermtldesc_s;

struct PC_NATIVE_DEBUG_HEADER;
// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_HEADER { // size 0xa4
  i32 first;                            // 0x00
  i32 second;                           // 0x04
  i32 third;                            // 0x08
  i32 font_size;                        // 0x0c
  char label[128];                      // 0x10
  u32 shadow_colour;                    // 0x90
  u32 face_colour;                      // 0x94
  u32 high_colour;                      // 0x98
  u32 low_colour;                       // 0x9c
  u32 inner_colour;                     // 0xa0
} PC_NATIVE_DEBUG_HEADER;
// TCS layout, from saga-pc nu2api/nuerror_gen.h
typedef struct PC_NATIVE_DEBUG_VERTEX { // size 0x14
  f32 x;                                // 0x00
  f32 y;                                // 0x04
  f32 z;                                // 0x08
  f32 w;                                // 0x0c
  u32 colour;                           // 0x10
} PC_NATIVE_DEBUG_VERTEX;
struct CNuConsole {
  u8 active;        // 0x0
  u8 debug_enabled; // 0x1
  u8 pad_2[0x4 - 0x2];
  i32 cursor_x;   // 0x4
  i32 cursor_y;   // 0x8
  i32 line_count; // 0xc
  union {
    struct {
      i32 i10;         // 0x10
      i32 i14;         // 0x14
      i32 i18;         // 0x18
      i32 font_size;   // 0x1c
      char font[0x80]; // 0x20
      u32 colours[5];  // 0xa0
    };
    PC_NATIVE_DEBUG_HEADER header; // 0x10
  };
  union {
    i32 *pb4;                               // 0xb4
    PC_NATIVE_DEBUG_HEADER *current_header; // 0xb4
  };
  f32 fb8;                             // 0xb8
  f32 fbc;                             // 0xbc
  f32 fc0;                             // 0xc0
  f32 fc4;                             // 0xc4
  PC_NATIVE_DEBUG_VERTEX vertices[54]; // 0xc8
  union {
    void *output; // 0x500
    i32 log_file; // 0x500
  };
  u8 output_enabled; // 0x504
  u8 pad_505[0x508 - 0x505];

  CNuConsole();
  ~CNuConsole();
  void SendError(char *fmt, ...);
  void SendDebugText(char *fmt, ...);
  void ExitNow(char *fmt, ...);
  void SendWarning(char *fmt, ...);
  void SendD3DWarning(long hr, char *fmt, ...);
  void FUN_0052e580();
  void FUN_0052e8e0();
  void Initialize();
  void FUN_0052e540();
  void InitializeHeader();
  void UpdateGeometry();
  void Shutdown();
  CNuConsole *DebugState();
  void SetDebugEnabled(u8 value);
};

typedef struct PC_VIEWPORT { // size 0x18
  u32 x;                     // 0x00
  u32 y;                     // 0x04
  u32 width;                 // 0x08
  u32 height;                // 0x0c
  f32 min_z;                 // 0x10
  f32 max_z;                 // 0x14
} PC_VIEWPORT;

struct Unk693340Desc;
struct numtl_s;
struct ShaderMtlDescFilter {
  union {
    Unk693340Desc *desc; // 0x0
    i32 p0;              // 0x0
  };
  union {
    numtl_s *mtl; // 0x4
    i32 p1;       // 0x4
  };
  i32 f8; // 0x8
  i32 a;  // 0xc
  union {
    struct {
      u8 b10; // 0x10
      u8 b11; // 0x11
      u8 b12; // 0x12
      u8 b13; // 0x13
    };
    i32 p4; // 0x10
  };
  union {
    struct {
      u8 b14; // 0x14
      u8 b15; // 0x15
      u8 b16; // 0x16
      u8 b17; // 0x17
    };
    i32 p5; // 0x14
  };
  union {
    u8 b18; // 0x18
    i32 p6; // 0x18
  };
  i32 b; // 0x1c
  ShaderMtlDescFilter(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a,
                      i32 b) {
    FUN_00693340(desc, mtl, a, b);
  }
  void FUN_00693340(nushadermtldesc_s const *desc, numtl_s const *mtl, i32 a,
                    i32 b);
};

typedef struct nuvpcurrent_s { // size 0x40

  union { // size 0x18
    PC_VIEWPORT viewport;

    struct {      // size 0x18
      i32 x;      // 0x00
      i32 y;      // 0x04
      i32 width;  // 0x08
      i32 height; // 0x0c
      f32 min_z;  // 0x10
      f32 max_z;  // 0x14
    };
  }; // 0x00

  f32 center_x;           // 0x18
  f32 center_y;           // 0x1c
  f32 clip_min_x;         // 0x20
  f32 clip_min_y;         // 0x24
  f32 clip_max_x;         // 0x28
  f32 clip_max_y;         // 0x2c
  f32 projection_scale_x; // 0x30
  f32 projection_scale_y; // 0x34
  f32 scissor_scale_x;    // 0x38
  f32 scissor_scale_y;    // 0x3c
} NUVPCURRENT;

struct numtx_s;
struct nuvec_s;
struct vufnt_s;
typedef double f64;
typedef float f32;
typedef struct numtx_s NUMTX;
typedef struct nuvec_s NUVEC;
typedef struct vufnt_s VUFNT;

// GLOBAL: LEGOBATMAN 0x009696f0
extern NUMTX numtx_identity;
extern NUVEC NuPortalWorldCamera;
extern VUFNT *system_qfont;
extern f32 g_unk029f3d6c;
