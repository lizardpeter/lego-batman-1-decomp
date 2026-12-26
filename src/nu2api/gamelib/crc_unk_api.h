#pragma once
// What other files use of nu2api/gamelib/crc_unk.c.

#include "../nucore/common.h"

#ifdef __cplusplus
extern "C" {
#endif
void SfxBitsCopyToGlobal(u16 *bits);
i32 GroupBuffer_MakeGroup(i32 sound_index);
#ifdef __cplusplus
}
#endif
