#pragma once

#include "../nucore/common.h"

// TCS layout, from saga-pc nu2api/numusic_gen.h
struct PC_SOUND_INIT_CONFIG {
  iptr cursor;
  iptr end;
  i32 device_parameter;
  i32 sample_table;
  i32 sample_capacity;
  i32 option_14;
  i32 option_18;
  i32 option_1c;
  i32 option_20;
  i32 option_24;
};
