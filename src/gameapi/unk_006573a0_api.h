#pragma once
// What other files use of gameapi/unk_006573a0.cpp.

#include "../nu2api/nucore/common.h"

struct level_sfx_pulse_prefix_s;

void Pulses_Update(level_sfx_pulse_prefix_s *system);
void Pulses_AddSfx(level_sfx_pulse_prefix_s *system, i32 *ids, i32 *count,
                   i32 capacity);
