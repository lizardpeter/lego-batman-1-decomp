#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

struct APICHARDATA_s;

struct CharSysModelData;
struct CHARACTERMODEL_s;
struct SecCharEnt_0062b540;
struct CHARACTERDATA_s;
struct Unk004e0d90CharModel;
struct Model006125f0;
struct APICHARSYS_s {
  union {
    u8 pad0[0x1c]; // 0x0
    struct {
      u8 pad_0[0x8 - 0x0];
      i32 model_id_capacity; // 0x8
      i32 f0c; // 0xc
      i32 count; // 0x10
      u8 pad_14[0x18 - 0x14];
      char *models; // 0x18
    };
    struct {
      u8 pad_0_[0x18 - 0x0];
      CHARACTERMODEL_s *models_18; // 0x18
    };
    struct {
      u8 pad_0__[0x18 - 0x0];
      SecCharEnt_0062b540 *ents; // 0x18
    };
    struct {
      u8 pad_0___[0x18 - 0x0];
      Unk004e0d90CharModel *models_18_; // 0x18
    };
    struct {
      u8 pad_0____[0x18 - 0x0];
      Model006125f0 *models_18__; // 0x18
    };
  };
  union {
    i16 *playermodelids; // 0x1c
    u16 *map; // 0x1c
  };
  union {
    APICHARDATA_s *char_data; // 0x20
    CharSysModelData *char_data_20; // 0x20
    CHARACTERDATA_s *char_data_20_; // 0x20
  };
  u8 pad_24[0x28 - 0x24];
  i32 f28; // 0x28
  i32 f2c; // 0x2c
  i32 f30; // 0x30
};
