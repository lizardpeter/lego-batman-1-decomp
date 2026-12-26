#pragma once
// What other files use of batman/text_unk.cpp.

#include "../nu2api/nucore/common.h"

struct TIMER_s;

void Text_FillInExtendedSaveInfo(void);
void ResetTimer(TIMER_s *timer, f32 reset_time);
void UpdateTimer(TIMER_s *timer);
