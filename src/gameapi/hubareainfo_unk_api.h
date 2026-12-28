#pragma once
// What other files use of gameapi/hubareainfo_unk.cpp.

#include "../nu2api/nucore/common.h"

struct HUBAREAINFO_s;
struct HUBEPISODEINFO_s;
struct WORLDINFO_s;

void HubAreaInfo_Set(HUBAREAINFO_s *info);
HUBAREAINFO_s *HubAreaInfo_Get(void);
HUBAREAINFO_s *HubAreaInfo_FindFromAreaIndex(i32 index);
i32 HubAreaInfo_IsAreaOpen(WORLDINFO_s *world, HUBAREAINFO_s *info);
void HubEpisodeInfo_Set(HUBEPISODEINFO_s *info);
HUBEPISODEINFO_s *HubEpisodeInfo_Get(void);
HUBEPISODEINFO_s *HubEpisodeInfo_FindFromEpisodeIndex(iptr index);
HUBEPISODEINFO_s *HubEpisodeInfo_FindNearestMapToPlayers(u32 players);
i32 Unk_00618700(const char *, ...);
