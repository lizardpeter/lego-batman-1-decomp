#pragma once

// Variables of nu3d_pc_includes.cpp that other files use or that are one
// object. Names of the form f_<offset> are made up.

#include "../nucore/common.h"

// A pair of Direct3D shaders.
struct nushaderprogram_s {
  void *vertex; // 0x00
  void *pixel;  // 0x04
};
// The pair that is set in the device.
// GLOBAL: LEGOBATMAN 0x029dcbec
extern nushaderprogram_s g_curShaders;

typedef struct Unk_00b08080_s { // size 0x40
  u8 pad_0[0x40];
} Unk_00b08080_s;
// GLOBAL: LEGOBATMAN 0x00b08080
extern Unk_00b08080_s g_unk00b08080;

typedef struct Unk_00ad3b80_s { // size 0x10
  u32 f_0;                      // 0x0
  u32 f_4;                      // 0x4
  u32 f_8;                      // 0x8
  u32 f_c;                      // 0xc
} Unk_00ad3b80_s;
// GLOBAL: LEGOBATMAN 0x00ad3b80
extern Unk_00ad3b80_s g_unk00ad3b80;

typedef struct Unk_00b109c0_s { // size 0x10
  union {
    u8 f_0[16];   // 0x0
    u32 f_0_2[4]; // 0x0
    struct {
      u32 f_0_3; // 0x0
      u32 f_4;   // 0x4
      u32 f_8;   // 0x8
      u32 f_c;   // 0xc
    };
  };
} Unk_00b109c0_s;
// GLOBAL: LEGOBATMAN 0x00b109c0
extern Unk_00b109c0_s g_unk00b109c0;

typedef struct PcGeometryDistanceOrigin_vars { // size 0x10
  u32 f_0;                                     // 0x0
  u32 f_4;                                     // 0x4
  u32 f_8;                                     // 0x8
  u32 f_c;                                     // 0xc
} PcGeometryDistanceOrigin_vars;
// GLOBAL: LEGOBATMAN 0x0299659c
#ifdef __cplusplus
extern "C"
#endif
    extern PcGeometryDistanceOrigin_vars PcGeometryDistanceOrigin;

typedef struct Unk_00b10a18_s { // size 0xc0
  union {
    char f_0[112]; // 0x0
    struct {
      i32 f_0_2;     // 0x0
      i32 f_4;       // 0x4
      i32 f_8;       // 0x8
      i32 f_c;       // 0xc
      char f_10[96]; // 0x10
    };
    struct {
      u8 pad_0[0x14 - 0x0];
      i32 f_14;      // 0x14
      i32 f_18;      // 0x18
      i32 f_1c;      // 0x1c
      char f_20[80]; // 0x20
    };
    struct {
      u8 pad_0_[0x24 - 0x0];
      i32 f_24;      // 0x24
      i32 f_28;      // 0x28
      i32 f_2c;      // 0x2c
      char f_30[64]; // 0x30
    };
    struct {
      u8 pad_0__[0x34 - 0x0];
      i32 f_34;      // 0x34
      i32 f_38;      // 0x38
      i32 f_3c;      // 0x3c
      char f_40[48]; // 0x40
    };
    struct {
      u8 pad_0___[0x44 - 0x0];
      i32 f_44;      // 0x44
      i32 f_48;      // 0x48
      i32 f_4c;      // 0x4c
      char f_50[32]; // 0x50
    };
    struct {
      u8 pad_0____[0x54 - 0x0];
      i32 f_54;    // 0x54
      i32 f_58;    // 0x58
      i32 f_5c;    // 0x5c
      u8 f_60[16]; // 0x60
    };
    struct {
      u8 pad_0_____[0x64 - 0x0];
      i32 f_64; // 0x64
      i32 f_68; // 0x68
      i32 f_6c; // 0x6c
    };
    f32 v[7][4]; // 0x0
  };
  i32 f_70[8];  // 0x70
  i32 f_90[12]; // 0x90
} Unk_00b10a18_s;
// GLOBAL: LEGOBATMAN 0x00b10a18
extern Unk_00b10a18_s g_unk00b10a18;

