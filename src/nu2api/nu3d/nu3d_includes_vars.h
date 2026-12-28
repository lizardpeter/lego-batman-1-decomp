#pragma once

// Variables of nu3d_includes.cpp that other files use or that are
// one object. Names of the form f_<offset> are made up.

#include "../nucore/common.h"

// GLOBAL: LEGOBATMAN 0x02a109e0
extern f32 g_unk02a109e0[16];

// Variables of nu3d_includes.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

typedef struct Unk_009a74a0_s { // size 0x80
  u8 pad_0[0x80];
} Unk_009a74a0_s;
// GLOBAL: LEGOBATMAN 0x009a74a0
extern Unk_009a74a0_s g_unk009a74a0;

typedef struct Unk_009a7520_s { // size 0x80
  u8 pad_0[0x80];
} Unk_009a7520_s;
// GLOBAL: LEGOBATMAN 0x009a7520
extern Unk_009a7520_s g_unk009a7520;

// Variables of nu3d_includes.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

typedef struct Unk_029f2b30_s { // size 0x25c
  i32 f_0;                      // 0x0
  i32 NuRndrFxClearFlags;       // 0x4
  i32 f_8;                      // 0x8
  i32 f_c;                      // 0xc
  f32 f_10;                     // 0x10
  f32 f_14;                     // 0x14
  f32 f_18;                     // 0x18
  f32 f_1c;                     // 0x1c
  f32 f_20;                     // 0x20
  i32 f_24;                     // 0x24
  i32 f_28;                     // 0x28
  u8 pad_2c[0x38 - 0x2c];
  i32 ShadowDirty; // 0x38
  int f_3c;        // 0x3c
  f32 f_40;        // 0x40
  u8 pad_44[0x4c - 0x44];
  i32 f_4c; // 0x4c
  i32 f_50; // 0x50
  i32 f_54; // 0x54
  u8 pad_58[0xc4 - 0x58];
  i32 f_c4; // 0xc4
  u8 pad_c8[0xe0 - 0xc8];
  i32 f_e0; // 0xe0
  i32 f_e4; // 0xe4
  u8 pad_e8[0x174 - 0xe8];
  i32 f_174; // 0x174
  i32 f_178; // 0x178
  u8 pad_17c[0x238 - 0x17c];
  i32 f_238; // 0x238
  u8 pad_23c[0x254 - 0x23c];
  i32 f_254; // 0x254
  i32 f_258; // 0x258
} Unk_029f2b30_s;
// GLOBAL: LEGOBATMAN 0x029f2b30
extern Unk_029f2b30_s g_unk029f2b30;

// Variables of nu3d_includes.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

typedef struct Unk_029e6960_s { // size 0x71c0
  u8 pad_0[0x71c0];
} Unk_029e6960_s;
// GLOBAL: LEGOBATMAN 0x029e6960
extern Unk_029e6960_s g_unk029e6960;

typedef struct Unk_00b109a8_s { // size 0x18
  u16 SceneVideoResourcesPC;    // 0x0
  u8 pad_2[0x2];
  void **f_4; // 0x4
  u16 f_8;    // 0x8
  u8 pad_a[0x2];
  void **f_c; // 0xc
  u8 pad_10[0x4];
  i32 *f_14; // 0x14
} Unk_00b109a8_s;
// GLOBAL: LEGOBATMAN 0x00b109a8
extern Unk_00b109a8_s g_unk00b109a8;

// GLOBAL: LEGOBATMAN 0x009a1e70
extern i32 g_unk009a1e70;

// Variables of nu3d_includes.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

// GLOBAL: LEGOBATMAN 0x029edb20
extern i32 NuQFntModeStack[16];

// GLOBAL: LEGOBATMAN 0x029f3f38
extern u32 NuQFntMode;

// GLOBAL: LEGOBATMAN 0x029f3f40
extern i32 NuQFntModeStackIndex;

struct DynLight738df0;
typedef struct Unk_029e6380_s { // size 0x88
  union {
    DynLight738df0 *nuspecial_shadow_manager; // 0x0
    void *nuspecial_shadow_manager_2;         // 0x0
  };
  union {
    void *f_4[33]; // 0x4
    struct {
      u8 pad1_4[0x80];
      i32 f_84; // 0x84
    };
  };
} Unk_029e6380_s;
// GLOBAL: LEGOBATMAN 0x029e6380
extern Unk_029e6380_s g_unk029e6380;

struct DynItem732a40;
struct Unk6eaf10;
struct PartScene_s;
struct RndrListState;
struct Unk006f16d0Cmd;
typedef struct Unk_029f44d0_s { // size 0x44
  union {
    u8 f_0[68]; // 0x0
    struct {
      PartScene_s *scene; // 0x0
      i32 material_id;    // 0x4
      Unk6eaf10 *f_8;     // 0x8
      u8 pad_c[0x10 - 0xc];
      DynItem732a40 *f_10;  // 0x10
      DynItem732a40 *f_14;  // 0x14
      u8 *dynamic_geometry; // 0x18
      u8 pad_1c[0x24 - 0x1c];
      u8 *items; // 0x24
    };
    struct {
      u8 pad_0[0x8 - 0x0];
      RndrListState *state; // 0x8
      u8 pad_c_[0x14 - 0xc];
      Unk006f16d0Cmd *mtl_last; // 0x14
    };
  };
} Unk_029f44d0_s;

