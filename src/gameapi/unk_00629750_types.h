#pragma once

// Types of unk_00629750.cpp that other files use too.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct Unk433910Obj;
struct Unk433b50Obj;

typedef struct SECURITYDOORTYPE_s {
  char *name;
  u8 f_4;
  u8 f_5;
  i16 ids[11]; // 0x06
  f32 f_1c;
  f32 f_20;
  f32 f_24;
  f32 f_28[4];
  f32 f_38;
  f32 f_3c;
  i32 f_40;
  u32 flags;       // 0x44
  char *open_sfx;  // 0x48
  char *close_sfx; // 0x4c
  i32 f_50;
  i32 f_54[3];
  i32 f_60;
  u32 (*f_64)(void *door, struct Unk433910Obj *object, u32 flags);
  void (*f_68)(struct Unk433b50Obj *door, NUVEC *position);
  i32 f_6c[8];
} SECURITYDOORTYPE;