struct Unk6e5cf0 {
  i32 enabled;
  i32 color;
  f32 f8, fc, f10, f14;
};
typedef struct Unk_009a18cc_s { // size 0x1c
  Unk6e5cf0 tex;                // 0x0
  union {
    f32 f_18; // 0x18
    i32 f18;  // 0x18
  };
} Unk_009a18cc_s;
// GLOBAL: LEGOBATMAN 0x009a18cc
extern Unk_009a18cc_s g_unk009a18cc;

// Variables of nu3d_pc_includes.cpp that other files use or that are one
// object. Names of the form f_<offset> are made up.

typedef struct Unk_00b111d8_s { // size 0x10
  u8 pad_0[0x10];
} Unk_00b111d8_s;
// GLOBAL: LEGOBATMAN 0x00b111d8
extern Unk_00b111d8_s g_unk00b111d8;

// GLOBAL: LEGOBATMAN 0x02973770
extern char DwaBlockTable[0x400];

typedef struct Unk_029dcc34_s { // size 0xc
  u8 pad_0[0xc];
} Unk_029dcc34_s;
// GLOBAL: LEGOBATMAN 0x029dcc34
extern Unk_029dcc34_s g_unk029dcc34;

typedef struct Unk_00b0bb00_s { // size 0x520
  u8 pad_0[0x520];
} Unk_00b0bb00_s;
// GLOBAL: LEGOBATMAN 0x00b0bb00
extern Unk_00b0bb00_s g_unk00b0bb00;

typedef struct RenderPostViewportPrefix_vars { // size 0x40
  u8 pad_0[0x30];
  f32 f_30; // 0x30
  f32 f_34; // 0x34
  f32 f_38; // 0x38
  f32 f_3c; // 0x3c
} RenderPostViewportPrefix_vars;
// GLOBAL: LEGOBATMAN 0x009a19e8
extern RenderPostViewportPrefix_vars RenderPostViewportPrefix;

// Variables of nu3d_pc_includes.cpp that other files use or that are one
// object. Names of the form f_<offset> are made up.

#include "../nu2api_types.h"

// GLOBAL: LEGOBATMAN 0x029dcd30
extern i32 NuDebrisFrameVertexCount;

// GLOBAL: LEGOBATMAN 0x029dcd34
extern struct NUPRIMVTX **g_NuPrim_StreamBufferPtr;

// GLOBAL: LEGOBATMAN 0x029dcd48
extern f32 NuPrimYBias;

// GLOBAL: LEGOBATMAN 0x029dcd54
extern i32 g_unk029dcd54;

typedef struct Unk_029f1920_s { // size 0x20
  i32 v[8];                     // 0x0
} Unk_029f1920_s;
// GLOBAL: LEGOBATMAN 0x029f1920
extern Unk_029f1920_s g_unk029f1920;

typedef struct g_movieGrabThreads_vars { // size 0x54
  i32 f_0;                               // 0x0
  u8 pad_4[0x50];
} g_movieGrabThreads_vars;
// GLOBAL: LEGOBATMAN 0x029f1ab0
extern g_movieGrabThreads_vars g_movieGrabThreads;

typedef struct vpCurrent_vars { // size 0x40
  union {
    NUVPCURRENT f_0; // 0x0
    struct {
      u8 pad1_0[0x8];
      i32 f_8;           // 0x8
      i32 f_c;           // 0xc
      f32 vpCurrentMinZ; // 0x10
      f32 f_14;          // 0x14
      f32 f_18;          // 0x18
      f32 f_1c;          // 0x1c
      u8 pad1_20[0x10];
      f32 f_30; // 0x30
      f32 f_34; // 0x34
      f32 f_38; // 0x38
      f32 f_3c; // 0x3c
    };
  };
} vpCurrent_vars;
// GLOBAL: LEGOBATMAN 0x029e3ae0
extern vpCurrent_vars vpCurrent;

// GLOBAL: LEGOBATMAN 0x009a1a74
extern f32 NuPrimYScale;

// GLOBAL: LEGOBATMAN 0x009a2080
extern f32 ClipOutcodeMinusOne[4];

// GLOBAL: LEGOBATMAN 0x009a20a0
extern f32 ClipFarLimits[4];

// Variables of nu3d_pc_includes.cpp that other files use or that are one
// object. Names of the form f_<offset> are made up.
