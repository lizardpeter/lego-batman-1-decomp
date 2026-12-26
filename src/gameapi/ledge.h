#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/numath/nuvec.h"

typedef struct LEDGE_s {
  char name[8];           // 0x00
  nuvec_s position;       // 0x08
  nuvec_s min;            // 0x14
  nuvec_s max;            // 0x20
  nuhspecial_s special;   // 0x2c, the ledge rides on this special
  nuvec_s local_position; // 0x38
  u16 angle;              // 0x44
  char code;              // 0x46
  u8 active : 1;          // 0x47
  u8 visible : 1;         // 0x47 bit 1
  u8 type;                // 0x48
  union {
    struct {
      u8 hot : 1;   // 0x49
      u8 b49_1 : 1; // 0x49 bit 1
      u8 b49_2 : 1; // 0x49 bit 2
    };
    u8 b49; // 0x49
  };
  i16 s4a;         // 0x4a
  i16 s4c;         // 0x4c
  u16 local_angle; // 0x4e
  u16 turn;        // 0x50
  u8 pad52[0x54 - 0x52];
} LEDGE;
