#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

struct APICHARDATA_s;

struct CharSysModelData;
struct CHARACTERMODEL_s;
struct APICHARSYS_s {
  union {
    u8 pad0[0x1c]; // 0x0
    struct {
      u8 pad_0[0x10 - 0x0];
      i32 count; // 0x10
      u8 pad_14[0x18 - 0x14];
      char *models; // 0x18
    };
    struct {
      u8 pad_0_[0x18 - 0x0];
      CHARACTERMODEL_s *models_18; // 0x18
    };
  };
  union {
    i16 *playermodelids; // 0x1c
    u16 *map; // 0x1c
  };
  union {
    APICHARDATA_s *char_data; // 0x20
    CharSysModelData *char_data_20; // 0x20
  };
};
