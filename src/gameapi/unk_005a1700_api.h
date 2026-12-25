#pragma once
// What other files use of gameapi/unk_005a1700.cpp.

#include "../nu2api/nucore/common.h"

struct CamResetView;
struct PlayCam;

void CamResetFloats_005a1720(CamResetView *cam);
void CamPadSway_005a1770(CamResetView *cam);
void MakePlayPlanes(PlayCam *camera);
