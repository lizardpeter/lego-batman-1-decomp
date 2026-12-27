#pragma once

// Variables of levels_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"

typedef struct Unk_009cec0c_s { // size 0x10
  u8 pad_0[0x10];
} Unk_009cec0c_s;
// GLOBAL: LEGOBATMAN 0x009cec0c
extern Unk_009cec0c_s g_unk009cec0c;

typedef struct g_fa0_vars { // size 0x20
  i32 f_0[8];               // 0x0
} g_fa0_vars;
// GLOBAL: LEGOBATMAN 0x009ca128
extern g_fa0_vars g_fa0;

struct GIZMO_s;
struct VehiclePadObstacle;
typedef struct Unk_009ca180_s { // size 0x30
  union {
    i32 f_0[12]; // 0x0
    struct {
      GIZMO_s *f_0_2;          // 0x0
      VehiclePadObstacle *f_4; // 0x4
    };
  };
} Unk_009ca180_s;
// GLOBAL: LEGOBATMAN 0x009ca180
extern Unk_009ca180_s g_unk009ca180;

struct GIZMOBLOWUP_s;
struct Unk5081e0Blowup;
typedef struct Unk_009ca23c_s { // size 0x20
  union {
    i32 f_0[8];              // 0x0
    GIZMOBLOWUP_s *f_0_2[8]; // 0x0
    struct {
      GIZMOBLOWUP_s *f_0_3; // 0x0
      u8 pad1_4[0x8];
      Unk5081e0Blowup *f_c; // 0xc
    };
  };
} Unk_009ca23c_s;
// GLOBAL: LEGOBATMAN 0x009ca23c
extern Unk_009ca23c_s g_unk009ca23c;

struct Unk510930Obj;
typedef struct Unk_009ced8c_s { // size 0x28
  u8 pad_0[0x8];
  Unk510930Obj *f_8; // 0x8
  u8 pad_c[0x1c];
} Unk_009ced8c_s;
// GLOBAL: LEGOBATMAN 0x009ced8c
extern Unk_009ced8c_s g_unk009ced8c;

typedef struct Unk_009cede8_s { // size 0x28
  u8 pad_0[0x8];
  Unk510930Obj *f_8; // 0x8
  u8 pad_c[0x1c];
} Unk_009cede8_s;
// GLOBAL: LEGOBATMAN 0x009cede8
extern Unk_009cede8_s g_unk009cede8;

typedef struct Unk_009cefbc_s { // size 0x28
  u8 pad_0[0x8];
  Unk510930Obj *f_8; // 0x8
  u8 pad_c[0x1c];
} Unk_009cefbc_s;
// GLOBAL: LEGOBATMAN 0x009cefbc
extern Unk_009cefbc_s g_unk009cefbc;

typedef struct Unk_009ce9a0_s { // size 0x40
  u8 pad_0[0x30];
  f32 f_30; // 0x30
  f32 f_34; // 0x34
  f32 f_38; // 0x38
  u8 pad_3c[0x4];
} Unk_009ce9a0_s;
// GLOBAL: LEGOBATMAN 0x009ce9a0
extern Unk_009ce9a0_s g_unk009ce9a0;

struct GIZAIMESSAGE_s;
struct Unk00503f10View;
typedef struct Unk_009ca264_s { // size 0x20
  union {
    i32 f_0[8]; // 0x0
    struct {
      GIZAIMESSAGE_s *f_0_2; // 0x0
      Unk00503f10View *f_4;  // 0x4
      GIZAIMESSAGE_s *f_8;   // 0x8
      GIZAIMESSAGE_s *f_c;   // 0xc
      GIZAIMESSAGE_s *f_10;  // 0x10
    };
  };
} Unk_009ca264_s;
// GLOBAL: LEGOBATMAN 0x009ca264
extern Unk_009ca264_s g_unk009ca264;

struct AILOCATORSET_s;
struct GameObject_s;
struct NuDynamicLight;
typedef struct Unk_009cec88_s { // size 0x70
  u8 pad_0[0xc];
  f32 f_c;              // 0xc
  i32 f_10;             // 0x10
  GameObject_s *f_14;   // 0x14
  nuhspecial_s f_18;    // 0x18
  nuhspecial_s f_24;    // 0x24
  AILOCATORSET_s *f_30; // 0x30
  AILOCATORSET_s *f_34; // 0x34
  GIZAIMESSAGE_s *f_38; // 0x38
  GIZAIMESSAGE_s *f_3c; // 0x3c
  GIZAIMESSAGE_s *f_40; // 0x40
  u8 pad_44[0x10];
  f32 f_54; // 0x54
  f32 f_58; // 0x58
  u8 pad_5c[0x4];
  GIZMOBLOWUP_s *f_60[3]; // 0x60
  NuDynamicLight *f_6c;   // 0x6c
} Unk_009cec88_s;
// GLOBAL: LEGOBATMAN 0x009cec88
extern Unk_009cec88_s g_unk009cec88;

// Whether each of the two players is in the menu, then whether each has made a
// selection. Name made up. Without a size as in the original: VC8 reads
// neighbouring bytes of an array of known size at once.
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 HubMissionActive[];
