#pragma once

// Variables of hub_unk.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

// GLOBAL: LEGOBATMAN 0x009cd8bc
#ifdef __cplusplus
extern "C"
#endif
    extern i16 g_unk009cd8bc;

// GLOBAL: LEGOBATMAN 0x009cda70
#ifdef __cplusplus
extern "C"
#endif
    extern i16 g_unk009cda70;

typedef struct Unk_009c911c_s { // size 0x8
  union {
    i32 f_0[2]; // 0x0
    struct {
      u8 pad1_0[0x4];
      i32 f_4; // 0x4
    };
  };
} Unk_009c911c_s;
// GLOBAL: LEGOBATMAN 0x009c911c
extern Unk_009c911c_s g_unk009c911c;

// What the two players chose in the menu (MakeMenuPacket fills it).
typedef struct HubFreePlayModel_vars { // size 0x8
  union {
    i16 f_0[2];   // 0x0, their characters
    u16 f_0_2[2]; // 0x0
    struct {
      u16 f_0_3; // 0x0
      u16 f_2;   // 0x2
    };
  };
  u8 active[2];   // 0x4, whether each is in the menu
  u8 selected[2]; // 0x6, whether each has made a selection
} HubFreePlayModel_vars;
// GLOBAL: LEGOBATMAN 0x00aca814
extern HubFreePlayModel_vars HubFreePlayModel;

typedef struct LevLock_vars { // size 0x10
  union {
    u8 f_0[16];   // 0x0
    i32 f_0_2[4]; // 0x0
    struct {
      u8 f_0_3; // 0x0
      u8 f_1;   // 0x1
      u8 f_2;   // 0x2
      u8 f_3;   // 0x3
      u8 f_4;   // 0x4
    };
    u8 f_0_4; // 0x0
  };
} LevLock_vars;
// GLOBAL: LEGOBATMAN 0x00aca82c
extern LevLock_vars LevLock;


typedef struct Unk_0093f5e0_s { // size 0x10
  u8 pad_0[0x10];
} Unk_0093f5e0_s;
// GLOBAL: LEGOBATMAN 0x0093f5e0
extern Unk_0093f5e0_s g_unk0093f5e0;

typedef struct Unk_0093f600_s { // size 0x10
  u8 pad_0[0x10];
} Unk_0093f600_s;
// GLOBAL: LEGOBATMAN 0x0093f600
extern Unk_0093f600_s g_unk0093f600;

typedef struct Unk_0093f630_s { // size 0x10
  u8 pad_0[0x10];
} Unk_0093f630_s;
// GLOBAL: LEGOBATMAN 0x0093f630
extern Unk_0093f630_s g_unk0093f630;
