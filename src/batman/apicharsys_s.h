#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

struct CHARACTERDATA_s;

struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARACTERMODEL_s;
struct CutCharEntry;
struct Unk4a9310CharEntry;
struct Unk00a94740Entry;
struct Unk43d6a0Data;
struct APICHARSYS_s {
  union {
    u8 pad0[0x1c]; // 0x0
    struct {
      i32 count_0; // 0x0, AvailableToPlayer loop bound
      u8 pad_4[0x8 - 0x4];
      i32 model_id_capacity; // 0x8
      i32 f0c; // 0xc
      i32 count; // 0x10
      u8 pad_14[0x18 - 0x14];
      char *models; // 0x18
    };
    struct {
      u8 pad_0[0x18 - 0x0];
      CHARACTERMODEL_s *models_18; // 0x18
    };
    struct {
      u8 pad_0_[0x18 - 0x0];
      CHARACTERMODEL_s *ents; // 0x18
    };
    struct {
      u8 pad_0__[0x18 - 0x0];
      CHARACTERMODEL_s *models_18_; // 0x18
    };
    struct {
      u8 pad_0___[0x18 - 0x0];
      CHARACTERMODEL_s *models_18__; // 0x18
    };
    struct {
      u8 pad_0____[0x18 - 0x0];
      CutCharEntry *chars; // 0x18
    };
    struct {
      u8 pad_0_____[0x18 - 0x0];
      Unk4a9310CharEntry *entries; // 0x18
    };
    struct {
      u8 pad_0______[0x18 - 0x0];
      Unk00a94740Entry *entries_18; // 0x18
    };
  };
  union {
    i16 *playermodelids; // 0x1c
    u16 *map; // 0x1c
  };
  union {
    CHARACTERDATA_s *char_data; // 0x20
    CHARACTERDATA_s *char_data_20; // 0x20
    CHARACTERDATA_s *char_data_20_; // 0x20
    Unk43d6a0Data *char_data_20__; // 0x20
  };
  u8 pad_24[0x28 - 0x24];
  i32 f28; // 0x28
  i32 f2c; // 0x2c
  i32 f30; // 0x30
};
