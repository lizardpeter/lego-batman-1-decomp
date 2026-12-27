#pragma once

// Variables of credits_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"

struct Unk508840Entry;
// GLOBAL: LEGOBATMAN 0x009ca160
extern i32 g_unk009ca160[8];

struct AILOCATOR_s;
// GLOBAL: LEGOBATMAN 0x009ca2dc
extern i32 g_unk009ca2dc[8];

struct nuinstanim_s;
typedef struct Unk_009c9ff0_s { // size 0x10
  union {
    i32 f_0[4]; // 0x0
    struct {
      nuinstanim_s *f_0_2; // 0x0
      nuinstanim_s *f_4;   // 0x4
    };
  };
} Unk_009c9ff0_s;
// GLOBAL: LEGOBATMAN 0x009c9ff0
extern Unk_009c9ff0_s g_unk009c9ff0;

typedef struct Arcade_PlayerKills_vars { // size 0x8
  union {
    i32 f_0[2]; // 0x0
    struct {
      i32 f_0_2; // 0x0
      i32 f_4;   // 0x4
    };
  };
} Arcade_PlayerKills_vars;
// GLOBAL: LEGOBATMAN 0x00aca440
extern Arcade_PlayerKills_vars Arcade_PlayerKills;

struct GameObject_s;
struct Unk0050db90Obj;
typedef struct Unk_009c9fd0_s { // size 0x20
  union {
    i32 f_0[8];             // 0x0
    GameObject_s *f_0_2[8]; // 0x0
    struct {
      GameObject_s *f_0_3; // 0x0
      Unk0050db90Obj *f_4; // 0x4
      GameObject_s *f_8;   // 0x8
    };
    Unk0050db90Obj *f_0_4; // 0x0
    char *f_0_5;           // 0x0
  };
} Unk_009c9fd0_s;
// GLOBAL: LEGOBATMAN 0x009c9fd0
extern Unk_009c9fd0_s g_unk009c9fd0;

typedef struct Unk_009c9f78_s { // size 0x48
  union {
    char f_0[0x48]; // 0x0
    struct {
      u8 pad1_0[0x36];
      i16 f_36; // 0x36
      i16 f_38; // 0x38
      i16 f_3a; // 0x3a
    };
  };
} Unk_009c9f78_s;
// GLOBAL: LEGOBATMAN 0x009c9f78
extern Unk_009c9f78_s g_unk009c9f78;

typedef struct Unk_009ca0e0_s { // size 0x48
  union {
    char f_0[0x48]; // 0x0
    struct {
      u8 pad1_0[0x36];
      i16 f_36; // 0x36
      i16 f_38; // 0x38
      i16 f_3a; // 0x3a
    };
  };
} Unk_009ca0e0_s;
// GLOBAL: LEGOBATMAN 0x009ca0e0
extern Unk_009ca0e0_s g_unk009ca0e0;

typedef struct Unk_009ca300_s { // size 0x48
  union {
    char f_0[72];          // 0x0
    nuhspecial_s f_0_2[6]; // 0x0
    nuhspecial_s f_0_3[6]; // 0x0
    struct {
      nuhspecial_s f_0_4; // 0x0
      nuhspecial_s f_c;   // 0xc
      nuhspecial_s f_18;  // 0x18
      char f_24[36];      // 0x24
    };
    struct {
      u8 pad2_0[0x24];
      nuhspecial_s f_24_2[3]; // 0x24
    };
    struct {
      u8 pad3_0[0x24];
      nuhspecial_s f_24_3; // 0x24
      nuhspecial_s f_30;   // 0x30
      nuhspecial_s f_3c;   // 0x3c
    };
  };
} Unk_009ca300_s;
// GLOBAL: LEGOBATMAN 0x009ca300
extern Unk_009ca300_s g_unk009ca300;

struct HubCharInfo;
struct LEVELDATA_s;
struct Unk4a8340Level;
typedef struct BatcaveLevels_vars { // size 0x18
  union {
    LEVELDATA_s *f_0[6]; // 0x0
    struct {
      HubCharInfo *f_0_2;  // 0x0
      void *f_4;           // 0x4
      HubCharInfo *f_8;    // 0x8
      Unk4a8340Level *f_c; // 0xc
      char *f_10;          // 0x10
      HubCharInfo *f_14;   // 0x14
    };
    Unk4a8340Level *f_0_3; // 0x0
    void *f_0_4;           // 0x0
  };
} BatcaveLevels_vars;
// GLOBAL: LEGOBATMAN 0x009ca7a4
extern BatcaveLevels_vars BatcaveLevels;

typedef struct Unk_0093f4f8_s { // size 0x4c
  u8 pad_0[0x4c];
} Unk_0093f4f8_s;
// GLOBAL: LEGOBATMAN 0x0093f4f8
extern Unk_0093f4f8_s g_unk0093f4f8;

typedef struct Unk_0093fa28_s { // size 0x28
  u8 pad_0[0x10];
  f32 f_10; // 0x10
  u8 pad_14[0x14];
} Unk_0093fa28_s;
// GLOBAL: LEGOBATMAN 0x0093fa28
extern Unk_0093fa28_s g_unk0093fa28;
