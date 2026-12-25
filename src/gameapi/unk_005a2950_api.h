#pragma once
// What other files use of gameapi/unk_005a2950.cpp.

#include "../nu2api/nucore/common.h"

struct GAMEPAD_s;
struct RUMBLE_PACKET_RESOURCE;

GAMEPAD_s *GamePad_Allocate(void);
void ResetRumble(RUMBLE_PACKET_RESOURCE *packet);
