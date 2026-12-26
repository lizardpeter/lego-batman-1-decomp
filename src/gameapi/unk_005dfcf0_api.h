#pragma once
// What other files use of gameapi/unk_005dfcf0.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct LEDGE_s;
struct WORLDINFO_s;
struct nuvec_s;
struct Unk5e1490Obj;
struct Unk5e1e80;
struct Unk5e1ed0;
struct Unk5e1f10Link;
struct Unk5e1f10World;

void Ledge_SetPlayerAttach(GameObject_s *obj, nuvec_s *pos, u16 angle);
LEDGE_s *Ledge_AttachPoint(GameObject_s *obj, WORLDINFO_s *world,
                           nuvec_s *position, nuvec_s *bounds_min,
                           nuvec_s *bounds_max, u16 *angle, i32 *can_right,
                           i32 *can_left, LEDGE_s *forced);
i32 Ledge_AttachTo(GameObject_s *obj, LEDGE_s *ledge, nuvec_s *pos, u16 angle);
void FUN_005e1490(void *world, Unk5e1490Obj *obj);
i32 Unk5e1e80_Calc(Unk5e1e80 *p);
void FUN_005e1ed0(Unk5e1ed0 *p, nuvec_s *out);
void AddLedgeHelper(Unk5e1f10World *world, Unk5e1f10Link *link, i32 id, i32 a,
                    i32 b, i32 mode);
