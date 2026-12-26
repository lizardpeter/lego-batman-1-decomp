#pragma once
// What other files use of gameapi/sfx_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct debris_key_s;
struct numtx_s;
struct nuvec_s;

extern "C" void DebReAlloc2(debris_key_s *key);
extern "C" void DebReAlloc(debris_key_s *key, i32 particle_count);
extern "C" void DebFree(i32 *handle);
void DebrisOrientation(i32 index, i16 rot_z, i16 rot_y);
void DebrisEmitterOrientation(i32 index, i16 rot_z, i16 rot_y, i16 rot_x);
void DebrisSetFacing(i32 index, u8 val, i16 rot_x, i16 rot_y);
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
