#pragma once

// Variables of gameliball.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

typedef struct Unk_009e81c8_s { // size 0x780
  u8 pad_0[0x780];
} Unk_009e81c8_s;
// GLOBAL: LEGOBATMAN 0x009e81c8
#ifdef __cplusplus
extern "C"
#endif
    extern Unk_009e81c8_s g_unk009e81c8;

// GLOBAL: LEGOBATMAN 0x00a28b3c
extern i32 g_numGroups;

// Variables of gameliball.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

// GLOBAL: LEGOBATMAN 0x009e8948
extern char *g_reverbBufPtr;

// GLOBAL: LEGOBATMAN 0x009e8a08
#ifdef __cplusplus
extern "C"
#endif
    extern i16 g_groupBuffer[0x4b0];

// GLOBAL: LEGOBATMAN 0x009e9468
#ifdef __cplusplus
extern "C"
#endif
    extern u16 SfxBits[100];

// GLOBAL: LEGOBATMAN 0x00a0f8f0
#ifdef __cplusplus
extern "C"
#endif
    extern u16 g_globalSfxBits[100];

// GLOBAL: LEGOBATMAN 0x00a28b38
#ifdef __cplusplus
extern "C"
#endif
    extern i32 g_lenGroupBuffer;

// GLOBAL: LEGOBATMAN 0x00a28b44
#ifdef __cplusplus
extern "C"
#endif
    extern i32 g_sfxFileCount;

typedef struct Unk_009eaef8_s { // size 0xb000
  u8 pad_0[0xb000];
} Unk_009eaef8_s;
// GLOBAL: LEGOBATMAN 0x009eaef8
extern Unk_009eaef8_s g_unk009eaef8;

typedef struct Music_vars { // size 0x24
  u8 pad_0[0x14];
  f32 f_14; // 0x14
  u8 pad_18[0xc];
} Music_vars;
// GLOBAL: LEGOBATMAN 0x0095da68
extern Music_vars Music;
// GLOBAL: LEGOBATMAN 0x0095d914
extern u32 g_nuSoundSeed;

// Variables of gameliball.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../nu2api/numath/nuvec.h"

// GLOBAL: LEGOBATMAN 0x00ad3b60
extern struct nuvec_s nuvec_zero;

// Variables of gameliball.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

typedef struct Unk_009e8954_s { // size 0x20
  u8 pad_0[0x20];
} Unk_009e8954_s;
// GLOBAL: LEGOBATMAN 0x009e8954
extern Unk_009e8954_s g_unk009e8954;

// GLOBAL: LEGOBATMAN 0x009e9530
#ifdef __cplusplus
extern "C"
#endif
    extern i16 TerrImpact;

typedef struct Unk_00a0fa1c_s { // size 0x20
  u8 pad_0[0x20];
} Unk_00a0fa1c_s;
// GLOBAL: LEGOBATMAN 0x00a0fa1c
extern Unk_00a0fa1c_s g_unk00a0fa1c;

// GLOBAL: LEGOBATMAN 0x00a28cb0
extern i32 maxdebkeys;

// GLOBAL: LEGOBATMAN 0x00a29550
extern i32 g_unk00a29550;
