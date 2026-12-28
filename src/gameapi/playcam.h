#pragma once

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

struct PlayCam {
  u8 pad0[0x78];
  numtx_s target_mtx;
  numtx_s render_mtx;
  u8 pad_f8[0x24];
  NUVEC position;
};
