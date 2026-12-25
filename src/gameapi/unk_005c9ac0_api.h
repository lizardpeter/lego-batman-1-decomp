#pragma once
// What other files use of gameapi/unk_005c9ac0.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct SHARD_s;
struct WORLDINFO_s;

void Shard_Collect(SHARD_s *shard, GameObject_s *obj);
void Shards_HandleLostObj(WORLDINFO_s *world, GameObject_s *obj);
