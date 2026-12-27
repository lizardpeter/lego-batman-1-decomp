#pragma once

// Variables of sfx_unk.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../nucore/common.h"

// GLOBAL: LEGOBATMAN 0x009e8948
extern char *g_reverbBufPtr;

// GLOBAL: LEGOBATMAN 0x009e8a08
#ifdef __cplusplus
extern "C"
#endif
    extern i16 g_groupBuffer[1328];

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

typedef struct Unk_009eaef8_s { // size 0xc908
  u8 pad_0[0xc908];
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
