// gameapi/objectsall_unk.cpp: placed by tools/new.py; file name unproven.

#include <string.h>

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"

#include "../nu2api/nu3d/nuhspecial.h"

#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "characters_unk_api.h"
#include "../batman/levels_unk_types.h"
#include "../batman/worldinfo_unk.h"


struct LevelObject0060ea60 {
  nuhspecial_s special;
  char pad0c[2];
  u8 active;
  char pad0f;
};

struct AreaData0060ea60 {
  char pad0[0x7c];
  u32 flags;
};


struct LEVELOBJECT;
// GLOBAL: LEGOBATMAN 0x00aca8dc
LEVELOBJECT *ObjTabList;
// GLOBAL: LEGOBATMAN 0x00aca8e0
i32 LEVELOBJECTCOUNT;
// GLOBAL: LEGOBATMAN 0x00acb820
extern i32 CHARCOUNT;
struct nugscn_s;
// GLOBAL: LEGOBATMAN 0x00a958c8
extern nugscn_s *area_scene;
struct nugscn_s;
// GLOBAL: LEGOBATMAN 0x00a958cc
extern nugscn_s *big_icon_scene;
// GLOBAL: LEGOBATMAN 0x00a958b4
extern nugscn_s *g_unk00a958b4;
// GLOBAL: LEGOBATMAN 0x00a958c4
extern nugscn_s *vehicle_scene;
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;

// from saga legoapi/items/objects/objectsall.cpp
// FUNCTION: LEGOBATMAN 0x0060ea60
void LevelObjects_InitForLevel(WORLDINFO_s *world) {
  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  world->lev_objs_2b04 = (LevelObject0060ea60 *)world->buf104.addr;
  u32 size = LEVELOBJECTCOUNT * sizeof(LevelObject0060ea60);
  world->buf104.addr += size;
  memset(world->lev_objs_2b04, 0, size);

  if (((LEVELOBJECT *)ObjTabList) == 0) {
    return;
  }

  for (i32 i = 0; i < LEVELOBJECTCOUNT; i++) {
    if (((LEVELOBJECT *)ObjTabList)[i].name != 0) {
      nugscn_s *scene;
      i32 overridden = 0;
      i32 found = 0;
      i32 id;
      switch (((LEVELOBJECT *)ObjTabList)[i].kind_0) {
      case 1:
        scene = world->scn140;
        break;
      case 2:
        scene = area_scene != 0 ? area_scene : world->scn140;
        break;
      case 3:
        for (id = 0; !found && id < CHARCOUNT; ++id) {
          scene = IconScene_FindById(id);
          if (scene != 0 &&
              NuSpecialFind(scene, &world->lev_objs_2b04[i].special,
                            ((LEVELOBJECT *)ObjTabList)[i].name,
                            1) != 0) {
            found = 1;
          }
        }
        if (found) {
          goto resolved;
        }
        scene = big_icon_scene != 0 ? big_icon_scene : world->icons_gscn;
        break;
      case 4:
        scene = g_unk00a958b4;
        break;
      case 5:
        scene = vehicle_scene;
        break;
      default:
        if (area_scene != 0 && world->area_130______ != 0 &&
            (world->area_130______->flags & 0x400) != 0) {
          scene = area_scene;
          overridden = 1;
        } else {
          scene = things_scene;
        }
        break;
      }

      if (scene != 0) {
        if (NuSpecialFind(scene, &world->lev_objs_2b04[i].special,
                          ((LEVELOBJECT *)ObjTabList)[i].name,
                          1) == 0 &&
            overridden) {
          NuSpecialFind(things_scene, &world->lev_objs_2b04[i].special,
                        ((LEVELOBJECT *)ObjTabList)[i].name, 1);
        }
      resolved:
        world->lev_objs_2b04[i].active =
            (u8)NuSpecialExistsFn(&world->lev_objs_2b04[i].special);
        if (world->lev_objs_2b04[i].active != 0) {
          NuSpecialSetVisibility(&world->lev_objs_2b04[i].special, 0);
        }
      }
    }
  }
}
