#pragma once
// What other files use of batman/unk_004fbc90.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct TORPEDOPACKET;
struct Unk004fc450Obj;
struct Unk004fe0c0Obj;
struct Unk004fecd0Obj;

TORPEDOPACKET *GetTorpedoPacket(void);
void FreeTorpedoPacket(TORPEDOPACKET **packet);
i32 getMaxTorpedos(Unk004fc450Obj *obj);
void Torpedo_UpdateJobbies(GameObject_s *obj);
void TorpedoCode(Unk004fe0c0Obj *obj, i32 fire, f32 fire_cooldown);
void Unk_004fecd0(Unk004fecd0Obj *obj);
