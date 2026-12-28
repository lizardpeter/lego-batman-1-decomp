#pragma once
// What other files use of gameapi/gameliball.cpp.

#include "../nu2api/nucore/common.h"

#ifdef __cplusplus
extern "C" {
#endif
void SfxBitsCopyToGlobal(u16 *bits);
i32 GroupBuffer_MakeGroup(i32 sound_index);
#ifdef __cplusplus
}
#endif

struct debris_info_s;
struct debris_key_s;
struct debris_render_chunk_s;
struct numtl_s;
struct nuvec_s;
struct sfx_file_info_s;

#ifdef __cplusplus
extern "C" {
#endif
i32 GetSfxId(const char *name);
void PlaySfxAndSetPitch(char *name, struct nuvec_s *position, f32 pitch);
struct numtl_s *CreateCopyMat(struct numtl_s *source, i32 enable_uv_mode,
                              i32 alpha_mode, i32 depth_mode, i32 filter_mode);
void AddChunkToRenderStack(struct debris_render_chunk_s *chunk,
                           struct debris_render_chunk_s **stack);
void DebrisStatusAlwaysOff(iptr *handle);
void DebrisStatusAlwaysOn(iptr *handle);
void DebFreeOrphansInstantly(struct debris_info_s *effect);
void DebrisDrawCalculateClipBoxes(struct debris_info_s *effect,
                                  struct debris_key_s *key);
void DebrisProcessControlChunks(i32 panel_time);
i32 LookupDebrisEffectPageIgnore(char *name, i8 page, i32 ignore);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
void SetSfxGlobalF32(f32 v);
void SfxSetFileTable(struct sfx_file_info_s *records);
void DebrisInfoLock(i32 index);
#endif

#ifdef __cplusplus
struct GameObject_s;
struct numtx_s;

extern "C" void DebReAlloc2(debris_key_s *key);
extern "C" void DebReAlloc(debris_key_s *key, i32 particle_count);
extern "C" void DebFree(iptr *handle);
void DebrisOrientation(iptr index, i16 rot_z, i16 rot_y);
void DebrisEmitterOrientation(iptr index, i16 rot_z, i16 rot_y, i16 rot_x);
void DebrisSetFacing(iptr index, u8 val, i16 rot_x, i16 rot_y);
extern "C" i32 CreateScaledEffect(i32 effect_index, f32 requested_scale);
extern "C" void AddVariableShotDebrisEffectTimed5(
    i32 effect_index, nuvec_s *position, nuvec_s *momentum,
    nuvec_s *position_delta, i32 count, f32 duration,
    numtx_s *emitter_orientation, numtx_s *particle_orientation,
    u16 render_priority, i8 timed_flags);
extern "C" void AddVariableShotDebrisEffectTimed3(
    i32 effect, nuvec_s *position, nuvec_s *momentum, i32 count, f32 time,
    numtx_s *emitter_orientation, numtx_s *particle_orientation);
extern "C" void
AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count,
                                  f32 time, i16 z_rotation, i16 y_rotation,
                                  numtx_s *particle_orientation);
extern "C" void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position,
                                            i32 count, i16 z_rotation,
                                            i16 y_rotation);
void FUN_006757a0(char *obj, nuvec_s *out);
void FUN_00675b60(GameObject_s *obj, i32 a2, i32 a3, i32 a4);

struct NUGSCN_s;
struct nugscn_s;

extern "C" void DebrisProcessTriggers(void);
extern "C" i32 edanimLoadPage(char *path, NUGSCN_s *scene, void *terrain);
extern "C" i32 edgraLoadPage(char *path, nugscn_s *scene, void *terrain,
                             variptr_u *buffer, void **);
extern "C" i32 edppLoadPage(char *path, i8 flag, NUGSCN_s *scene);
extern "C" void edppStopPage(i8 page);
extern "C" void edppClearPage(i8 page);
#endif
