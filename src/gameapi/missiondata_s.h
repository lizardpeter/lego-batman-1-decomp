#pragma once

#include "../nu2api/nucore/common.h"

struct MISSIONDATA_s { // size 0x18 (saga-pc legoapi/world/mission.h)
  i16 find_character;
  i16 level;
  i16 name_id;
  i16 text_id;
  iptr bounty;
  iptr alternate_bounty;
  u16 time;
  i8 index;
  u8 unknown_13[5];
};
