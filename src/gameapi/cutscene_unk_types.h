#pragma once
// Types of cutscene_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"

struct CHEAT_s;

// What the game tells the cutscene code (names made up).
struct DcoCutScene {    // size 0xc
  CHEAT_s *cheat;       // 0x0, draws object_id on characters while it is on
  i16 blaster_object_0; // 0x4
  i16 blaster_object_1; // 0x6
  i16 object_id;        // 0x8
  u8 normal_layers;     // 0xa
  u8 pad_b;
};
