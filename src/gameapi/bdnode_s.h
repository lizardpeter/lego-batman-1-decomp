#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct BACKDROP_s;
struct BDPIECE_s;

// A live piece instance: list link, piece template, owner and draw matrix.
struct BDNODE_s {
  void *next;           // 0x00
  void *prev;           // 0x04
  BDPIECE_s *piece;     // 0x08
  BACKDROP_s *backdrop; // 0x0c
  f32 m[16];            // 0x10, translation at m[12..14] = 0x40..0x48
};
