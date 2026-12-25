#pragma once
// What other files use of gameapi/unk_0065d8a0.cpp.

#include "../nu2api/nucore/common.h"

struct antinode_s;
struct nuvec_s;

void GameAntinode_UnregisterAntiNode(void *opaque_system, void *opaque_node);
void GameAntinode_FindGridPosition(void *opaque_world, nuvec_s *position,
                                   f32 radius_x, f32 radius_z, u8 *min_x,
                                   u8 *min_z, u8 *max_x, u8 *max_z);
void *GameAntinode_RegisterAntiNodeUsingData(void *system, nuvec_s *position,
                                             u16 angle, void *opaque_data,
                                             f32 duration, i32 disabled);
void *GameAntinode_UpdateAntiNodeUsingData(void *opaque_system,
                                           antinode_s *node, nuvec_s *position,
                                           u16 angle, void *opaque_data,
                                           f32 duration, i32 disabled);
