#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct CutDrawCharData;
struct CHARACTERMODEL_s;

struct CutDrawCharSys {
  u8 pad0[0x18];
  CHARACTERMODEL_s *models;       // 0x18
  i16 *playermodelids;        // 0x1c
  CutDrawCharData *char_data; // 0x20
};
