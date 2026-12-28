#pragma once
// What other files use of gameapi/gamelib/terrain.c.

#include "../../nu2api/nucore/common.h"

struct nuvec_s;

#ifdef __cplusplus
extern "C" {
#endif
void terrainpickupinit(char *path, void **buffer);
void TerrainPlatformNewUpdate(void);
f32 NewShadow(struct nuvec_s *position, f32 a, f32 height, i32 terrain_mask);
void ScanTerrain(i32 scan_type, i32 terrain_mask, i32 scan_flags);
i32 TerrainPlatformEmbedded(struct nuvec_s *movement_delta);
f32 NewRayCastGetTOFI(void);
i32 NewRayCast(struct nuvec_s *position, struct nuvec_s *movement, f32 radius,
               i32 scan_flags);
i32 NewRayCastScaleYMask(struct nuvec_s *position, struct nuvec_s *movement,
                         f32 radius, f32 scale_y, i32 scan_flags,
                         u32 terrain_mask);
i32 NewPlatInst(void *object, i32 instance);
i32 NewPlatPickupInst(void *object, i32 type);
iptr FindPlatInst(i32 instance);
i32 DeletePlatinst(i32 index);
#ifdef __cplusplus
}
#endif
