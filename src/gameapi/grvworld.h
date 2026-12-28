#pragma once

#include "../nu2api/nucore/common.h"

struct GIZMOSYS_s;
struct GRV;
struct GRVDebris;
struct LEVELDATA_s;
struct LEVELPROGRESS_s;

struct GRVWorld {
  char pad0[0x12c];
  LEVELDATA_s *obj;
  char pad130[4];
  LEVELPROGRESS_s *level_progress;
  GRVDebris *debris; // 0x138
  char pad13c[0x2964 - 0x13c];
  void *terrain;
  char pad2968[0x2b0c - 0x2968];
  GIZMOSYS_s *gizmo_sys;
  char pad2b10[0x4800 - 0x2b10];
  GRV *grabber;
};
