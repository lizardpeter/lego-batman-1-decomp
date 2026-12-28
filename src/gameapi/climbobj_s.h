#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct ClimbInfo_s;

struct Unk5e4500Ref;
struct ClimbObj_s {
  union {
    u8 pad0[0x9d0]; // 0x0
    struct {
      u8 pad_0[0x6c - 0x0];
      f32 vel_y; // 0x6c
      u8 pad_70[0x80 - 0x70];
      nuvec_s pos; // 0x80
      u8 pad_8c[0x24d - 0x8c];
      u8 b24d; // 0x24d
      u8 pad_24e[0x250 - 0x24e];
      u8 b250; // 0x250
      u8 pad_251[0x8b4 - 0x251];
      nuvec_s normal; // 0x8b4
      u8 b8c0;        // 0x8c0
      u8 pad_8c1[0x94c - 0x8c1];
      nuvec_s v94c; // 0x94c
      u8 pad_958[0x964 - 0x958];
      nuvec_s v964; // 0x964
      u8 pad_970[0x98c - 0x970];
      f32 f98c; // 0x98c
      u8 pad_990[0x998 - 0x990];
      f32 f998; // 0x998
      u8 pad_99c[0x9c8 - 0x99c];
      u16 a9c8; // 0x9c8
    };
  };
  i16 s9d0; // 0x9d0
  u8 pad_9d2[0x9db - 0x9d2];
  i8 b9db; // 0x9db
  u8 pad_9dc[0x9dd - 0x9dc];
  u8 b9dd; // 0x9dd
  u8 pad_9de[0x112c - 0x9de];
  ClimbInfo_s *info; // 0x112c
  u8 pad_1130[0x1144 - 0x1130];
  Unk5e4500Ref *p1144; // 0x1144
  u8 pad_1148[0x1578 - 0x1148];
  void *surf; // 0x1578
  u8 pad_157c[0x15c0 - 0x157c];
  u8 b15c0; // 0x15c0
  u8 pad_15c1[0x15c4 - 0x15c1];
};