// GLOBAL: LEGOBATMAN 0x009696a0
extern u32 g_unk009696a0[4];

// 16-byte display-list item.
struct DynItem732a40 {
  u8 type;
  u8 id;
  u8 *next; // 0x04
  u32 pad8[2];
};
// Display-list special material, saga NUDISPLAYLISTSPECIAL.
struct DynList732a40 {
  void *scene;     // 0x00
  i32 material_id; // 0x04
  u32 pad8;
  DynItem732a40 *mtl_item; // 0x0c
  u32 pad10[2];
  DynItem732a40 *dynamic_geometry; // 0x18
};

// Variables of nu3d_includes.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

typedef struct global_reflect_vars { // size 0x84
  u8 pad_0[0x84];
} global_reflect_vars;
// GLOBAL: LEGOBATMAN 0x029f3390
extern global_reflect_vars global_reflect;

typedef struct Unk_009a6ed0_s { // size 0x40
  u8 pad_0[0x40];
} Unk_009a6ed0_s;
// GLOBAL: LEGOBATMAN 0x009a6ed0
extern Unk_009a6ed0_s g_unk009a6ed0;

typedef struct Unk_009a6f50_s { // size 0x80
  u8 f_0[128];                  // 0x0
} Unk_009a6f50_s;
// GLOBAL: LEGOBATMAN 0x009a6f50
extern Unk_009a6f50_s g_unk009a6f50;

typedef struct Unk_009a7150_s { // size 0x40
  u8 pad_0[0x40];
} Unk_009a7150_s;
// GLOBAL: LEGOBATMAN 0x009a7150
extern Unk_009a7150_s g_unk009a7150;

// Variables of nu3d_includes.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../numath/nuplane.h"

// GLOBAL: LEGOBATMAN 0x029f1d00
extern NUPLANE NuPortalNearPlane;

// GLOBAL: LEGOBATMAN 0x029f4004
extern i32 g_unk029f4004;

// GLOBAL: LEGOBATMAN 0x009a7214
extern i32 PCPortalsEnabled;

// Variables of nu3d_includes.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

typedef struct Unk_009a7220_s { // size 0x40
  u8 pad_0[0x40];
} Unk_009a7220_s;
// GLOBAL: LEGOBATMAN 0x009a7220
extern Unk_009a7220_s g_unk009a7220;

// Variables of nu3d_includes.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

// GLOBAL: LEGOBATMAN 0x00b0bab8
extern i32 NuPrimCoordSystemStack[16];

typedef struct Unk_029ee7f0_s { // size 0x50
  iptr f_0;                     // 0x0
  f32 f_4;                      // 0x4
  f32 f_8;                      // 0x8
  f32 f_c;                      // 0xc
  f32 f_10;                     // 0x10
  u8 pad_14[0x3c];
} Unk_029ee7f0_s;
// GLOBAL: LEGOBATMAN 0x029ee7f0
extern Unk_029ee7f0_s g_unk029ee7f0;

struct DynList732a40;
struct numtl_s;
typedef struct Unk_029f441c_s { // size 0x90
  union {
    char f_0[144]; // 0x0
    struct {
      u8 pad1_0[0x8];
      DynItem732a40 *f_8; // 0x8
      u8 pad1_c[0x40];
      u32 f_4c;             // 0x4c
      numtl_s **f_50;       // 0x50
      DynList732a40 **f_54; // 0x54
      u8 pad1_58[0x8];
      i32 f_60; // 0x60
      u8 pad1_64[0x10];
      unsigned int f_74; // 0x74
      u8 pad1_78[0x4];
      int f_7c; // 0x7c
    };
  };
} Unk_029f441c_s;

struct nudisplay_list_s;
struct numtl_s;
struct Unk7216d0Node;
// What saga calls NUDISPLAYLISTMANAGER: the scenes to draw, and the materials
// that were made or deleted since the last frame.
typedef struct Unk_029f4018_s { // size 0x518
  i32 PCDisplaySceneList;       // 0x000
  nudisplay_list_s *f_4[256];   // 0x004
  Unk_029f441c_s f_404;         // 0x404
  i32 new_material_count;       // 0x494
  numtl_s **new_materials;      // 0x498
  u32 deleted_material_count;   // 0x49c
  numtl_s **deleted_materials;  // 0x4a0
  u8 *material_used;            // 0x4a4
  int default_sort_flags;       // 0x4a8
  uptr material_buffer;         // 0x4ac
  uptr material_buffer_end;     // 0x4b0
  u8 *material_buffers_used;    // 0x4b4
  Unk_029f44d0_s f_4b8;         // 0x4b8
  char f_4fc[20];               // 0x4fc
  i32 sort_count;               // 0x510
  Unk7216d0Node *sort_list;     // 0x514
} Unk_029f4018_s;
// GLOBAL: LEGOBATMAN 0x029f4018
extern Unk_029f4018_s g_unk029f4018;

// The camera's clip planes, as six tables: the two sets of side planes at 0 and
// 16, the near and far ones at 32, and the first two's absolute values at 52
// and 68.
// GLOBAL: LEGOBATMAN 0x029e3c70
extern f32 g_unk029e3c70[84];

// The frame's scenes, each a copy of g_unk029f2b30 when it ended.
// GLOBAL: LEGOBATMAN 0x029e3dc0
extern Unk_029f2b30_s g_unk029e3dc0[16];
