#pragma once

// Types of unk_00629750.cpp that other files use too.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct Unk433910Obj;
struct Unk433b50Obj;

struct Unk62adf0Anim {
  i16 id;
  u16 pad2;
};
struct nuvec_s;
typedef struct SECURITYDOORTYPE_s {
  char *name; // 0x0
  u8 f_4;     // 0x4
  u8 f_5;     // 0x5
  union {
    i16 ids[11]; // 0x6
    i16 anim0;   // 0x6
    struct {
      u8 pad_6[0xa - 0x6];
      i16 anim1; // 0xa
      u8 pad_c[0xe - 0xc];
      i16 anim2; // 0xe
      u8 pad_10[0x12 - 0x10];
      i16 anim3; // 0x12
      u8 pad_14[0x16 - 0x14];
      i16 anim4; // 0x16
    };
    Unk62adf0Anim anim[5]; // 0x6
  };
  union {
    struct {
      f32 f_1c; // 0x1c
      f32 f_20; // 0x20
      f32 f_24; // 0x24
    };
    f32 a[3]; // 0x1c
  };
  union {
    struct {
      union {
        f32 f_28[4]; // 0x28
        f32 b[3];    // 0x28
      };
      f32 f_38; // 0x38
      f32 f_3c; // 0x3c
    };
    struct {
      u8 pad_28[0x34 - 0x28];
      nuvec_s hold; // 0x34
    };
  };
  i32 f_40;  // 0x40
  u32 flags; // 0x44
  union {
    struct {
      char *open_sfx;  // 0x48
      char *close_sfx; // 0x4c
    };
    char *sfx_name[2]; // 0x48
  };
  union {
    i32 f_50; // 0x50
    struct {
      u8 pad_50[0x52 - 0x50];
      i16 anim5; // 0x52
    };
    struct {
      u8 pad_50_[0x52 - 0x50];
      u16 anim52; // 0x52
    };
  };
  union {
    i32 f_54[3];    // 0x54
    nuvec_s offset; // 0x54
  };
  i32 f_60; // 0x60
  union {
    u32 (*f_64)(void *door, struct Unk433910Obj *object, u32 flags); // 0x64
    u32 (*callback)(void *door, void *character_data, u32 flags);    // 0x64
  };
  union {
    void (*f_68)(struct Unk433b50Obj *door, NUVEC *position); // 0x68
    void (*callback_68)(void *door, nuvec_s *pos, i32 arg);   // 0x68
  };
  union {
    i32 f_6c[8]; // 0x6c
    struct {
      u8 pad_6c[0x70 - 0x6c];
      f32 f70;    // 0x70
      f32 f74;    // 0x74
      f32 f78;    // 0x78
      f32 f7c;    // 0x7c
      i16 sfx[2]; // 0x80
      f32 f84;    // 0x84
      f32 f88;    // 0x88
    };
    struct {
      u8 pad_6c_[0x80 - 0x6c];
      u16 sfx_open;  // 0x80
      u16 sfx_close; // 0x82
    };
  };
} SECURITYDOORTYPE;
