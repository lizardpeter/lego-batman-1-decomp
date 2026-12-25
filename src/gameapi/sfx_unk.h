#pragma once
// Audio prototypes; the C ones follow ref/saga/src/legoapi/audio/sfx.h.

#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/sfx_id.h"

#include "gamepads_unk_api.h"

void PlaySfx(char *name, nuvec_s *pos);
void PlaySfxAndSetVolume(char *name, nuvec_s *pos, f32 volume);
