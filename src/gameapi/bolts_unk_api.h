#pragma once
// What other files use of gameapi/bolts_unk.cpp.

#include "../nu2api/nucore/common.h"

struct WORLDINFO_s;
struct BoltObj_s;
struct bolt_s;
struct numtx_s;
struct nuvec_s;

void Bolt_AddDeflectedBolt(bolt_s *bolt, nuvec_s *incoming, nuvec_s *normal,
                           u8 *processed);
void Bolt_PlayHitSfx(bolt_s *bolt);
bolt_s *FindIncomingBolt(BoltObj_s *object, i32 check_owner, i32 mark_hit);
void Bolt_End(bolt_s *bolt, i32 run_callback);
i32 BoltType_FindIDByName(char *name, WORLDINFO_s *world);
i32 FUN_005eb160(bolt_s *bolt, nuvec_s *points, nuvec_s *minimum,
                 nuvec_s *maximum, f32 radius, u8 *hit_flags);
bolt_s *Bolt_Add(BoltObj_s *owner, nuvec_s *position, numtx_s *matrix,
                 i32 type_id, u32 hit_flags);
void Bolts_Update(WORLDINFO_s *world);
