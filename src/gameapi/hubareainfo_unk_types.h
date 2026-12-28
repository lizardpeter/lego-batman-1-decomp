#pragma once

// Types of hubareainfo_unk.cpp that other files use too.

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"

struct GIZMO_s;
struct AREADATA_s;
struct nugspline_s;
struct HubResetAreaData;
struct HubResetGizRef;
struct HubPosHolder;
// 0x40 bytes, terminated by a NULL area name.
typedef struct HUBAREAINFO_s {
  union {
    char *area; // 0x0
    i32 active; // 0x0
  };
  char *gizmo; // 0x4
  char *special; // 0x8
  char *gizmo2; // 0xc
  char *camera; // 0x10
  u8 pad_14[0x18 - 0x14];
  f32 f_18; // 0x18
  u8 f_1c; // 0x1c
  u8 b1d; // 0x1d
  u8 pad_1e[0x20 - 0x1e];
  union {
    AREADATA_s *areadata; // 0x20
    HubResetAreaData *areadata_20; // 0x20
  };
  union {
    GIZMO_s *gizmo_ptr; // 0x24
    HubResetGizRef *gizmo_24; // 0x24
  };
  union {
    nuhspecial_s *sp_dummy[3]; // 0x28, an nuhspecial_s
    nuhspecial_s sp; // 0x28
  };
  union {
    GIZMO_s *gizmo2_ptr; // 0x34
    i32 *key; // 0x34
    void **p34; // 0x34
  };
  GIZMO_s *camera_gizmo; // 0x38
  union {
    nugspline_s *camera_spline; // 0x3c
    HubPosHolder *holder; // 0x3c
  };
} HUBAREAINFO;

struct EDATA_s;
struct EDATA_s;
struct EpLevelEntry;
// 0x3c bytes, terminated by episode -1.
typedef struct HUBEPISODEINFO_s {
  i16 episode; // 0x0
  union {
    i16 f_2; // 0x2
    u16 output; // 0x2
  };
  char *gizmo; // 0x4
  char *special; // 0x8
  char *special2; // 0xc
  char *spline; // 0x10
  u8 b14; // 0x14
  u8 cursor; // 0x15
  u8 pad_16[0x18 - 0x16];
  union {
    EDATA_s *level; // 0x18
    struct EpLevelEntry *areas; // 0x18
  };
  union {
    GIZMO_s *gizmo_ptr; // 0x1c
    HubResetGizRef *gizmo_1c; // 0x1c
  };
  union {
    u32 sp[3]; // 0x20, an nuhspecial_s
    nuhspecial_s sp_20; // 0x20
  };
  u32 sp2[3]; // 0x2c, an nuhspecial_s
  nugspline_s *spline_ptr; // 0x38
} HUBEPISODEINFO;
