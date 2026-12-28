// gameapi/playeritems_unk.cpp: placed by tools/new.py; file name unproven.

#include "playeritems_unk_api.h"

#include "../batman/unk_005bd720_vars.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/numath_includes_vars.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "apiobject_unk_vars.h"
#include "area_unk.h"
#include "gameapi_types.h"
#include "playeritems_unk_vars.h"
#include "screen_unk_vars.h"
#include "timer_unk.h"
#include <stdlib.h>
#include <string.h>

#include "../batman/aiconditions_unk_api.h"
#include "../batman/game_deb_unk_api.h"
#include "../batman/move_unk_api.h"
#include "../batman/players_unk_api.h"
#include "../batman/powerup_unk_api.h"
#include "../batman/unk_0041d1c0_api.h"
#include "../batman/unk_005be5b0_api.h"
#include "../batman/unk_005e4dd0_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nu3d/nu3d_pc_includes_api.h"
#include "../nu2api/nucore/nulist_unk_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/numath/numath_includes_api.h"
#include "gameliball_api.h"
#include "apiobject_unk_api.h"
#include "area_unk_api.h"
#include "bolts_unk_api.h"
#include "characters_unk_api.h"
#include "gamelib/terrain_api.h"
#include "gamepads_unk_api.h"
#include "gizmoblowups_unk_api.h"
#include "scoremultiplier_unk_api.h"
#include "supercounter_unk_api.h"
#include "techno_unk_api.h"
#include "terrain_unk_api.h"
#include "unk_00584780_api.h"
#include "unk_00584780_vars.h"
#include "unk_005cf5c0_api.h"
#include "unk_0062bf50_api.h"
#include "unk_006334f0_api.h"
#include "unk_00639330_api.h"
#include "unk_0066e490_api.h"
#include "utilities_unk_api.h"
#include "utilities_unk_vars.h"
#include "gizmoblowup_unk.h"
#include "characterdata_s.h"
#include "pushcharacter.h"
#include "playeritemtype_s.h"

// GLOBAL: LEGOBATMAN 0x00965310
f32 g_unk00965310 = 0.05f;

// GLOBAL: LEGOBATMAN 0x00965308
f32 g_unk00965308 = 0.5f;

struct MISSIONDATA_s;

struct MISSIONDATA_s;

struct MISSIONDATA_s;

struct MISSIONDATA_s;

struct PLAYERITEMTYPE_s;

struct ItemTypeDef;
// Types are 0x118 bytes each.
struct PLAYERITEMTYPESYS_s {
  union {
    u8 *types; // 0x0
    ItemTypeDef *types_0; // 0x0
  };
  i32 count; // 0x4
};

// GLOBAL: LEGOBATMAN 0x00ac9ff0
static PLAYERITEMTYPESYS_s *PlayerItemTypeSys = 0;

// FUNCTION: LEGOBATMAN 0x005ed990
static void Unk005ed990(...) {}
PLAYERITEMTYPESYS_s *PlayerItemTypeSys_Load(char *file, nugscn_s *scene,
                                            variptr_u *buffer,
                                            variptr_u *buffer_end);

// GLOBAL: LEGOBATMAN 0x009629c4
i32 g_unk009629c4 = -1;
// GLOBAL: LEGOBATMAN 0x00aca554
extern AREADATA *ADataList;

// FUNCTION: LEGOBATMAN 0x005ed9a0
// Report function, compiled out. The dead store keeps the callers' calls: VC8
// drops calls to a function with no side effect at all.
void Unk_005ed9a0(char *fmt, ...) {
  if (0)
    *fmt = 0;
}
// GLOBAL: LEGOBATMAN 0x00aca8f8
i32 g_unk00aca8f8;

struct Unk5edb40Type {
  char pad0[0x30];
  u64 flags;
};
struct Unk5edb40Item {
  char pad0[8];
  Unk5edb40Type *type;
  char pad0c[0x24 - 0xc];
  u8 f24;
  u8 f25;
};

// GLOBAL: LEGOBATMAN 0x00962148
f32 g_playeritem_962148 = 0.5f;

// FUNCTION: LEGOBATMAN 0x005edb00
static i32 Unk_005edb00(Unk5edb40Item *item) {
  if (g_playeritem_962148 > 0.0f && (item->type->flags & 1) != 0 &&
      (item->f25 & 1) == 0 && item->f24 == 0)
    return 1;
  return 0;
}

// Keeps Unk_005edb00 alive and static until its caller is in this file.
void Unk_InlineUser_005edb00(Unk5edb40Item **items, i32 *out) {
  out[0] = Unk_005edb00(items[0]);
  out[1] = Unk_005edb00(items[1]);
}

// FUNCTION: LEGOBATMAN 0x005edb40
static __declspec(noinline) i32 Unk_005edb40(Unk5edb40Item *item) {
  if (g_unk00aca8f8 != 0 &&
      ((item->f25 & 1) != 0 || (item->type->flags & 0x2020001) != 0))
    return 1;
  return 0;
}

struct Unk5edb70A {
  char pad0[0xf6];
  u16 f6;
};

// FUNCTION: LEGOBATMAN 0x005edb70
static __declspec(noinline) u32 PlayerItems_CombineFlags(Unk5edb70A *a,
                                                         PIItemId *b) {
  u32 r = 0;
  if (a)
    r = a->f6;
  if (b && (b->flags & 0x100000))
    r |= b->plug_flags;
  return r;
}

struct Unk005edce0Ent {
  union {
    u32 a; // 0x0
    i32 f0; // 0x0
  };
  union {
    u32 b; // 0x4
    i32 f4; // 0x4
  };
  union {
    u32 c; // 0x8
    i32 f8; // 0x8
  };
  union {
    f32 d; // 0xc
    i32 fc; // 0xc
  };
  union {
    struct {
      u16 e; // 0x10
      u16 id; // 0x12
    };
    i32 f10; // 0x10
  };
  union {
    u16 flags; // 0x14
    i32 flags_14; // 0x14
  };
};

// GLOBAL: LEGOBATMAN 0x00ac9ce8
Unk005edce0Ent g_unk00ac9ce8[32];

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

struct Unk5edb90Id {
  union {
    u32 flags; // 0x0
    struct {
      u32 world : 10; // 0x0:0
      u32 index : 10; // 0x0:10
      u32 valid : 1; // 0x0:20
    };
  };
  u32 f4; // 0x4
};

// FUNCTION: LEGOBATMAN 0x005edb90
i32 FUN_005edb90(Unk5edb90Id *out, WORLDINFO_s *world, char *item) {
  if (out) {
    memset(out, 0, 8);
    if (world == 0)
      world = ((WORLDINFO_s *)WORLD);
    if (item && world && world->ents_5230) {
      ((Unk5edb90Id *)out)->world = world->f120;
      ((Unk5edb90Id *)out)->index = (item - world->ents_5230) / 0x12c;
      out->f4 = ((GIZMOBLOWUP_s *)item)->saa;
      ((Unk5edb90Id *)out)->valid = 1;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005edc20
char *FUN_005edc20(WORLDINFO_s *world, u32 *id) {
  if (world == 0) {
    world = ((WORLDINFO_s *)WORLD);
    if (world == 0)
      return 0;
  }
  if (id != 0) {
    u32 v = *id;
    if ((v & 0x100000) && (v & 0x3ff) == world->f120 &&
        ((v >> 10) & 0x3ff) < world->f5228) {
      return world->ents_5230 + ((v >> 10) & 0x3ff) * 0x12c;
    }
  }
  return 0;
}

i32 g_unk00aca008;

// FUNCTION: LEGOBATMAN 0x005edc80
void FUN_005edc80() {
  memset(g_unk00ac9ce8, 0, 0x300);
  g_unk00aca008 = 0;
}

// FUNCTION: LEGOBATMAN 0x005edca0
Unk005edce0Ent *FUN_005edca0(void) {
  Unk005edce0Ent *s = g_unk00ac9ce8;
  i32 i = 0;
  i32 one = 1;
  do {
    if (!(s->flags_14 & one)) {
      memset(s, 0, 0x18);
      *(i16 *)&s->id = -1;
      return s;
    }
    i += one;
    s++;
  } while (i < 32);
  return 0;
}

struct UnkDstView {
  char pad0[4];
  u32 f4;
  u32 f8;
  char pad1[8];
  u16 f14;
};

struct LEVELDATA_s;
extern LEVELDATA_s *NewLData;
extern i32 HIGHGAMEOBJECT;
struct GameObject_s;
struct GameObject_s;
extern GameObject_s *Obj;
extern i32 g_unk00aca008;
struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00ab3960
extern GameObject_s *Player[8];


// FUNCTION: LEGOBATMAN 0x005edce0
void FUN_005edce0(CreditsObj_s *) {
  i32 i;
  if (((i32)NewLData) != 0) {
    g_unk00aca008 = 1;
    char *o = (char *)((GameObject_s *)Obj);
    for (i = 0; i < HIGHGAMEOBJECT; i++) {
      if (((GameObject_s *)o)->b1fc & 1) {
        u16 pi = *(u16 *)&((GameObject_s *)o)->sb54;
        if (pi != 0xffff) {
          DeletePlatinst((i16)pi);
          *(u16 *)&((GameObject_s *)o)->sb54 = 0xffff;
          ((GameObject_s *)o)->bb57 = 0;
        }
      }
      o += 0x1648;
    }
  } else {
    g_unk00aca008 = 0;
  }
  Unk005edce0Ent *ents = &((Unk005edce0Ent *)g_unk00ac9ce8)[1];
  for (i32 k = 0; k < 8; k++, ents += 4) {
    {
      u16 f = ents[-1].flags;
      if ((f & 1) && !(f & 2)) {
        ents[-1].flags = f & 0xfffe;
      }
    }
    {
      u16 f = ents[0].flags;
      if ((f & 1) && !(f & 2)) {
        ents[0].flags = f & 0xfffe;
      }
    }
    {
      u16 f = ents[1].flags;
      if ((f & 1) && !(f & 2)) {
        ents[1].flags = f & 0xfffe;
      }
    }
    {
      u16 f = ents[2].flags;
      if ((f & 1) && !(f & 2)) {
        ents[2].flags = f & 0xfffe;
      }
    }
  }
  for (i = 0; i < 8; i++) {
    char *pl = (char *)Player[i];
    if (pl != 0 && (((GameObject_s *)pl)->flags1fc & 1) &&
        (((GameObject_s *)pl)->flags1fc & 0x1000)) {
      NULISTHDR *list = &((GameObject_s *)pl)->list;
      for (NULISTLNK *n = NuListGetHead(list); n != 0;
           n = NuListGetNext(list, n)) {
        u8 nf = *((u8 *)n + 0x25);
        if ((nf & 1) && !(nf & 2)) {
          continue;
        }
        Unk005edce0Ent *e = (Unk005edce0Ent *)FUN_005edca0();
        if (e == 0) {
          continue;
        }
        e->flags |= 1;
        e->a = *(u32 *)((u8 *)n + 8);
        e->b = *(u32 *)((u8 *)n + 0xc);
        e->c = *(u32 *)((u8 *)n + 0x10);
        e->id = ((GameObject_s *)pl)->player_index;
        e->d = *(f32 *)((u8 *)n + 0x20);
        {
          u8 t = *((u8 *)n + 0x26);
          if (t == 2 || t == 3) {
            e->flags |= 4;
          }
        }
        if (*(void **)&((GameObject_s *)pl)->item_b20 == (void *)n) {
          e->flags |= 8;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005edec0
void FUN_005edec0(PIItemId *src) {
  if (src && (src->flags & 0x100000)) {
    UnkDstView *d = (UnkDstView *)FUN_005edca0();
    if (d) {
      d->f14 |= 1;
      d->f4 = src->flags;
      d->f8 = src->plug_flags;
      d->f14 |= 2;
    }
  }
}

struct WORLDINFO_s;

struct Unk5edf00Type {
  char pad0[0x20]; // 0x0
  char name[0x10]; // 0x20
  u64 flags; // 0x30
  u8 pad_38[0xc8 - 0x38];
  i16 f_c8; // 0xc8
  u8 pad_ca[0xfb - 0xca];
  u8 id; // 0xfb
  u8 pad_fc[0x118 - 0xfc];
};

// FUNCTION: LEGOBATMAN 0x005edf00
void FUN_005edf00(WORLDINFO_s *world) {
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)&(&ADataList[g_unk009629c4])->player_item_types;
    if (area != 0) {
      Unk5edf00Type *t = (Unk5edf00Type *)area->types;
      for (i32 i = 0; i < area->count; i++, t++) {
        if ((t->flags & 1) != 0) {
          t->id = (u8)BoltType_FindIDByName(t->name, world);
        }
      }
    }
  }
  if (PlayerItemTypeSys != 0) {
    Unk5edf00Type *t = (Unk5edf00Type *)PlayerItemTypeSys->types;
    for (i32 i = 0; i < PlayerItemTypeSys->count; i++, t++) {
      if ((t->flags & 1) != 0) {
        t->id = (u8)BoltType_FindIDByName(t->name, world);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005ee0f0
i16 PlayerItemType_FindIXFromName(char *name) {
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)&(&ADataList[g_unk009629c4])->player_item_types;
    if (area != 0) {
      u8 *t = area->types;
      for (i16 i = 0; i < area->count; i++, t += 0x118) {
        if (NuStrICmp(name, (char *)t) == 0) {
          return t[0xfe];
        }
      }
    }
  }
  if (PlayerItemTypeSys != 0) {
    u8 *t = PlayerItemTypeSys->types;
    for (i16 i = 0; i < PlayerItemTypeSys->count; i++, t += 0x118) {
      if (NuStrICmp(name, (char *)t) == 0) {
        return t[0xfe];
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005edfb0
u8 *FUN_005edfb0(i32 level_object) {
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)&(&ADataList[g_unk009629c4])->player_item_types;
    if (area != 0) {
      u8 *t = area->types;
      for (i32 i = 0; i < area->count; i++, t += 0x118) {
        if (((Unk5edf00Type *)t)->f_c8 == level_object) {
          return t;
        }
      }
    }
  }
  if (PlayerItemTypeSys != 0) {
    u8 *t = PlayerItemTypeSys->types;
    for (i32 i = 0; i < PlayerItemTypeSys->count; i++, t += 0x118) {
      if (((Unk5edf00Type *)t)->f_c8 == level_object) {
        return t;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005ee030
u8 *PlayerItemType_FindFromSpecial(nuhspecial_s *special) {
  if (special == 0) {
    return 0;
  }
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)&(&ADataList[g_unk009629c4])->player_item_types;
    if (area != 0) {
      u8 *t = area->types;
      for (i32 i = 0; i < area->count; i++, t += 0x118) {
        if (NuSpecialCompare((nuhspecial_s *)special,
                             (nuhspecial_s *)(t + 0x100)) != 0) {
          return t;
        }
      }
    }
  }
  if (PlayerItemTypeSys != 0) {
    u8 *t = PlayerItemTypeSys->types;
    for (i32 i = 0; i < PlayerItemTypeSys->count; i++, t += 0x118) {
      if (NuSpecialCompare((nuhspecial_s *)special,
                           (nuhspecial_s *)(t + 0x100)) != 0) {
        return t;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005ee1a0
__declspec(noinline) PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix) {
  if (ix < 0) {
    return 0;
  }
  PLAYERITEMTYPESYS_s *global = PlayerItemTypeSys;
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)&(&ADataList[g_unk009629c4])->player_item_types;
    if (area != 0) {
      i32 local = ix;
      if (global != 0) {
        local -= global->count;
      }
      if (local >= 0 && local < area->count) {
        return (PLAYERITEMTYPE_s *)(area->types + local * 0x118);
      }
    }
  }
  if (global != 0 && ix < global->count) {
    return (PLAYERITEMTYPE_s *)(global->types + ix * 0x118);
  }
  return 0;
}

struct Unk5ee210Loc {
  i16 id;
  u16 mask;
  f32 off0, off1, off2;
  i32 rot0, rot1, rot2;
  f32 scale;
  u8 flags;
  u8 pad21, pad22, pad23;
};
i16 DefinedLocators_FindIX(char *name);

static __forceinline void Unk5ee210Init(Unk5ee210Loc *l) {
  memset(l, 0, sizeof(*l));
  l->scale = 1.0f;
  l->id = -1;
}

// FUNCTION: LEGOBATMAN 0x005ee210
i16 PlayerItemTypeSys_ParseLocator(NUFPAR *par, PLAYERITEMTYPE_s *type,
                                   i32 mode) {
  Unk5ee210Loc local;
  Unk5ee210Loc *loc = &local;
  Unk5ee210Init(loc);
  if (NuFParGetLine(par) != 0) {
    do {
      if (NuFParGetWord(par) == 0)
        continue;
      if (NuStrICmp(par->word_buf, "}") == 0)
        break;
      if (NuStrICmp(par->word_buf, "locator") == 0) {
        if (NuFParGetWord(par) == 0)
          continue;
        i32 ix = DefinedLocators_FindIX(par->word_buf);
        if (ix < 0)
          continue;
        switch (mode) {
        case 0:
          loc = (Unk5ee210Loc *)&type->f5c;
          if (loc->id == ix)
            goto set;
          break;
        case 1: {
          Unk5ee210Loc *a = (Unk5ee210Loc *)((u8 *)type + 0x80);
          Unk5ee210Loc *b = (Unk5ee210Loc *)((u8 *)type + 0xa4);
          loc = 0;
          for (i32 j = 0; j < 2; j++) {
            Unk5ee210Loc *s = (Unk5ee210Loc *)((u8 *)type + 0x80) + j;
            if (s->id == ix)
              loc = s;
          }
          if (loc != 0)
            goto set;
          i8 *cnt = (i8 *)type + 0xfd;
          if (*cnt >= 2)
            goto set;
          loc = (Unk5ee210Loc *)((u8 *)type + 0x80 + *cnt * 0x24);
          (*cnt)++;
          break;
        }
        default:
          goto set;
        }
        Unk5ee210Init(loc);
      set:
        loc->id = ix;
      } else if (NuStrICmp(par->word_buf, "maya_offset") == 0) {
        for (i32 i = 0; i < 3; i++) {
          f32 f = NuFParGetFloat(par) * 0.1f;
          (&loc->off0)[i] = f;
          if (f != 0.0f)
            loc->flags |= 1;
        }
        loc->off2 = -loc->off2;
      } else if (NuStrICmp(par->word_buf, "offset") == 0) {
        for (i32 i = 0; i < 3; i++) {
          f32 f = NuFParGetFloat(par);
          (&loc->off0)[i] = f;
          if (f != 0.0f)
            loc->flags |= 1;
        }
      } else if (NuStrICmp(par->word_buf, "maya_rot") == 0) {
        for (i32 i = 0; i < 3; i++) {
          (&loc->rot0)[i] = (i32)(NuFParGetInt(par) * 182.04444885253906);
          if ((&loc->rot0)[i] != 0)
            loc->flags |= 2;
        }
        loc->rot0 = -loc->rot0;
        loc->rot1 = -loc->rot1;
      } else if (NuStrICmp(par->word_buf, "rot") == 0) {
        for (i32 i = 0; i < 3; i++) {
          (&loc->rot0)[i] = (i32)(NuFParGetInt(par) * 182.04444885253906);
          if ((&loc->rot0)[i] != 0)
            loc->flags |= 2;
        }
      } else if (NuStrICmp(par->word_buf, "scale") == 0) {
        loc->scale = NuFParGetFloat(par);
      } else if (NuStrICmp(par->word_buf, "also_occupies") == 0) {
        if (NuFParGetWord(par) != 0) {
          i32 ix = DefinedLocators_FindIX(par->word_buf);
          if (ix < 0) {
            Unk_005ed9a0(par->word_buf);
          } else if (ix > 0x10) {
            Unk_005ed9a0(par->word_buf);
          } else {
            loc->mask |= (u16)(1 << ix);
          }
        }
      }
    } while (NuFParGetLine(par) != 0);
    if (loc->id != -1)
      loc->mask |= (u16)(1 << loc->id);
  }
  return loc->id;
}

// Same layout as PLAYERITEMTYPE_s below; this is the whole of it.
struct ItemTypeDef {
  char name[0x20];         // 0x00
  char bolt_type[0x10];    // 0x20
  u64 flags;               // 0x30
  f32 hold_time;           // 0x38
  f32 respawn_time;        // 0x3c
  f32 lifetime;            // 0x40
  nuvec_s special_offset;  // 0x44
  nuvec_s shoot_offset;    // 0x50
  Unk5ee210Loc hold;       // 0x5c
  Unk5ee210Loc putaway[2]; // 0x80
  i16 level_object;        // 0xc8
  i16 throw_action;
  i16 bash_action;
  i16 idle_action;
  i16 in_action;
  i16 out_action;
  i16 shoot_action;
  i16 shootback_action;
  i16 shootleft_action;
  i16 shootright_action;
  i16 run_action;
  i16 walk_action;
  i16 tiptoe_action;
  i16 jump_action;
  i16 land_action; // 0xe4
  i16 sfx_pickup;
  i16 sfx_putdown;
  i16 sfx_shoot;
  i16 sfx_smash;
  i16 sfx_update;
  i16 sfx_putaway;
  i16 sfx_takeout;
  i16 sfx_bash;     // 0xf4
  u16 plug_mask;    // 0xf6
  i16 terrain_id;   // 0xf8
  u8 max_ammo;      // 0xfa
  u8 bolt_id;       // 0xfb
  u8 rating;        // 0xfc
  i8 putaway_count; // 0xfd
  u8 index;         // 0xfe
  u8 padff;
  nuhspecial_s special; // 0x100
  i16 gdeb_kill[3];     // 0x10c
  i16 pdeb_kill[3];     // 0x112
};

i32 PARTLookupType(char *name);
i32 LevelObject_FindIndexFromName(char *name);
// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;

// FUNCTION: LEGOBATMAN 0x005ee5a0
PLAYERITEMTYPESYS_s *PlayerItemTypeSys_Load(char *file, nugscn_s *scene,
                                            variptr_u *buffer,
                                            variptr_u *buffer_end) {
  PLAYERITEMTYPESYS_s *types = 0;
  i32 handle = NuFileOpen(file, 0);
  if (handle != 0) {
    i32 count = 0;
    NUFPAR *par = NuFParOpen(handle);
    if (par != 0) {
      while (NuFParGetLine(par) != 0) {
        if (NuFParGetWord(par) != 0 &&
            NuStrICmp("item_type", par->word_buf) == 0) {
          count++;
        }
      }
      NuFParClose(par);
      if (count != 0) {
        types = (PLAYERITEMTYPESYS_s *)GameBufferAlloc(buffer, buffer_end,
                                                sizeof(PLAYERITEMTYPESYS_s));
        if (types != 0) {
          types->types_0 = (ItemTypeDef *)GameBufferAlloc(
              buffer, buffer_end, count * sizeof(ItemTypeDef));
          if (types->types_0 != 0) {
            par = NuFParOpen(handle);
            if (par != 0) {
              i32 in_type = 0;
              while (NuFParGetLine(par) != 0) {
                if (NuFParGetWord(par) == 0) {
                  continue;
                }
                if (in_type != 0) {
                  if (NuStrICmp(par->word_buf, "}") == 0) {
                    if (NuStrLen(types->types_0[types->count].name) != 0) {
                      if (types->types_0[types->count].hold.id != -1) {
                        if (types->types_0[types->count].hold.id ==
                            DefinedLocators_FindIX("left_hand")) {
                          types->types_0[types->count].flags |= 0x400;
                        } else {
                          types->types_0[types->count].flags |= 0x800;
                        }
                      }
                      types->types_0[types->count].index = types->count;
                      if (PlayerItemTypeSys != 0) {
                        types->types_0[types->count].index +=
                            PlayerItemTypeSys->count;
                      }
                      types->count++;
                    }
                    in_type = 0;
                  } else if (NuStrICmp(par->word_buf, "obj") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      NuStrNCpy(types->types_0[types->count].name, par->word_buf,
                                0x20);
                      if (PlayerItemTypeSys != 0) {
                        ItemTypeDef *base =
                            (ItemTypeDef *)PlayerItemType_FindFromIx(
                                PlayerItemType_FindIXFromName(par->word_buf));
                        if (base != 0) {
                          types->types_0[types->count] = *base;
                        }
                      }
                      if (NuSpecialFind(scene,
                                        &types->types_0[types->count].special,
                                        par->word_buf, 1) == 0) {
                        NuSpecialFind(things_scene,
                                      &types->types_0[types->count].special,
                                      "defaultitem", 1);
                      }
                      types->types_0[types->count].level_object =
                          LevelObject_FindIndexFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "reference") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      if (PlayerItemTypeSys != 0) {
                        ItemTypeDef *base =
                            (ItemTypeDef *)PlayerItemType_FindFromIx(
                                PlayerItemType_FindIXFromName(par->word_buf));
                        if (base != 0) {
                          char name[0x20];
                          NuStrNCpy(name, types->types_0[types->count].name,
                                    0x20);
                          i16 level_object =
                              types->types_0[types->count].level_object;
                          nuhspecial_s special =
                              types->types_0[types->count].special;
                          types->types_0[types->count] = *base;
                          NuStrNCpy(types->types_0[types->count].name, name,
                                    0x20);
                          types->types_0[types->count].level_object =
                              level_object;
                          types->types_0[types->count].special = special;
                        }
                      }
                    }
                  } else if (NuStrICmp(par->word_buf, "maya_special_offset") ==
                             0) {
                    types->types_0[types->count].special_offset.x =
                        NuFParGetFloat(par) * 0.1f;
                    types->types_0[types->count].special_offset.y =
                        NuFParGetFloat(par) * 0.1f;
                    types->types_0[types->count].special_offset.z =
                        NuFParGetFloat(par) * -0.1f;
                  } else if (NuStrICmp(par->word_buf, "special_offset") == 0) {
                    types->types_0[types->count].special_offset.x =
                        NuFParGetFloat(par);
                    types->types_0[types->count].special_offset.y =
                        NuFParGetFloat(par);
                    types->types_0[types->count].special_offset.z =
                        NuFParGetFloat(par);
                  } else if (NuStrICmp(par->word_buf, "maya_shoot_offset") ==
                             0) {
                    types->types_0[types->count].shoot_offset.x =
                        NuFParGetFloat(par) * 0.1f;
                    types->types_0[types->count].shoot_offset.y =
                        NuFParGetFloat(par) * 0.1f;
                    types->types_0[types->count].shoot_offset.z =
                        NuFParGetFloat(par) * -0.1f;
                  } else if (NuStrICmp(par->word_buf, "shoot_offset") == 0) {
                    types->types_0[types->count].shoot_offset.x =
                        NuFParGetFloat(par);
                    types->types_0[types->count].shoot_offset.y =
                        NuFParGetFloat(par);
                    types->types_0[types->count].shoot_offset.z =
                        NuFParGetFloat(par);
                  } else if (NuStrICmp(par->word_buf, "max_ammo") == 0) {
                    types->types_0[types->count].max_ammo = NuFParGetInt(par);
                  } else if (NuStrICmp(par->word_buf, "rating") == 0) {
                    types->types_0[types->count].rating = NuFParGetInt(par);
                  } else if (NuStrICmp(par->word_buf, "hold_time") == 0) {
                    types->types_0[types->count].hold_time = NuFParGetFloat(par);
                  } else if (NuStrICmp(par->word_buf, "respawn_time") == 0) {
                    types->types_0[types->count].respawn_time =
                        NuFParGetFloat(par);
                  } else if (NuStrICmp(par->word_buf, "lifetime") == 0) {
                    types->types_0[types->count].lifetime = NuFParGetFloat(par);
                  } else if (NuStrICmp(par->word_buf, "throw_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].throw_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "bash_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].bash_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "idle_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].idle_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "in_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].in_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "out_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].out_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "shoot_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].shoot_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "shootback_action") ==
                             0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].shootback_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "shootleft_action") ==
                             0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].shootleft_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "shootright_action") ==
                             0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].shootright_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "run_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].run_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "walk_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].walk_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "tiptoe_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].tiptoe_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "jump_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].jump_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "land_action") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].land_action =
                          ActionFromName(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "bolttype") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      NuStrNCpy(types->types_0[types->count].bolt_type,
                                par->word_buf, 0x10);
                    }
                  } else if (NuStrICmp(par->word_buf, "plug_id") == 0) {
                    u32 id = NuFParGetInt(par);
                    if (id >= 1 && id <= 16) {
                      types->types_0[types->count].plug_mask |= 1 << (id - 1);
                    }
                  } else if (NuStrICmp(par->word_buf, "terrain_id") == 0) {
                    types->types_0[types->count].terrain_id = NuFParGetInt(par);
                  } else if (NuStrICmp(par->word_buf, "gdeb_kill") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      for (i32 i = 0; i < 3; i++) {
                        if (types->types_0[types->count].gdeb_kill[i] == -1) {
                          types->types_0[types->count].gdeb_kill[i] =
                              LookupDebrisEffect(par->word_buf);
                          break;
                        }
                      }
                    }
                  } else if (NuStrICmp(par->word_buf, "pdeb_kill") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      for (i32 i = 0; i < 3; i++) {
                        if (types->types_0[types->count].pdeb_kill[i] == -1) {
                          types->types_0[types->count].pdeb_kill[i] =
                              PARTLookupType(par->word_buf);
                          break;
                        }
                      }
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_pickup") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].sfx_pickup =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_putdown") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].sfx_putdown =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_shoot") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].sfx_shoot =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_smash") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].sfx_smash =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_update") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].sfx_update =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_putaway") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].sfx_putaway =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_takeout") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].sfx_takeout =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "sfx_bash") == 0) {
                    if (NuFParGetWord(par) != 0) {
                      types->types_0[types->count].sfx_bash =
                          GetSfxId(par->word_buf);
                    }
                  } else if (NuStrICmp(par->word_buf, "gun") == 0) {
                    types->types_0[types->count].flags |= 0x1;
                  } else if (NuStrICmp(par->word_buf, "bash") == 0) {
                    types->types_0[types->count].flags |= 0x4;
                  } else if (NuStrICmp(par->word_buf, "throw") == 0) {
                    types->types_0[types->count].flags |= 0x2;
                  } else if (NuStrICmp(par->word_buf, "smash") == 0) {
                    types->types_0[types->count].flags |= 0x8;
                  } else if (NuStrICmp(par->word_buf, "dig") == 0) {
                    types->types_0[types->count].flags |= 0x10;
                  } else if (NuStrICmp(par->word_buf, "mechanic") == 0) {
                    types->types_0[types->count].flags |= 0x20;
                  } else if (NuStrICmp(par->word_buf, "paddle") == 0) {
                    types->types_0[types->count].flags |= 0x40;
                  } else if (NuStrICmp(par->word_buf, "banana") == 0) {
                    types->types_0[types->count].flags |= 0x100;
                  } else if (NuStrICmp(par->word_buf, "torch") == 0) {
                    types->types_0[types->count].flags |= 0x80;
                  } else if (NuStrICmp(par->word_buf, "crank_handle") == 0) {
                    types->types_0[types->count].flags |= 0x200;
                  } else if (NuStrICmp(par->word_buf, "explode") == 0) {
                    types->types_0[types->count].flags |= 0x1000;
                  } else if (NuStrICmp(par->word_buf, "damage") == 0) {
                    types->types_0[types->count].flags |= 0x2000;
                  } else if (NuStrICmp(par->word_buf, "cannot_be_put_away") ==
                             0) {
                    types->types_0[types->count].flags |= 0x4000;
                  } else if (NuStrICmp(par->word_buf, "hide_inside") == 0) {
                    types->types_0[types->count].flags |= 0x8000;
                  } else if (NuStrICmp(par->word_buf, "metal") == 0) {
                    types->types_0[types->count].flags |= 0x10000;
                  } else if (NuStrICmp(par->word_buf, "spear") == 0) {
                    types->types_0[types->count].flags |= 0x20000;
                  } else if (NuStrICmp(par->word_buf, "machinegun") == 0) {
                    types->types_0[types->count].flags |= 0x40001;
                  } else if (NuStrICmp(par->word_buf, "book") == 0) {
                    types->types_0[types->count].flags |= 0x100000;
                  } else if (NuStrICmp(par->word_buf, "supercarry") == 0) {
                    types->types_0[types->count].flags |= 0x80000;
                  } else if (NuStrICmp(par->word_buf, "whip") == 0) {
                    types->types_0[types->count].flags |= 0x200000;
                  } else if (NuStrICmp(par->word_buf, "no_bounce") == 0) {
                    types->types_0[types->count].flags |= 0x400000;
                  } else if (NuStrICmp(par->word_buf, "can_destroy_shiny") ==
                             0) {
                    types->types_0[types->count].flags |= 0x800000;
                  } else if (NuStrICmp(par->word_buf, "throw_cant_stun") == 0) {
                    types->types_0[types->count].flags |= 0x1000000;
                  } else if (NuStrICmp(par->word_buf, "sword") == 0) {
                    types->types_0[types->count].flags |= 0x2000000;
                  } else if (NuStrICmp(par->word_buf, "can_pickup_thrown") ==
                             0) {
                    types->types_0[types->count].flags |= 0x4000000;
                  } else if (NuStrICmp(par->word_buf,
                                       "can_throw_with_attack_button") == 0) {
                    types->types_0[types->count].flags |= 0x8000000;
                  } else if (NuStrICmp(par->word_buf, "ai_can_throw") == 0) {
                    types->types_0[types->count].flags |= 0x10000002;
                  } else if (NuStrICmp(par->word_buf, "dont_drop_when_die") ==
                             0) {
                    types->types_0[types->count].flags |= 0x20000000;
                  } else if (NuStrICmp(par->word_buf,
                                       "cannot_snatch_off_opponent") == 0) {
                    types->types_0[types->count].flags |= 0x8000000000ull;
                  } else if (NuStrICmp(par->word_buf, "cannot_whip_grab") ==
                             0) {
                    types->types_0[types->count].flags |= 0x40000000;
                  } else if (NuStrICmp(par->word_buf, "explode_on_impact") ==
                             0) {
                    types->types_0[types->count].flags |= 0x80000000;
                  } else if (NuStrICmp(par->word_buf, "combo") == 0) {
                    types->types_0[types->count].flags |= 0x100000000ull;
                  } else if (NuStrICmp(par->word_buf, "target_auto_collects") ==
                             0) {
                    types->types_0[types->count].flags |= 0x200000000ull;
                  } else if (NuStrICmp(par->word_buf, "can_shoot_and_run") ==
                             0) {
                    types->types_0[types->count].flags |= 0x400000000ull;
                  } else if (NuStrICmp(par->word_buf, "pickup_glow") == 0) {
                    types->types_0[types->count].flags |= 0x800000000ull;
                  } else if (NuStrICmp(par->word_buf, "pickup_show") == 0) {
                    types->types_0[types->count].flags |= 0x1000000000ull;
                  } else if (NuStrICmp(par->word_buf, "party_cant_use") == 0) {
                    types->types_0[types->count].flags |= 0x2000000000ull;
                  } else if (NuStrICmp(par->word_buf, "wrong_grail") == 0) {
                    types->types_0[types->count].flags |= 0x4000000000ull;
                  } else if (NuStrICmp(par->word_buf, "can_shoot_shiny") == 0) {
                    types->types_0[types->count].flags |= 0x10000000000ull;
                  } else if (NuStrICmp(par->word_buf,
                                       "pushbackactiveplayers") == 0) {
                    types->types_0[types->count].flags |= 0x20000000000ull;
                  } else if (NuStrICmp(par->word_buf, "hold_locator") == 0) {
                    PlayerItemTypeSys_ParseLocator(
                        par, (PLAYERITEMTYPE_s *)&types->types_0[types->count],
                        0);
                  } else if (NuStrICmp(par->word_buf, "putaway_locator") == 0) {
                    if (types->types_0[types->count].putaway_count < 2) {
                      PlayerItemTypeSys_ParseLocator(
                          par, (PLAYERITEMTYPE_s *)&types->types_0[types->count],
                          1);
                    } else {
                      PlayerItemTypeSys_ParseLocator(par, 0, 2);
                    }
                  }
                } else if (NuStrICmp(par->word_buf, "item_type") == 0) {
                  in_type = 1;
                  memset(&types->types_0[types->count], 0, sizeof(ItemTypeDef));
                  types->types_0[types->count].throw_action = -1;
                  types->types_0[types->count].bash_action = -1;
                  types->types_0[types->count].idle_action = -1;
                  types->types_0[types->count].in_action = -1;
                  types->types_0[types->count].out_action = -1;
                  types->types_0[types->count].shoot_action = -1;
                  types->types_0[types->count].shootback_action = -1;
                  types->types_0[types->count].shootleft_action = -1;
                  types->types_0[types->count].shootright_action = -1;
                  types->types_0[types->count].run_action = -1;
                  types->types_0[types->count].walk_action = -1;
                  types->types_0[types->count].tiptoe_action = -1;
                  types->types_0[types->count].jump_action = -1;
                  types->types_0[types->count].land_action = -1;
                  types->types_0[types->count].hold_time = 5.0f;
                  types->types_0[types->count].respawn_time = 10.0f;
                  for (i32 i = 0; i < 3; i++) {
                    types->types_0[types->count].gdeb_kill[i] = -1;
                    types->types_0[types->count].pdeb_kill[i] = -1;
                  }
                  types->types_0[types->count].sfx_pickup = -1;
                  types->types_0[types->count].sfx_putdown = -1;
                  types->types_0[types->count].sfx_shoot = -1;
                  types->types_0[types->count].sfx_smash = -1;
                  types->types_0[types->count].sfx_update = -1;
                  types->types_0[types->count].sfx_putaway = -1;
                  types->types_0[types->count].sfx_takeout = -1;
                  types->types_0[types->count].sfx_bash = -1;
                  types->types_0[types->count].terrain_id = -1;
                  types->types_0[types->count].hold.id = -1;
                  for (i32 j = 0; j < 2; j++) {
                    types->types_0[types->count].putaway[j].id = -1;
                  }
                }
              }
              NuFParClose(par);
            }
          }
        }
      }
    }
    NuFileClose(handle);
  }
  return (PLAYERITEMTYPESYS_s *)types;
}

// FUNCTION: LEGOBATMAN 0x005f0250
void PlayerItemTypeSys_LoadGlobal(char *file, nugscn_s *scene,
                                  variptr_u *buffer, variptr_u *buffer_end) {
  if (PlayerItemTypeSys != 0)
    Unk005ed990(file);
  PlayerItemTypeSys = PlayerItemTypeSys_Load(file, scene, buffer, buffer_end);
}

struct Unk5f06a0View {
  char pad0[0x238];
  i32 field238;
};

void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);

// PlayerItemType_FindFromIx, inlined at the loop tail only.
static __forceinline PLAYERITEMTYPE_s *Unk_FindFromIxInline(i32 ix) {
  if (ix < 0) {
    return 0;
  }
  PLAYERITEMTYPESYS_s *global = PlayerItemTypeSys;
  if (g_unk009629c4 != -1) {
    PLAYERITEMTYPESYS_s *area =
        *(PLAYERITEMTYPESYS_s **)&(&ADataList[g_unk009629c4])->player_item_types;
    if (area != 0) {
      i32 local = ix;
      if (global != 0) {
        local -= global->count;
      }
      if (local >= 0 && local < area->count) {
        return (PLAYERITEMTYPE_s *)(area->types + local * 0x118);
      }
    }
  }
  if (global != 0 && ix < global->count) {
    return (PLAYERITEMTYPE_s *)(global->types + ix * 0x118);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f0290
void FUN_005f0290(i32 unused, i32 *ids, i32 *count, i32 maximum) {
  i32 ix = 0;
  PLAYERITEMTYPE_s *t = PlayerItemType_FindFromIx(0);
  while (t != 0) {
    u16 *s = (u16 *)t;
    if (s[0xe6 / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xe6 / 2], ids, count, maximum);
    if (s[0xe8 / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xe8 / 2], ids, count, maximum);
    if (s[0xea / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xea / 2], ids, count, maximum);
    if (s[0xec / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xec / 2], ids, count, maximum);
    if (s[0xee / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xee / 2], ids, count, maximum);
    if (s[0xf0 / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xf0 / 2], ids, count, maximum);
    if (s[0xf2 / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xf2 / 2], ids, count, maximum);
    if (s[0xf4 / 2] != 0xffff)
      AddLevelSfxFromId((i16)s[0xf4 / 2], ids, count, maximum);
    ix++;
    t = Unk_FindFromIxInline(ix);
  }
}

// FUNCTION: LEGOBATMAN 0x005f0480
void PlayerItem_ReleaseBlowup(u32 *id, u32 flag) {
  if (id != 0) {
    char *p = FUN_005edc20((WORLDINFO_s *)WORLD, id);
    if (p != 0) {
      u16 v = ((GIZMOBLOWUP_s *)p)->b122;
      if (v & 0x20) {
        ((GIZMOBLOWUP_s *)p)->b122 = v ^ (((flag << 5) ^ v) & 0x20);
      }
      ((GIZMOBLOWUP_s *)p)->flags &= 0xdfffffff;
      memset(id, 0, 8);
    }
  }
}

extern f32 FRAMETIME;
extern i32 g_unk00aca8f8;
f32 g_unk00ac9fe8;
i32 g_unk00ac9fec;

// FUNCTION: LEGOBATMAN 0x005f0420
void FUN_005f0420(void) {
  g_unk00ac9fec = 0;
  if (g_unk00aca8f8 != 0) {
    g_unk00ac9fe8 = 1.0f;
    return;
  }
  f32 z = 0.0f;
  if (g_unk00ac9fe8 > z) {
    g_unk00ac9fe8 = g_unk00ac9fe8 - FRAMETIME;
    if (g_unk00ac9fe8 < z) {
      g_unk00ac9fe8 = z;
      g_unk00ac9fec = 1;
    }
  }
}

struct Unk5f04d0Inner {
  u8 pad0[0x30]; // 0x0
  union {
    i32 f30; // 0x30
    u64 flags; // 0x30
  };
  u8 pad_38[0xe8 - 0x38];
  u16 fe8; // 0xe8
  u8 pad_ea[0xec - 0xea];
};

i32 (*g_unk00ac9ff4)(PART_s *, i32);
extern const f64 g_unk008513a0;
static f32 NuFabs(f32 f);

// FUNCTION: LEGOBATMAN 0x005f04d0
i32 FUN_005f04d0(PART_s *p, i32 v) {
  if (p->f238 == v)
    return 1;
  u64 flags = p->type_244->flags;
  if (flags & 0x80000000) {
    if (g_unk00ac9ff4) {
      g_unk00ac9ff4(p, 0);
    }
    return 1;
  }
  if ((flags & 0x8000) || (flags & 0x100) ||
      ObjHitObj((GameObject_s *)*(void **)&p->objd4, (GameObject_s *)v,
                p->damage, p->force_flags, 0,
                1) != 2 ||
      (p->type_244->flags & 0x2020000) == 0) {
    if (p->type_244->fe8 != 0xffff) {
      GameAudio_PlaySfxById((i16)p->type_244->fe8, &p->pos, 0,
                            0);
    }
    if ((p->type_244->flags & 0x2020000) == 0) {
      p->flags10c |= 0x80;
      PartRandomizeSeedsUnk((char *)p);
    }
    NUANG ang = NuAngSub(0xa000, qrand() / 4);
    NuVecRotateY(&p->v80, &p->v80, ang);
    p->v80.min[0] *= 0.25;
    p->f_1c0 = 0;
    p->v80.min[2] *= 0.25;
    p->v80.min[1] = NuFabs(p->v80.min[1]);
  }
  *(i32 *)&p->f1b4 = 0;
  return 1;
}

struct Unk5f0650Data {
  char pad0[0x3c];
  f32 f3c;
};
struct Unk5f0650Obj {
  char pad0[0x100];
  f32 f100;
  char pad104[0x148 - 0x104];
  u32 f148;
  char pad14c[0x1c0 - 0x14c];
  i32 f1c0;
  char pad1c4[0x21a - 0x1c4];
  u8 f21a;
  char pad21b[0x23d - 0x21b];
  u8 f23d;
  char pad23e[0x244 - 0x23e];
  Unk5f0650Data *f244;
};

// FUNCTION: LEGOBATMAN 0x005f0650
void FUN_005f0650(Unk5f0650Obj *obj) {
  Unk5f0650Data *d = obj->f244;
  if (d != 0) {
    obj->f23d = 0;
    if (d->f3c != 0.0f) {
      if ((obj->f21a & 0x10) != 0)
        obj->f100 = d->f3c;
      else
        obj->f100 = 1.0f;
    } else {
      obj->f100 = 0.0f;
    }
    obj->f1c0 = 0;
  } else {
    obj->f148 &= ~1;
  }
}

// FUNCTION: LEGOBATMAN 0x005f06a0
__declspec(noinline) void SetUnk5f06a0Field238(Unk5f06a0View *p, i32 v) {
  if (p != 0)
    p->field238 = v;
}

struct Unk5f06c0Data {
  char pad0[0x30];
  u64 flags;
  char pad38[0xe8 - 0x38];
  i16 sfx;
};
struct Unk5f06c0Obj {
  char pad0[0x30];
  nuvec_s f30;
  char pad3c[0x80 - 0x3c];
  nuvec_s vel;
  char pad8c[0x244 - 0x8c];
  Unk5f06c0Data *f244;
};

// FUNCTION: LEGOBATMAN 0x005f06c0
void FUN_005f06c0(Unk5f06c0Obj *obj) {
  Unk5f06c0Data *d = obj->f244;
  if ((d->flags & 0x2000000) != 0)
    NuVecScale(&obj->vel, &obj->vel, 0.2f);
  if (d->sfx != -1)
    GameAudio_PlaySfxById(d->sfx, &obj->f30, 0, 0);
}

struct Unk5f10c0Inner {
  char pad0[0xfb];
  signed char f_fb;
};
struct Unk5f10c0Mid {
  char pad0[8];
  Unk5f10c0Inner *inner;
};
struct Unk5f10c0View {
  char pad0[0xb20];
  Unk5f10c0Mid *mid;
};

struct Unk5f0f60Slot {
  char pad0[0x82];
  u16 f82;
  char pad84[0x24 - 4];
};
struct Unk5f0f60Inner {
  char pad0[0x82];
  Unk5f0f60Slot slots_[1];
};
struct Unk5f0f60Ptr {
  char pad0[2];
  u16 f2;
};
struct Unk5f0f60Cnt;
struct Unk5f0f60Node {
  NULISTLNK link; // 0x0
  Unk5f0f60Cnt *p8; // 0x8
  u8 pad_c[0x14 - 0xc];
  Unk5f0f60Ptr *p14; // 0x14
  u8 pad_18[0x26 - 0x18];
  u8 b26; // 0x26
  u8 pad_27[0x28 - 0x27];
};
struct Unk5f0f60Cnt {
  char pad0[0xfd];
  signed char b_fd;
};

extern f32 FRAMETIME;

struct Unk5f0720 {
  char pad0[0x30];
  nuvec_s pos;
  char pad1[0x80 - 0x3c];
  nuvec_s vel;
  char pad2[0xe8 - 0x8c];
  f32 f_e8;
  char pad3[0x140 - 0xec];
  u16 ang;
  char pad4[0x23d - 0x142];
  u8 flag;
};

// FUNCTION: LEGOBATMAN 0x005f0720
void FUN_005f0720(Unk5f0720 *o, f32 dt) {
  nuvec_s p;
  p.x = o->pos.x;
  p.y = o->pos.y;
  p.z = o->pos.z;
  nuvec_s v;
  nuvec_s n;
  u16 a;
  u16 b;
  if (o->flag) {
    n.x = -o->vel.x;
    n.y = -o->vel.y;
    n.z = -o->vel.z;
    a = NuAtan2D(n.x, n.z);
    NuVecRotateY(&v, &n, -(i32)a);
    b = (u16)(NuAtan2D(-v.y, v.z) + 0x4000);
  } else {
    a = NuAtan2D(o->vel.x, o->vel.z);
    NuVecRotateY(&v, &o->vel, -(i32)a);
    b = (u16)(NuAtan2D(-v.y, v.z) + 0x4000);
  }
  NuMtxSetRotationX((numtx_s *)o, b);
  NuMtxRotateY((numtx_s *)o, a);
  o->ang += (u16)(i32)(FRAMETIME * 131072.0);
  NuMtxPreRotateY((numtx_s *)o, o->ang);
  o->pos.x = o->vel.x * dt + p.x;
  o->pos.y = o->vel.y * dt + p.y;
  o->pos.z = o->vel.z * dt + p.z;
  o->vel.y += dt * o->f_e8;
}

// GLOBAL: LEGOBATMAN 0x00962154
f32 g_unk00962154 = 0.5f;
// GLOBAL: LEGOBATMAN 0x00962158
f32 g_unk00962158 = 2.8f;
// GLOBAL: LEGOBATMAN 0x0096215c
f32 g_unk0096215c = 720.0f;
// GLOBAL: LEGOBATMAN 0x00962160
u32 g_unk00962160 = 1;

struct Unk5f08a0Type {
  char pad0[0x30];
  u64 flags;
  char pad38[0xf6 - 0x38];
  u16 f6;
};
static __inline f32 PlayerItems_Fdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f)
    return 0.0f;
  return a / b;
}
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x005f08a0
void FUN_005f08a0(PART_s *o) {
  nuvec_s d;
  nuvec_s w;
  nuvec_s v;
  NuVecSub(&d, &o->src, &o->dst);
  f32 t = NuVecMag(&d) / g_unk00962158;
  if (o->scale_time > t) {
    if (o->type_244_ != 0) {
      if (o->kind == 3) {
        if (o->fd8 != 0) {
          u32 c = PlayerItems_CombineFlags((Unk5edb70A *)o->type_244_,
                                           (PIItemId *)o->f230_230_);
          if (Plug_Plug((Unk66ebf0 *)o->fd8, o->fd4, c) != 0) {
            FUN_005edec0((PIItemId *)o->f230_230_);
            PlayerItem_ReleaseBlowup(o->f230_230_, 0);
            o->flags148 &= ~1;
          }
        }
      } else {
        if ((o->type_244_->flags & 0x100) == 0) {
          if ((g_unk00962160 & (o->kind == 2)) == 0)
            goto done;
          if (o->fd8 == 0)
            goto done;
          GizmoBlowupBlowup((GIZMOBLOWUP_s *)o->fd8, 1, -1, 0, 0, 0);
        }
        o->flags148 &= ~1;
        if (g_unk00ac9ff4)
          g_unk00ac9ff4((PART_s *)o, 0);
      }
    }
  done:
    if ((o->type_244_->flags & 0x2020000) != 0)
      o->f1b4_1b4 = (void *)FUN_005f0720;
    else
      o->f1b4_1b4 = 0;
    return;
  }
  f32 k = 1.0f - o->scale_time / t;
  f32 u = g_unk00962154 * t;
  NuVecScale(&w, &d, o->scale_time * g_unk00962158 / (t * g_unk00962158));
  w.y = NuSinApprox((i32)(k * 32768.0)) * u + w.y;
  if ((o->type_244_->flags & 0x2020000) != 0) {
    u16 a = NuAtan2D(w.x, w.z);
    NuVecRotateY(&v, &w, -(i32)a);
    u16 b = (u16)(NuAtan2D(-v.y, v.z) + 0x4000);
    NuMtxSetRotationX((numtx_s *)o, b);
    NuMtxRotateY((numtx_s *)o, a);
    o->ang += (u16)(i32)(FRAMETIME * 131072.0);
    NuMtxPreRotateY((numtx_s *)o, o->ang);
  } else {
    NuMtxSetRotationX((numtx_s *)o, ((i32)(o->scale_time * g_unk0096215c) << 16) / 360);
  }
  o->pos.x = w.x + o->dst.x;
  o->pos.y = o->dst.y + w.y;
  o->pos.z = o->dst.z + w.z;
  o->v80.x = PlayerItems_Fdiv(o->pos.x - o->prev.x, FRAMETIME);
  o->v80.y = PlayerItems_Fdiv(o->pos.y - o->prev.y, FRAMETIME);
  o->v80.z = PlayerItems_Fdiv(o->pos.z - o->prev.z, FRAMETIME);
}
i32 GameAudio_GetPlrSfxBits(void *object_ptr);

struct CHARACTERDATA_s;
struct nuhspecial_s;
struct GAMECAMERA_s;
struct numtx_s;
// GLOBAL: LEGOBATMAN 0x00ac9ffc
void (*g_unk00ac9ffc)(char *, numtx_s *, char *, f32);
// GLOBAL: LEGOBATMAN 0x009631cc
i32 g_unk009631cc = -1;
// GLOBAL: LEGOBATMAN 0x00966734
extern f32 g_unk00966734[];
// GLOBAL: LEGOBATMAN 0x00a361b0
struct PART_s;
extern PART_s *Part;
void SetLevelLights(void *set, f32 scale);
f32 NuFmod(f32 a, f32 b);
i32 FUN_0073c990(f32 v);


// FUNCTION: LEGOBATMAN 0x005f0c80
i32 FUN_005f0c80(PART_s *p) {
  i32 r = PartDraw_Flickerer((PART_s *)p);
  if (r != 0) {
    if ((*(void (**)(i32, void *, void *, f32)) & g_unk00ac9ffc) != 0)
      (*(void (**)(i32, void *, void *, f32)) & g_unk00ac9ffc)(0, p, p->type_244,
                                                               p->f21c);
    if ((p->flags148 & 2) != 0 && (p->state21a & 4) != 0 && p->type_244 != 0 &&
        (p->type_244->flags & 0x800000000ULL) != 0) {
      p->flags148 &= ~0x200;
      if (p->f14c != 0) {
        u32 num = (u32)((u8 *)p - (u8 *)((u8 *)Part)) / 0x250;
        numtx_s mraw = p->transform;
        u32 idx = num & 3;
        numtx_s *m = (numtx_s *)&mraw;
        SetLevelLights(WORLD->rtl_set, g_unk00966734[idx]);
        if (NuSpecialDrawAt((nuhspecial_s *)&p->f150, m) != 0) {
          p->flags148 |= 0x600;
          if ((p->type_244->flags & 0x1000000000ULL) != 0 && g_unk009631cc != -1 &&
              *(char *)(WORLD->specials + 0xe +
                        g_unk009631cc * 0x10) != 0) {
            f32 sign = (num & 1) ? 1.0f : -1.0f;
            NuMtxSetRotationZ(
                m,
                (i32)((f32)(i32)((idx << 14) -
                                 (u16)(NuFmod(GameTimer.time_elapsed, 15.0f) /
                                       15.0 * 65536.0)) *
                      sign));
            NuMtxMulR(m, m, (numtx_s *)((u8 *)((GAMECAMERA_s *)GameCam) + 0xb8));
            NuMtxTranslate(m, &p->pos);
            NuSpecialDrawAt((nuhspecial_s *)(WORLD->specials +
                                             g_unk009631cc * 0x10),
                            m);
          }
        }
        SetLevelLights(WORLD->rtl_set, 1.0f);
      }
      r = 0;
    }
  }
  return r;
}

// FUNCTION: LEGOBATMAN 0x005f0ec0
static void Unk_005f0ec0(GameObject_s *obj, PLAYERITEMTYPE_s *type) {
  if (type == 0 || type->sfx == -1)
    GameAudio_PlaySfx(0x92, &obj->v80, GameAudio_GetPlrSfxBits(obj), 0);
  else
    GameAudio_PlaySfxById(type->sfx, &obj->v80, 0, 0);
  NewBuzzFrames(*obj->f_112c__, 1, 0);
}

// FUNCTION: LEGOBATMAN 0x005f0f20
static void Unk_005f0f20(GameObject_s *obj) {
  GameAudio_PlaySfx(0x91, &obj->v80, GameAudio_GetPlrSfxBits(obj), 0);
  NewBuzzFrames(*obj->f_112c__, 1, 0);
}

// Keeps Unk_005f0f20 alive and static until its caller is in this file.
void Unk_InlineUser_005f0f20(GameObject_s **objs) {
  Unk_005f0f20(objs[0]);
  Unk_005f0f20(objs[1]);
}

// FUNCTION: LEGOBATMAN 0x005f0f60
i32 FUN_005f0f60(u8 *obj, Unk5f0f60Node *item) {
  if (obj != 0 && item != 0) {
    for (i32 i = 0; i < item->p8->b_fd; i++) {
      NULISTHDR *list = &((GameObject_s *)obj)->list;
      Unk5f0f60Node *n;
      for (n = (Unk5f0f60Node *)NuListGetHead(list); n != 0;
           n = (Unk5f0f60Node *)NuListGetNext(list, &n->link)) {
        if (item != (Unk5f0f60Node *)n && (n->b26 == 0 || n->b26 == 1) &&
            n->p14 != 0 &&
            (n->p14->f2 & *(u16 *)((u8 *)item->p8 + i * 0x24 + 0x82)) != 0)
          break;
      }
      if (n == 0)
        return i;
    }
  }
  return -1;
}

struct Unk5f1000Type {
  char pad0[0x30];
  u64 flags;
};
struct Unk5f1000Node {
  NULISTLNK link;
  Unk5f1000Type *type; // 0x08
  char padc[0x26 - 0xc];
  u8 b26;
};
struct Unk5f1000Obj {
  char pad0[0xb18];
  NULISTHDR list; // 0xb18
  char padb20[0xb38 - 0xb20];
  u64 flags; // 0xb38
};

// FUNCTION: LEGOBATMAN 0x005f1000
NULISTLNK *FUN_005f1000(Unk5f1000Obj *obj, u64 required, u64 excluded,
                        i32 skip_held) {
  if (obj != 0 && (obj->flags & required) == required) {
    NULISTHDR *list = &obj->list;
    NULISTLNK *n = NuListGetHead(list);
    while (n != 0) {
      NULISTLNK *next = NuListGetNext(list, n);
      Unk5f1000Node *node = (Unk5f1000Node *)n;
      if (skip_held == 0 || (node->b26 != 0 && node->b26 != 1)) {
        u64 flags = node->type->flags;
        if ((flags & required) == required &&
            (excluded == 0 || (flags & excluded) != excluded)) {
          return n;
        }
      }
      n = next;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f10c0
i32 GetUnk5f10c0(Unk5f10c0View *p) {
  if (p != 0 && p->mid != 0 && p->mid->inner != 0)
    return p->mid->inner->f_fb;
  return -1;
}

struct Unk5f10f0Inner {
  char pad0[0x30];
  __int64 f30;
};
struct PlayerItemCountView {
  char pad0[8]; // 0x0
  union {
    int f8; // 0x8
    struct Unk5f1480Flags *p8; // 0x8
    Unk5f10f0Inner *inner; // 0x8
  };
  u8 pad_c[0x18 - 0xc];
  f32 f18; // 0x18
  u8 pad_1c[0x24 - 0x1c];
  u8 count; // 0x24
  u8 flags; // 0x25
  u8 pad_26[0x28 - 0x26];
};

// FUNCTION: LEGOBATMAN 0x005f10f0
__int64 GetUnk5f10f0(GameObject_s *p_) {
  GameObject_s *p = (GameObject_s *)p_;
  if (p != 0 && p->item_b20 != 0 && p->item_b20->inner != 0)
    return p->item_b20->inner->f30;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f1120
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object) {
  if (object != 0)
    return object->carried_item_flags;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00962144
i32 g_unk00962144 = 1;

// GLOBAL: LEGOBATMAN 0x009604d0
extern i32 LEGOCONTEXT_WEAPONIN;

// GLOBAL: LEGOBATMAN 0x009604d4
extern i32 LEGOCONTEXT_WEAPONOUT;

struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;
typedef void (*Pk635620Fn)(WORLDINFO_s *, Unk_WorldInfo5220Entry *, i32,
                           GameObject_s *, i32);
// GLOBAL: LEGOBATMAN 0x00aca430
extern i32 g_unk00aca430;
void PlaySfx(char *name, nuvec_s *pos);
struct GAMEPAD_s;

// GLOBAL: LEGOBATMAN 0x009652e4
extern GIZMOPICKUPSYS_s *GizmoPickupSys;


// Carried-item list nodes: the item's type at +8.

// FUNCTION: LEGOBATMAN 0x005f1140
i32 PlayerItems_DontPickUpItemType(GameObject_s *obj, PLAYERITEMTYPE_s *type) {
  if ((type->flags & 0x2000000000ull) != 0 && *((u8 *)obj + 0x24c) != 0xff)
    return 1;
  if ((type->flags & 0x81) != 0)
    return 0;
  if ((obj->carried_item_flags & type->flags) == type->flags) {
    NULISTHDR *list = &obj->list;
    for (PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list); node != 0;
         node = (PLAYERITEM_s *)NuListGetNext(list, &node->link)) {
      if (node->type == type)
        return 1;
    }
  }
  return 0;
}

struct Unk005f1f50Inner {
  char pad0[0x30];
  u64 flags;
};
struct Unk005f1f50Mid {
  char pad0[8];
  Unk005f1f50Inner *inner;
};
extern i32 g_unk00960584b;


// FUNCTION: LEGOBATMAN 0x005f11e0
void FUN_005f11e0(u8 *obj) {
  NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
  *(u64 *)(obj + 0xb40) = 0;
  for (u8 *node = (u8 *)NuListGetHead(list); node != 0;
       node = (u8 *)NuListGetNext(list, (NULISTLNK *)node)) {
    if (node[0x26] == 2) {
      *(u64 *)(obj + 0xb40) |= *(u64 *)(*(u8 **)(node + 8) + 0x30);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f1240
__int64 PlayerItems_GetField64(char *p) {
  if (p)
    return *(__int64 *)(p + 0xb40);
  return 0;
}

struct Unk5f1330Mid {
  int pad0[2];
  int f8;
};
struct Unk5f1330Obj {
  char pad0[0xb20];
  Unk5f1330Mid *mid;
};

// FUNCTION: LEGOBATMAN 0x005f1260
PLAYERITEM_s *FUN_005f1260(GameObject_s *obj, u64 mask) {
  NULISTHDR *list = &obj->list;
  for (PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list); node != 0;
       node = (PLAYERITEM_s *)NuListGetNext(list, &node->link)) {
    if (*((u8 *)node + 0x26) == 2 && (node->type->flags & mask) == mask)
      return node;
  }
  return 0;
}

struct Unk5f12c0Type {
  char pad0[0x30];
  u64 flags;
  char pad38[0xfc - 0x38];
  i8 fc;
};
struct Unk5f12c0Node {
  NULISTLNK link;
  Unk5f12c0Type *type;
};

// FUNCTION: LEGOBATMAN 0x005f12c0
i32 FUN_005f12c0(u8 *obj, i32 mask) {
  i32 best = 0;
  NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
  for (Unk5f12c0Node *node = (Unk5f12c0Node *)NuListGetHead(list); node != 0;
       node = (Unk5f12c0Node *)NuListGetNext(list, &node->link)) {
    Unk5f12c0Type *t = node->type;
    if ((t->flags & (i64)mask) == (i64)mask && t->fc > best)
      best = t->fc;
  }
  return best;
}

// FUNCTION: LEGOBATMAN 0x005f1330
Unk5f1330Mid *PlayerItems_CurrentItem(Unk5f1330Obj *p) {
  if (p) {
    Unk5f1330Mid *m = p->mid;
    if (m && m->f8 != 0)
      return m;
  }
  return 0;
}

struct Unk5f1350Data {
  char pad0[0xc8];
  i16 sc8;
};
struct Unk5f1350Item {
  char pad0[8];
  Unk5f1350Data *data;
};
struct Unk5f1350Obj {
  char pad0[0xb20];
  Unk5f1350Item *item;
};

// FUNCTION: LEGOBATMAN 0x005f1350
i16 FUN_005f1350(Unk5f1350Obj *obj) {
  if (obj != 0 && obj->item != 0 && obj->item->data != 0)
    return obj->item->data->sc8;
  return -1;
}

struct Unk5f1480Flags;
struct Unk5f1480Flags {
  char pad0[0x30];
  u64 f30;
};

struct Unk5f13d0Item {
  char pad0[0x30];
  u64 f30;
  char pad38[0xf6 - 0x38];
  u16 sf6;
};
struct Unk5f13d0Ext {
  u32 flags;
  u32 val;
};
struct Unk5f13d0Node {
  char pad0[8];
  Unk5f13d0Item *item;
  Unk5f13d0Ext ext;
};

// FUNCTION: LEGOBATMAN 0x005f1380
void FUN_005f1380(char *o) {
  if (o != 0) {
    memset(o, 0, 0x138);
    NULISTHDR *l = (NULISTHDR *)(o + 0xf0);
    char *n = o;
    for (int i = 6; i != 0; i--) {
      NuListAppend(l, (NULISTLNK *)n);
      n += 0x28;
    }
    *(u16 *)(o + 0x134) = 0xffff;
  }
}

// FUNCTION: LEGOBATMAN 0x005f13d0
void FUN_005f13d0(GameObject_s *o) {
  if (o != 0) {
    o->carried_item_flags = 0;
    o->s50 = 0;
    for (Unk5f13d0Node *n = (Unk5f13d0Node *)NuListGetHead(&o->list); n != 0;
         n = (Unk5f13d0Node *)NuListGetNext(&o->list, (NULISTLNK *)n)) {
      o->carried_item_flags |= n->item->f30;
      u32 v = 0;
      Unk5f13d0Ext *e = &n->ext;
      if (n->item != 0) {
        v = n->item->sf6;
      }
      if (e != 0 && (e->flags & 0x100000) != 0) {
        v |= e->val;
      }
      o->s50 |= (u16)v;
      if ((n->item->f30 & 2) != 0) {
        o->s52 |= (u16)v;
      }
    }
    FUN_005f11e0((u8 *)o);
  }
}

// FUNCTION: LEGOBATMAN 0x005f1480
i32 FUN_005f1480(GameObject_s *o_) {
  GameObject_s *o = (GameObject_s *)o_;
  if (o != 0 && o->item_b20 != 0 && o->item_b20->p8 != 0 &&
      (o->item_b20->p8->f30 & 1) != 0) {
    return o->item_b20->count > 0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f14c0
i32 FUN_005f14c0(nuvec_s *a, nuvec_s *b, nuvec_s *out) {
  if (a == NULL || b == NULL || out == NULL) {
    return 0;
  }
  nuvec_s d;
  f32 dist = NuVecXZDist(b, a, &d);
  if (dist > 0.01f) {
    d.y = b->y - a->y;
    out->x = d.x * 1.5 / dist;
    out->z = d.z * 1.5 / dist;
    f32 t = dist / 1.5;
    out->y = (d.y * 2.0 + 5.0 * t * t) / (t * 2.0);
    return 1;
  }
  return 0;
}

struct Dst005f1580 {
  char pad0[0x30];
  nuvec_s f30;
  char pad1[0x80 - 0x3c];
  nuvec_s f80;
  char pad2[0x10c - 0x8c];
  u32 f10c;
  char pad3[0x148 - 0x110];
  u32 f148;
  char pad4[0x238 - 0x14c];
  GameObject_s *f238;
  char pad5;
  u8 f23d;
  char pad6[0x248 - 0x23e];
  f32 f248;
};

// FUNCTION: LEGOBATMAN 0x005f1580
i32 FUN_005f1580(GameObject_s *src, Dst005f1580 *dst) {
  if (src == 0 || dst == 0) {
    return 0;
  }
  i32 idx = src->character_data->cfg->idxA;
  nuvec_s *p;
  if (idx != -1 && src->model->poi_14[idx] != 0) {
    p = (nuvec_s *)(src->fbc8 + idx * 0x40);
  } else {
    p = &src->v80;
  }
  dst->f23d = 0;
  if (FUN_005f14c0(&dst->f30, p, &dst->f80) == 0) {
    return 0;
  }
  dst->f148 &= ~2;
  dst->f248 = 0.5f;
  dst->f10c |= 0x400;
  dst->f238 = src;
  dst->f23d = 1;
  return 1;
}

struct V5f1620 {
  u8 pad_0[0x30 - 0x0];
  nuvec_s f30; // 0x30
  u8 pad_3c[0x5a - 0x3c];
  u16 f5a; // 0x5a
  u8 pad_5c[0x80 - 0x5c];
  nuvec_s f80; // 0x80
  u8 pad_8c[0xe0 - 0x8c];
  f32 fe0; // 0xe0
  u8 pad_e4[0x148 - 0xe4];
  u32 f148; // 0x148
  u8 pad_14c[0x17c - 0x14c];
  f32 f17c; // 0x17c
  u8 pad_180[0x188 - 0x180];
  f32 f188; // 0x188
  u8 pad_18c[0x1dc - 0x18c];
  f32 f1dc; // 0x1dc
  u8 pad_1e0[0x21a - 0x1e0];
  u8 f21a; // 0x21a
  u8 pad_21b[0x244 - 0x21b];
  u32 *f244; // 0x244
  u8 pad_248[0x24c - 0x248];
  u8 f24c; // 0x24c
  u8 pad_24d[0x250 - 0x24d];
};
extern PART_s *Part;
extern i32 MAXPARTS;

// FUNCTION: LEGOBATMAN 0x005f1620
V5f1620 *FUN_005f1620(V5f1620 *ref, f32 range, f32 extra, V5f1620 *only) {
  f32 t;
  f32 d;
  f32 best;
  V5f1620 *result = 0;
  nuvec_s vec;
  if (range > 0.0f)
    best = range * range;
  else
    best = 1e9f;
  V5f1620 *part = (V5f1620 *)((u8 *)Part);
  for (i32 i = 0; i < MAXPARTS; i++, part++) {
    if (only != 0) {
      part = only;
      i = MAXPARTS;
    }
    if ((part->f148 & 1) == 0)
      continue;
    if ((part->f21a & 4) == 0 || (part->f21a & 0x10) == 0)
      continue;
    u64 fl = *(u64 *)(part->f244 + 0x30 / 4);
    if ((fl & 0x2000000000ULL) != 0 && ref->f24c != 0xff)
      continue;
    if ((fl & 0x40000000ULL) != 0)
      continue;
    if ((ref->f188 - ref->f17c) * 1.5 + ref->f188 < part->f30.y)
      continue;
    if (ref->f17c > part->f30.y)
      continue;
    d = NuVecXZDistSqr(&ref->f80, &part->f30, &vec);
    if (!(d < best))
      continue;
    if (range > 0.0f) {
      t = range + (ref->f1dc + part->fe0);
      if (t * t <= d)
        continue;
      if (extra > 0.0f) {
        t = (ref->f1dc + part->fe0) + extra;
        if (t * t > d)
          continue;
      }
    }
    NuVecRotateY(&vec, &vec, -((V5f1620 *)ref)->f5a);
    if (vec.z >= 0.0f)
      continue;
    best = d;
    result = part;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x005f1810
u16 GetUnk5f1810(GameObject_s *p) {
  if (p != 0)
    return p->s50;
  return 0;
}

struct Unk5f1830View {
  u8 unk_00[0xb52];
  u16 field; // 0xb52
};

// FUNCTION: LEGOBATMAN 0x005f1830
u16 FUN_005f1830(Unk5f1830View *p) {
  if (p != 0)
    return p->field;
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00ac7390
extern i32 g_unk00ac7390;
// GLOBAL: LEGOBATMAN 0x00aca00c
i32 (*g_unk00aca00c)(void *, void *);
// GLOBAL: LEGOBATMAN 0x00aca010
i32 (*g_unk00aca010)(void *, void *);
// GLOBAL: LEGOBATMAN 0x009604c0
extern i32 g_unk009604c0;
// GLOBAL: LEGOBATMAN 0x009604c4
extern i32 g_unk009604c4;
// GLOBAL: LEGOBATMAN 0x00960524
extern i32 g_unk00960524;
// GLOBAL: LEGOBATMAN 0x00961104
extern i32 blowup_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x0094176c
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
i32 RotDiff(u16 current, u16 target);
extern "C" i32 TerrainPlatId(void);
extern nuvec_s v001;

struct Unk5f1850Best {
  u8 *found;
  u8 kind;
};
// FUNCTION: LEGOBATMAN 0x005f1850
i32 FUN_005f1850(u8 *obj, i32 mask) {
  nuvec_s delta;
  nuvec_s origin;
  nuvec_s dir;
  nuvec_s diff2;
  nuvec_s diff;
  nuvec_s target;
  u8 *giz;
  f32 best;
  i32 hasA = 0;
  i32 hasB = 0;
  f32 dist;
  i32 plat;
  i32 type;
  u8 *p;
  i32 i;
  NULISTHDR *list = &((GameObject_s *)obj)->list;
  Unk5f1850Best hit;
  memset(&hit, 0, sizeof(hit));
  NULISTLNK *n = NuListGetHead(list);
  if (n == 0)
    goto fail;
  for (; n != 0; n = NuListGetNext(list, n)) {
    u8 *it = *(u8 **)((u8 *)n + 8);
    if (*(u64 *)(it + 0x30) & (i64)mask) {
      if (*(u64 *)(it + 0x30) & 0x100)
        hasA = 1;
      else
        hasB = 1;
    }
  }
  if (hasA == 0 && hasB == 0)
    goto fail;
  NuVecRotateY(&dir, &v001, ((GameObject_s *)obj)->move_angle);
  best = 16.0f;
  u32 plug = ((GameObject_s *)obj)->s52;
  if ((u16)plug != 0) {
    p = (u8 *)Plug_FindNearest(
        (Unk66e8b0List *)*(void **)&WORLD->plug_sys,
        &((GameObject_s *)obj)->v80, &dist, 1, plug, 0);
    if (p != 0 && !(p[0x24] & 2) && dist < 16.0f && dist > 0.74f * 0.74f) {
      dist =
          NuVecDistSqr(&((GameObject_s *)p)->pos_10, &((GameObject_s *)obj)->v80, &diff);
      if (diff.x * dir.x + diff.z * dir.z > 0.0) {
        NuVecSub(&diff2, &((GameObject_s *)p)->pos_10, &((GameObject_s *)obj)->v80);
        if ((u16)abs(RotDiff(((GameObject_s *)obj)->move_angle,
                             NuAtan2D(diff2.x, diff2.z))) < 0x1555) {
          best = dist;
          hit.kind = 3;
          hit.found = p;
        }
      }
    }
  }
  p = (u8 *)Obj;
  if (g_unk00aca8f8 == 0 && (hasA != 0 || hasB != 0)) {
    for (i = 0; i < HIGHGAMEOBJECT; i++, p += 0x1648) {
      i32 c;
      if (p[0x1430] & 1)
        continue;
      if (!(((GameObject_s *)p)->flags1fc & 1) || !(((GameObject_s *)p)->flags1fc & 0x1000))
        continue;
      if (p[0x257] != 0)
        continue;
      c = (i8)p[0x9db];
      if (((CHARCONTEXTINFO_s *)CInfo)[c].flags & 0x8000)
        continue;
      if (p[0x254] == 0 || p == obj || c == g_unk009604c0 ||
          c == g_unk00960524 || c == g_unk009604c4)
        continue;
      if (((GameObject_s *)obj)->flags1f8 & 0x10004)
        continue;
      if (!((((GameObject_s *)p)->flags1f8 ^ ((GameObject_s *)obj)->flags1f8) & 0x10001) &&
          hasA == 0)
        continue;
      if (g_unk00aca00c != 0 && g_unk00aca00c(obj, p) != 0)
        continue;
      dist =
          NuVecDistSqr(&((GameObject_s *)p)->v80, &((GameObject_s *)obj)->v80, &diff);
      if (dist < best && dist > 0.74f * 0.74f &&
          diff.x * dir.x + diff.z * dir.z > 0.0) {
        NuVecSub(&diff2, &((GameObject_s *)p)->v80, &((GameObject_s *)obj)->v80);
        if ((u16)abs(RotDiff(((GameObject_s *)obj)->move_angle,
                             NuAtan2D(diff2.x, diff2.z))) < 0x1555) {
          best = dist;
          hit.kind = 1;
          hit.found = p;
        }
      }
    }
  }
  giz = *(u8 **)&WORLD->gizmoSys;
  giz = *(u8 **)giz + blowup_gizmotype_id * 0x14;
  if (giz != 0 && hasA == 0) {
    u8 **e = *(u8 ***)(giz + 0xc);
    for (i = 0; i < *(i32 *)(giz + 4); i++, e += 2) {
      p = *e;
      u32 fl = ((GameObject_s *)p)->v98.z_8;
      if ((fl & 1) || !(fl & 0x4000) || !(fl & 0x800000) || (fl & 0x20000000) ||
          !(fl & 0x8000))
        continue;
      if (g_unk00ac7390 == 0 && ((GameObject_s *)p)->kind_flags != 0)
        continue;
      if (g_unk00aca010 != 0 && g_unk00aca010(obj, p) != 0)
        continue;
      if ((p[0xa4] & 0x42) &&
          !(PlayerItems_GetAllCarriedItemFlags((GameObject_s *)obj) & 0x800000))
        continue;
      if (!(*(u32 *)(*(u8 **)&((GameObject_s *)p)->special + 0x7c) & 0x8080) || hasB == 0)
        continue;
      dist =
          NuVecDistSqr((nuvec_s *)&((GameObject_s *)p)->x58, &((GameObject_s *)obj)->v80, &diff);
      if (dist < best && dist > 0.74f * 0.74f &&
          diff.x * dir.x + diff.z * dir.z > 0.0) {
        NuVecSub(&diff2, (nuvec_s *)&((GameObject_s *)p)->x58, &((GameObject_s *)obj)->v80);
        if ((u16)abs(RotDiff(((GameObject_s *)obj)->move_angle,
                             NuAtan2D(diff2.x, diff2.z))) < 0x1555) {
          best = dist;
          hit.kind = 2;
          hit.found = p;
        }
      }
    }
  }
  type = -1;
  i32 direct = 0;
  if (hit.kind == 3) {
    target = ((GameObject_s *)hit.found)->pos_10;
    type = 3;
    plat = -1;
    if (hit.found[0x24] & 1)
      direct = 1;
  } else if (hit.kind == 1) {
    target.x = ((GameObject_s *)hit.found)->pos_80[0];
    target.y = (((GameObject_s *)hit.found)->upper_position.min[1] + ((GameObject_s *)hit.found)->pos_80[1]) * 0.5;
    target.z = ((GameObject_s *)hit.found)->pos_80[2];
    type = 1;
    plat = -1;
    if (((GameObject_s *)hit.found)->flags1414 & 0x2000000)
      direct = 1;
  } else if (hit.kind == 2) {
    target = *(nuvec_s *)&((GameObject_s *)hit.found)->x58;
    type = 2;
    plat = *(i16 *)&((GameObject_s *)hit.found)->base[142];
    if (hit.found[0x123] & 1)
      direct = 1;
  }
  if (type == -1)
    goto fail;
  if (!direct) {
    origin.x = ((GameObject_s *)obj)->pos_80[0];
    origin.y = (((GameObject_s *)obj)->upper_position.min[1] + ((GameObject_s *)obj)->pos_80[1]) * 0.5;
    origin.z = ((GameObject_s *)obj)->pos_80[2];
    NuVecSub(&delta, &target, &origin);
    if (NewRayCastScaleYMask(&origin, &delta, 0.0f, 1.0f, 0, 0x1f) != 0 &&
        (plat == -1 || TerrainPlatId() != plat))
      goto fail;
  }
  if (type != -1) {
    *(u8 **)&((GameObject_s *)obj)->aim_target_b24 = hit.found;
    obj[0xb28] = (u8)type;
    return 1;
  }
fail:
  *(u8 **)&((GameObject_s *)obj)->aim_target_b24 = 0;
  obj[0xb28] = 0;
  return 0;
}


// FUNCTION: LEGOBATMAN 0x005f1f20
static __declspec(noinline) i32 Unk5f1f20(GIZMOBLOWUP_s *p) {
  if (p != NULL && !(p->flags & 1) && (p->flags & 0x800000) &&
      (p->flags & 0x4000) && !(p->flags & 0x20000000)) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f1f50
void Unk005f1f50(GameObject_s *obj_) {
  GameObject_s *obj = (GameObject_s *)obj_;
  if (g_unk00960584b != -1 && obj->context_id == g_unk00960584b) {
    if (obj->mid != 0 && obj->mid->inner != 0 &&
        (obj->mid->inner->flags & 0x8000) != 0) {
      obj->mid = 0;
    }
    obj->context_id = -1;
  }
}

struct Unk005f1fa0Info {
  char pad0[0xde];
  u16 id;
};
struct Unk005f1fa0Ref {
  char pad0[8];
  Unk005f1fa0Info *info;
};

// FUNCTION: LEGOBATMAN 0x005f1fa0
i32 Unk005f1fa0(GameObject_s *obj) {
  if (obj->b9d9 == 1) {
    if (obj->h9d0 == obj->ref->info->id) {
      obj->move_angle =
          GamePad_InputAngle((GameObject_s *)obj, (GAMEPAD_s *)obj->f_112c);
    }
    return 1;
  }
  return 0;
}

struct LightList005f2830 {
  NuDynamicLight **lights;
  u8 pad4;
  u8 flag5;
  u8 flag6;
};

struct Unk005f2190Item {
  char pad0[4];
  f32 pos[3];
  f32 rot[3];
  Unk005f2190Item *info14;
};
struct Unk005f2190Item14 {
  i16 idx;
};
struct Unk005f2190Info {
  char pad0[0x10];
  f32 rot[3];
  u32 pad1c;
  u8 flags20;
};
struct Unk005f2190Cfg {
  char pad0[0x24];
  i8 *table;
};
void NuMtxSetRotateXYZVU0(numtx_s *m, struct NUANGVEC *angles);

#include "../nu2api/numath/nuvec.h"
#include "../batman/optionssave_s.h"
struct Unk5f1Tgt {
  char pad0[8];
  char *p8;
  char pad1[0x58 - 0xc];
  f32 x;
  f32 pad5c;
  f32 z;
};
extern "C" void NuVecRotateY2(nuvec_s *v, nuvec_s *v0, i32 a);
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x005f1ff0
i32 FUN_005f1ff0(char *o) {
  nuvec_s *vel = &((GameObject_s *)o)->p1440;
  ((GameObject_s *)o)->target_velocity_x = 0.0f;
  ((GameObject_s *)o)->target_velocity_z = 0.0f;
  if (((GameObject_s *)o)->b9d9 == 0) {
    Unk5f1Tgt *t = *(Unk5f1Tgt **)&((GameObject_s *)o)->det;
    if (t != NULL) {
      nuvec_s p;
      if (((GameObject_s *)o)->b9e1 != 0) {
        p.x = t->x;
        p.z = t->z;
      } else {
        nuvec_s d;
        d.x = ((GameObject_s *)o)->pos[0] - t->x;
        d.y = 0.0f;
        d.z = ((GameObject_s *)o)->position.min[2] - t->z;
        NuVecNorm(&d, &d);
        Unk5f1Tgt *t2 = *(Unk5f1Tgt **)&((GameObject_s *)o)->det;
        d.x = d.x * 0.245f;
        d.z = d.z * 0.245f;
        p.x = t2->x + d.x;
        p.z = t2->z + d.z;
      }
      vel->x = (p.x - ((GameObject_s *)o)->pos[0]) * 5.0;
      ((GameObject_s *)o)->target_velocity_z = (p.z - ((GameObject_s *)o)->position.min[2]) * 5.0;
    } else {
      nuvec_s v;
      if (AnimSpeedXZ((CHARACTERMODEL_s *)((GameObject_s *)o)->model_50,
                      ((GameObject_s *)o)->s9d0, &v.x, &v.z)) {
        NuVecRotateY((nuvec_s *)vel, (nuvec_s *)&v, ((GameObject_s *)o)->move_angle);
      }
    }
  } else if (((GameObject_s *)o)->b9d9 == 1) {
    Unk5f1Tgt *t = *(Unk5f1Tgt **)&((GameObject_s *)o)->det;
    if (((GameObject_s *)o)->h9d0 == *(u16 *)(t->p8 + 0xde)) {
      f32 s = AnimSpeedZ((CHARACTERMODEL_s *)((GameObject_s *)o)->model_50,
                         ((GameObject_s *)o)->s9d0);
      if (s <= 0.0f) {
        s = *(f32 *)(*(char **)(((GameObject_s *)o)->character_data_54_ + 0x24) + 0xac);
      }
      i32 ang = ((GameObject_s *)o)->move_angle;
      vel->x = NuSinApprox(ang) * s;
      ((GameObject_s *)o)->target_velocity_z = NuSinApprox(ang + 0x4000) * s;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f2190
static void FUN_005f2190(GameObject_s *self, PLAYERITEM_s *item,
                         numtx_s *out) {
  GameObject_s *const _t = self;
  if (_t != NULL && item != NULL && out != NULL) {
    i32 idx;
    if (item->info != NULL) {
      idx = *(i8 *)(*(char **)((char *)_t->cfg + 0x24) + *(i16 *)item->info +
                    0x1dc);
    } else {
      idx = *(i8 *)(*(char **)((char *)_t->cfg + 0x24) + 0x208);
    }
    if (idx != -1 && _t->slots_50[idx + 5] != 0) {
      *out = _t->mtx[idx];
      if (item->info->flags20 & 2) {
        numtx_s tmp;
        NuMtxSetRotateXYZVU0((numtx_s *)&tmp, (NUANGVEC *)item->info->rot);
        nuvec_s trans = *(nuvec_s *)&out->m_0[12];
        NuMtxMulR((numtx_s *)out, (numtx_s *)&tmp, (numtx_s *)out);
        *(nuvec_s *)&out->m_0[12] = trans;
      }
      if (item->info->flags20 & 1) {
        NuMtxTranslate((numtx_s *)out, (nuvec_s *)((char *)item->info + 4));
      }
    } else {
      *out = *(numtx_s *)&_t->base[56];
    }
  }
}

extern nuvec_s v001;
extern i32 MAXPARTS;

// FUNCTION: LEGOBATMAN 0x005f2270
static u8 *FUN_005f2270(u8 *obj, u8 *only) {
  nuvec_s diff;
  nuvec_s rot;
  NuVecRotateY(&rot, &v001, ((GameObject_s *)obj)->move_angle);
  u8 *p = (u8 *)Part;
  u8 *result = NULL;
  f32 best = 1e9f;
  for (i32 i = 0; i < MAXPARTS; i++, p += 0x250) {
    if (only != NULL) {
      p = only;
      i = MAXPARTS;
    }
    if ((((PART_s *)p)->flags148 & 1) && (((PART_s *)p)->flags148 & 2) &&
        (p[0x21a] & 4) && *(u8 **)&((PART_s *)p)->type_244 != NULL && (p[0x21a] & 0x10)) {
      u8 *type = *(u8 **)&((PART_s *)p)->type_244;
      if (!((*(u32 *)(*(u8 **)(*(u8 **)&((GameObject_s *)obj)->cfg + 0x24) + 0x148) & 0x200) &&
            !(((GameObject_s *)obj)->flags1418 & 0x400000) &&
            (((PLAYERITEMTYPE_s *)type)->flags & 0x200000)) &&
          PlayerItems_DontPickUpItemType((GameObject_s *)obj,
                                         (PLAYERITEMTYPE_s *)type) == 0) {
        f32 dist =
            NuVecDistSqr(&((PART_s *)p)->pos, &((GameObject_s *)obj)->v80, &diff);
        if (dist < best) {
          f32 r = ((GameObject_s *)obj)->radius + ((PART_s *)p)->radius + 0.25;
          if (r * r > dist && diff.x * rot.x + diff.z * rot.z > 0.0) {
            best = dist;
            result = p;
          }
        }
      }
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x005f23e0
i32 FUN_005f23e0(char *obj) {
  if (((GameObject_s *)obj)->b9d9 == 7) {
    ((GameObject_s *)obj)->target_velocity_x =
        (((GameObject_s *)obj)->rows[0].min[0] - ((GameObject_s *)obj)->pos[0]) * 5.0;
    ((GameObject_s *)obj)->target_velocity_z =
        (((GameObject_s *)obj)->rows[0].min[2] - ((GameObject_s *)obj)->position.min[2]) * 5.0;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f2420
i32 FUN_005f2420(char *obj) {
  u8 m = ((GameObject_s *)obj)->b9d9;
  if (m == 3) {
    FaceOpponent((GameObject_s *)obj, 0);
    return 1;
  }
  if (m == 2) {
    if (((GameObject_s *)obj)->f9bc_9bc != 0) {
      char *p = *(char **)&((GameObject_s *)obj)->blowup;
      if (p != 0) {
        p += 0x58;
      } else {
        p = *(char **)&((GameObject_s *)obj)->force_target;
        if (p != 0) {
          p += 0x80;
        } else {
          if (*(i32 *)&((GameObject_s *)obj)->p9b0 != 0)
            return 0;
          p = *(char **)&((GameObject_s *)obj)->targets.part;
          if (p == 0)
            return 0;
          p += 0x10;
        }
      }
      if (p != 0) {
        ((GameObject_s *)obj)->facing_angle =
            (i16)NuAtan2D(*(f32 *)p - ((GameObject_s *)obj)->pos[0],
                          *(f32 *)(p + 8) - ((GameObject_s *)obj)->position.min[2]);
        return 1;
      }
    }
  } else if (m == 1) {
    char *t = *(char **)&((GameObject_s *)obj)->det;
    if (t != 0 && (*(u8 *)(t + 0x148) & 1)) {
      ((GameObject_s *)obj)->facing_angle =
          (i16)NuAtan2D(*(f32 *)(t + 0x30) - ((GameObject_s *)obj)->pos[0],
                        *(f32 *)(t + 0x38) - ((GameObject_s *)obj)->position.min[2]);
      return 1;
    }
  } else if (m == 0) {
    char *t = *(char **)&((GameObject_s *)obj)->det;
    if (t != 0) {
      u32 f = *(u32 *)(t + 0xa0);
      if ((f & 0x800000) && (f & 0x4000) && !(f & 1)) {
        ((GameObject_s *)obj)->facing_angle =
            (i16)NuAtan2D(*(f32 *)(t + 0x58) - ((GameObject_s *)obj)->pos[0],
                          *(f32 *)(t + 0x60) - ((GameObject_s *)obj)->position.min[2]);
        return 1;
      }
    }
  } else if (m == 6) {
    char *t = *(char **)&((GameObject_s *)obj)->plug;
    if (t != 0) {
      ((GameObject_s *)obj)->facing_angle =
          (i16)NuAtan2D(*(f32 *)(t + 0x10) - ((GameObject_s *)obj)->pos[0],
                        *(f32 *)(t + 0x18) - ((GameObject_s *)obj)->position.min[2]);
    }
  }
  return 0;
}

struct Unk005f25e0Msg {
  char pad0[0xf4];
  u8 r, g, b, a; // 0xf4
};
struct OPTIONSSAVE_s;
// GLOBAL: LEGOBATMAN 0x00ab0578
extern OPTIONSSAVE_s *Game_OptionsSave;
// GLOBAL: LEGOBATMAN 0x00962178
i32 g_unk00962178 = 1;
extern char *g_unk00a957fc;
extern char *g_unk00a95800;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

// FUNCTION: LEGOBATMAN 0x005f25e0
void FUN_005f25e0(Unk005f25e0Msg *message, nuvec_s *position, f32 scale) {
  f32 size = ((OPTIONSSAVE_s *)Game_OptionsSave) != 0 &&
                     ((OPTIONSSAVE_s *)Game_OptionsSave)->flag != 0
                 ? 0.85f
                 : 1.0f;
  size *= 0.15f;
  if (g_unk00962178 != 0) {
    Text3DEx((char *)((const char *)g_unk00a95800), position->x,
             position->y + scale * 0.18f, position->z, scale, scale, scale, 0,
             message->r, message->g, message->b, message->a);
    Text3DEx((char *)((const char *)g_unk00a957fc), position->x,
             position->y - scale * 0.18f, position->z, scale, scale, scale, 0,
             message->r, message->g, message->b, message->a);
  }
  Text3DEx(">", position->x - size * scale, position->y, position->z, scale,
           scale, scale, 0, message->r, message->g, message->b, message->a);
  Text3DEx("<", position->x + size * scale, position->y, position->z, scale,
           scale, scale, 0, message->r, message->g, message->b, message->a);
}

// FUNCTION: LEGOBATMAN 0x005f27d0
char *FUN_005f27d0(variptr_u *buf, variptr_u *buf_end, i32 count) {
  if (buf == 0 || buf_end == 0 || count == 0)
    return 0;
  char *p = (char *)GameBufferAlloc(buf, buf_end, 8);
  if (p != 0) {
    void *a = GameBufferAlloc(buf, buf_end, count * 4);
    *(void **)p = a;
    if (a != 0) {
      p[4] = (char)count;
      return p;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005f2830
void LightList_DestroyAll(LightList005f2830 *list) {
  i32 i = 0;
  if (list != 0) {
    while (list->lights[i] != 0) {
      NuDynamicLight::destroy(list->lights[i]);
      list->lights[i] = 0;
      i++;
    }
    list->flag5 = 0;
    list->flag6 = 0;
  }
}

struct Unk00492cb0 {
  u32 f0;
  u8 f4;
  u8 f5;
  char pad6[0x30 - 6];
  f32 f30;
  f32 f34;
  char pad38[0x48 - 0x38];
  nuvec_s col;
  void SetPos(const f32 *v);
};

struct Unk5f2880Set {
  Unk00492cb0 **entries;
  i8 cap;
  i8 count;
  i8 cur;
};
#include "../nu2api/numath/numtx.h"
#include "../batman/gamecamera_s.h"
#include "../batman/leveldata_unk.h"
#include "gizmoblowuptype_s.h"
#include "../batman/addpart_s.h"

// FUNCTION: LEGOBATMAN 0x005f2880
void Unk_005f2880(Unk5f2880Set *set, f32 *pos, f32 r, u32 color) {
  nuvec_s c;
  f32 *pos_local = pos;
  nuvec_s lo;
  nuvec_s hi;
  numtx_s m;
  c.x = (f32)(color & 0xff) / 255.0;
  c.y = (f32)((color >> 8) & 0xff) / 255.0;
  c.z = (f32)((color >> 16) & 0xff) / 255.0;
  if (set != 0 && pos_local != 0 && set->cur != set->cap) {
    lo.x = pos_local[0] - r;
    lo.y = pos_local[1] - r;
    lo.z = pos_local[2] - r;
    hi.x = pos_local[0] + r;
    hi.y = pos_local[1] + r;
    hi.z = pos_local[2] + r;
    NuMtxSetTranslation((numtx_s *)&m, (nuvec_s *)pos_local);
    if (NuCameraClipTestExtents(&lo, &hi, 0, 0.0f, 0) != 0) {
      if (set->cur == set->count) {
        set->entries[set->cur] = (Unk00492cb0 *)NuDynamicLightAlloc();
        if (set->entries[set->cur] == 0)
          return;
        set->entries[set->cur]->f5 = 1;
        set->entries[set->cur]->f0 = 1;
        set->count++;
      }
      set->entries[set->cur]->f4 = 1;
      Unk00492cb0 *e = set->entries[set->cur];
      e->f30 = r * 0.5;
      e->f34 = r;
      set->entries[set->cur]->SetPos(pos_local);
      set->entries[set->cur]->col = c;
      set->cur++;
    }
  }
}

// A value that moves towards a random target. Made-up names.
struct FLICKER_s {
  f32 target;
  f32 current;
};
// GLOBAL: LEGOBATMAN 0x0096217c
FLICKER_s g_unk0096217c[4] = {
    {0.0f, 0.0f}, {0.25f, 0.25f}, {0.5f, 0.5f}, {0.75f, 0.75f}};
struct Unk_0095fd58_s;
f32 SeekLinearF(f32 current, f32 target, f32 step);

// FUNCTION: LEGOBATMAN 0x005f2a00
void FUN_005f2a00(f32 step) {
  for (i32 i = 0; i < 4; i++) {
    if (g_unk0096217c[i].target == g_unk0096217c[i].current) {
      g_unk0096217c[i].target =
          NuFloatRand((nurand_s *)((char *)&(*(Unk_0095fd58_s *)&g_unk0095fd58)));
    }
    g_unk0096217c[i].current =
        SeekLinearF(g_unk0096217c[i].current, g_unk0096217c[i].target, step);
  }
}

// FUNCTION: LEGOBATMAN 0x005f2a60
u32 FUN_005f2a60(int idx) {
  int i = idx % 4;
  i32 g = (i32)(g_unk0096217c[i].current * -140.0);
  i32 b = (i32)(g_unk0096217c[i].current * -15.0);
  i32 a = (i32)(g_unk0096217c[i].current * 70.0);
  i32 r = ((0x73 - g) << 8) & 0xff00;
  r |= (-16 - b) & 0xff;
  return ((a | -256) << 16) | r;
}

struct Unk5f2ad0Terr {
  char pad0[0x1bac];
  i32 f1bac;
};
struct Unk5f2ad0Ctl {
  char pad0[0x148];
  u32 f148;
};
struct Unk5f2ad0Mid {
  char pad0[0x24];
  Unk5f2ad0Ctl *f24;
};
struct Unk5f2ad0Obj {
  char pad0[0x30];
  nuvec_s f30;
  char pad3c[0xd4 - 0x3c];
  GameObject_s *fd4;
  char padd8[0xe4 - 0xd8];
  f32 fe4;
  char pade8[0x10c - 0xe8];
  u32 f10c;
  char pad110[0x148 - 0x110];
  u32 f148;
  char pad14c[0x1b4 - 0x14c];
  void *f1b4;
  char pad1b8[0x21a - 0x1b8];
  u8 f21a;
  char pad21b;
  f32 f21c;
  char pad220[0x230 - 0x220];
  u32 f230[2];
  GameObject_s *f238;
  char pad23c[0x244 - 0x23c];
  PLAYERITEMTYPE_s *type;
  f32 f248;
};

// GLOBAL: LEGOBATMAN 0x009f78f4
extern "C" Unk5f2ad0Terr *CurTerr;
struct Unk_004e29d0_Info;
struct Unk_004e29d0_Obj;
struct AiAlertObj;
// GLOBAL: LEGOBATMAN 0x00aca004
void (*g_unk00aca004)(Unk_004e29d0_Info *, Unk_004e29d0_Obj *, AiAlertObj *);
extern i32 g_unk00960550;
struct GIZMOBLOWUP_s;
struct PLAYERITEM_s;
struct PLAYERITEMTYPE_s;
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                  GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                  i32 def, f32 f);
// GLOBAL: LEGOBATMAN 0x00aca000
void (*g_unk00aca000)(i32, i32, void *, void *, f32, i32, i32);

// FUNCTION: LEGOBATMAN 0x005f2ad0
void FUN_005f2ad0(Unk5f2ad0Obj *p) {
  PLAYERITEMTYPE_s *type = p->type;
  if (type == 0)
    return;
  if (p->f30.y < (f32)CurTerr->f1bac - 5.0) {
  clear:
    p->f148 &= ~1;
    PlayerItem_ReleaseBlowup(p->f230, 1);
    return;
  }
  if ((p->f10c & 0x400) != 0 && p->f1b4 != (void *)FUN_005f08a0) {
    f32 t = p->f248 - FRAMETIME;
    p->f248 = t;
    if (t < 0.0f) {
      p->f248 = 0.0f;
      p->f10c &= ~0x400;
    }
  }
  if (p->f21c > 0.0f) {
    f32 t = p->f21c - FRAMETIME;
    p->f21c = t;
    if (t <= 0.0f) {
      p->f21c = 0.0f;
      if ((type->flags & 0x1000) != 0) {
        if ((*(void (**)(PLAYERITEMTYPE_s *, Unk5f2ad0Obj *, i32)) &
             g_unk00aca004) != 0)
          (*(void (**)(PLAYERITEMTYPE_s *, Unk5f2ad0Obj *, i32)) &
           g_unk00aca004)(type, p, 0);
        goto clear;
      }
    }
  }
  GameObject_s *pl = p->fd4;
  if (pl != 0 && (p->f21a & 0x80) != 0 && type->index < 0x40) {
    u64 bit = 1ULL << type->index;
    pl->ub48 |= bit;
  }
  if (g_unk00aca000 != 0)
    g_unk00aca000(0, 0, p, type, p->f21c, (i32)p, (i32)p % 5);
  if ((p->f148 & 2) == 0 && (p->f21a & 0x10) != 0) {
    GameObject_s *o = p->f238;
    if (o != 0 && (o->flags1fc & 1) != 0 && (o->flags1fc & 0x1000) != 0 &&
        o->dead == 0 &&
        (g_unk00960550 == -1 || *((char *)o + 0x9db) != g_unk00960550 ||
         (*((u8 *)o + 0x9d9) != 1 && *((u8 *)o + 0x9d9) != 0)) &&
        ((o->f54_54___->f24->f148 & 0x200) == 0 ||
         (o->flags1418 & 0x400000) != 0 ||
         (type->flags & 0x200000) == 0)) {
      nuvec_s d;
      f32 dist = NuVecXZDistSqr(&p->f30, &o->v80, &d);
      f32 r = o->radius + p->fe4;
      if (dist < r * r) {
        char *id = FUN_005edc20((WORLDINFO_s *)WORLD, p->f230);
        if (PlayerItems_AddItem((GameObject_s *)o, (PLAYERITEMTYPE_s *)type,
                                (GIZMOBLOWUP_s *)id, 1, 1, 0, p->f21c) != 0)
          p->f148 &= ~1;
      }
    }
  }
}

struct Unk5f3720Anim {
  i16 id;
};
struct Unk5f3720Sub24 {
  char pad0[0x1dc];
  i8 f1dc[0x2c];
  i8 f208;
};
struct Unk5f3720Sub54 {
  char pad0[0x24];
  Unk5f3720Sub24 *f24;
};
struct Unk5f3720Sub50 {
  char pad0[0x14];
  i32 f14[1];
};
struct Unk5f3720Type {
  u32 pad0[0x30 / 4];
  u64 flags;
};
struct Unk5f3720Mtx {
  nuvec_s r0;
  f32 w0;
  nuvec_s r1;
  f32 w1;
  nuvec_s r2;
  f32 w2;
  nuvec_s t;
  f32 w3;
};
// GLOBAL: LEGOBATMAN 0x009623b4
u32 g_unk009623b4 = 32;
struct Unk5f3520Res;
Unk5f3520Res *FUN_005f2d70(i32 a, void *b, nuvec_s *c, void *d, void *e, i32 f,
                           i32 g, void *h, f32 i);

// GLOBAL: LEGOBATMAN 0x00ac9ff8
void *g_unk00ac9ff8;
// GLOBAL: LEGOBATMAN 0x00963234
i32 g_unk00963234 = -1;
void FUN_005f0650(Unk5f0650Obj *);
void FUN_005f06c0(Unk5f06c0Obj *);
struct Unk5f2d70Tgt {
  char *p;
  u8 kind;
};
struct Unk5f2d70Type {
  char pad0[0x30];
  u64 flags;
  char pad38[0xc8 - 0x38];
  i16 partId;
  char padca[0x100 - 0xca];
  char special[4];
};
struct Unk_0095e070_s;

// FUNCTION: LEGOBATMAN 0x005f2d70
Unk5f3520Res *FUN_005f2d70(i32 a, void *b, nuvec_s *c, void *d, void *e, i32 f,
                           i32 g, void *h, f32 i) {
  Unk_0095e070_s p = (*(Unk_0095e070_s *)&(*(Unk_0095e070_s *)&g_unk0095e070));
  Unk5f2d70Type *type = (Unk5f2d70Type *)d;
  Unk5f2d70Tgt *tgt = (Unk5f2d70Tgt *)g;
  PART_s *part = 0;
  nuvec_s center;
  char *giz;
  if (b != 0 && c != 0) {
    giz = FUN_005edc20((WORLDINFO_s *)WORLD, (u32 *)e);
    p.matrix_0 = b;
    p.velocity_8 = c;
    NuSpecialGetRadius((nuhspecial_s *)type->special, &center, &p.f14);
    p.f18 = p.f14;
    p.f14 = p.f14 * 0.75;
    p.special_24 = type->special;
    p.gravity = (-5.0f);
    p.flags = 0x8000290;
    p.owner = (void *)a;
    p.part_id = type->partId;
    if (f & 2) {
      p.flags |= 2;
      if (type->flags & 0x400000) {
        p.flags |= 0x101;
      } else if (p.part_id == g_unk00963234) {
        p.flags |= 1;
      }
    }
    if (type->flags & 0x2020000) {
      p.flags = (p.flags & ~0x80) | 0x100;
      if (type->flags & 0x20000) {
        p.f18 = p.f18 * 0.75;
        p.f14 = p.f14 * 0.75;
      }
    }
    p.collision_fn = g_unk00ac9ff8;
    p.time_step = FRAMETIME;
    p.fn48 = (void *)FUN_005f2ad0;
    p.stop_fn = (void *)FUN_005f0650;
    p.draw_fn = (void *)FUN_005f0c80;
    p.kill_fn = (void *)g_unk00ac9ff4;
    part = (PART_s *)AddPart((AddPartParams *)&p);
    if (part != 0) {
      part->kind = 0;
      if (tgt != 0 && tgt->p != 0) {
        part->f1b4_1b4 = (void *)FUN_005f08a0;
        if (tgt->kind == 1) {
          part->src = *(nuvec_s *)(tgt->p + 0x80);
          part->fd8_d8 = tgt->p;
        } else if (tgt->kind == 2) {
          part->flags10c |= 0x400;
          part->f248 = 0.0f;
          part->src = *(nuvec_s *)(tgt->p + 0x58);
          part->fd8_d8 = tgt->p;
        } else if (tgt->kind == 3) {
          part->src = *(nuvec_s *)(tgt->p + 0x10);
          part->fd8_d8 = tgt->p;
          part->f248 = 0.0f;
          part->flags10c |= 0x400;
        }
        part->kind = tgt->kind;
      } else if (type->flags & 0x2020000) {
        part->f1b4_1b4 = (void *)FUN_005f0720;
      }
      part->reflection_height = 2000000.0f;
      part->f1bc = (void *)FUN_005f06c0;
      part->f228 = ObjHitObj_Flags((GameObject_s *)a);
      if (type->flags & 0x1000000)
        part->f228 |= 0x10000;
      part->flags148 &= ~0x20000;
      FUN_005edb90((Unk5edb90Id *)part->f230_230_, (WORLDINFO_s *)WORLD, giz);
      part->state21a |= 4;
      part->f21c = i;
      part->type_244__ = type;
      part->f238 = (i32)h;
      part->flags148 &= ~0x18000;
      if (f & 2) {
        part->state21a |= 8;
        part->f228 |= 0x20000;
      }
      if (f & 1)
        part->state21a |= 0x10;
      if (giz != 0) {
        GizmoBlowupBlowup((GIZMOBLOWUP_s *)giz, 0, 7, -1, 0, 1);
        ((GIZMOBLOWUP_s *)giz)->flags |= 0x20000000;
        ((GIZMOBLOWUP_s *)giz)->b122 |= 1;
      }
      if ((type->flags & 0x80) && i > 0.0f) {
        u32 idx = FUN_005f2a60(
            ((i32)(giz - ((WORLDINFO_s *)WORLD)->ents_5230) / 0x12c) % 4);
        Unk_005f2880(*(Unk5f2880Set **)&WORLD->f53a0, &part->pos.x,
                     1.0f, idx);
      }
    }
  }
  return (Unk5f3520Res *)part;
}

// FUNCTION: LEGOBATMAN 0x005f3160
void FUN_005f3160(GameObject_s *obj, PLAYERITEM_s *item) {
  GameObject_s *o = (GameObject_s *)obj;
  PLAYERITEM_s *it = (PLAYERITEM_s *)item;
  i32 hit = 0;
  void *h = 0;
  Unk5f3720Mtx m;
  nuvec_s u;
  f32 *f = &it->f20;
  if (obj == 0 || item == 0)
    return;
  i32 idx = o->f54_54__->f24->f208;
  nuvec_s v;
  nuvec_s dir;
  if (idx != -1 && o->f50_50_->f14[idx] != 0) {
    *(numtx_s *)&m = o->mtx[idx];
    NuVecNorm((nuvec_s *)&m.r0, (nuvec_s *)&m.r0);
    NuVecNorm((nuvec_s *)&m.r1, (nuvec_s *)&m.r1);
    NuVecNorm((nuvec_s *)&m.r2, (nuvec_s *)&m.r2);
    v.x = o->v80.x;
    v.y = (o->collision_max.y - o->collision_min.y) * 0.75 + o->collision_min.y;
    v.z = o->v80.z;
    NuVecSub(&dir, &m.t, &v);
    if (NewRayCastScaleYMask(&v, &dir, 0.0f, 1.0f, 0, g_unk009623b4 | 0x1f) !=
        0)
      hit = 1;
  } else {
    NuMtxSetTranslation((numtx_s *)&m, &o->v80);
  }
  i32 ang = o->move_angle;
  u.x = NuSinApprox(ang) * 2.0 + o->velocity.x;
  u.z = NuSinApprox(ang + 0x4000) * 2.0 + o->velocity.z;
  u.y = 2.0f;
  if (hit != 0) {
    i32 a = NuAtan2D(o->v80.x - m.t.x, o->v80.z - m.t.z);
    u.x = NuSinApprox(a) * 2.0;
    u.z = NuSinApprox(a + 0x4000) * 2.0;
    m.t.x = o->v80.x;
    m.t.z = o->v80.z;
  }
  {
    struct {
      void *p;
      u8 kind;
      u8 p1, p2, p3;
    } s;
    memset(&s, 0, sizeof s);
    if (*(void **)&o->blowup != 0) {
      s.kind = 2;
      s.p = *(void **)&o->blowup;
    } else if (o->p9a8 != 0) {
      void *p = o->p9a8;
      s.p = p;
      s.kind = 1;
      if (*((u8 *)o + 0xb56) != 0 || (it->type_8_->flags & 0x200000000ull) != 0)
        h = p;
    } else if (o->targets.part != 0) {
      s.kind = 3;
      s.p = o->targets.part;
    }
    Unk5f3520Res *r =
        FUN_005f2d70((i32)obj, &m, &u, it->type_8_, &it->id_c, 2, (i32)&s, h, *f);
    if (r != 0) {
      if (it->flags25 & 1)
        *((u8 *)r + 0x21a) |= 0x80;
      if ((it->type_8_->flags & 0x4000000) != 0 || h != 0)
        *((u8 *)r + 0x21a) |= 0x10;
    }
    GameAudio_PlaySfx(0x91, &o->v80, GameAudio_GetPlrSfxBits(obj), 0);
    NewBuzzFrames(*o->f_112c__, 1, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x005f3420
void FUN_005f3420(u8 *obj, u8 *p, u8 v) {
  if (obj != 0 && p != 0) {
    p[0x26] = v;
    FUN_005f11e0(obj);
  }
}

void PlayerItems_RemoveItem(GameObject_s *obj, PLAYERITEM_s *item, i32 drop);

struct Unk5f3520Res {
  char pad0[0x10c];
  u32 f10c;
  char pad110[0x23d - 0x110];
  u8 f23d;
  char pad23e[0x248 - 0x23e];
  f32 f248;
};

struct Unk5f3520Inner {
  char pad0[0x106];
  u8 f106;
};

struct Unk5f3520Target {
  char pad0[0x30];
  nuvec_s f30;
  char pad3c[0xb0 - 0x3c];
  Unk5f3520Inner *fb0;
};




// FUNCTION: LEGOBATMAN 0x005f3520
Unk5f3520Res *FUN_005f3520(GameObject_s *src, Unk5f3520Target *dst) {
  Unk5edb90Id id;
  nuvec_s vec;
  PLAYERITEMTYPE_s *type;
  if (src && dst && dst->fb0 && dst->fb0->f106 != 0xff) {
    type = (PLAYERITEMTYPE_s *)PlayerItemType_FindFromIx((i8)dst->fb0->f106);
    if (type && FUN_005edb90(&id, (WORLDINFO_s *)WORLD, (char *)dst)) {
      i32 ix = src->character_data->f24_24->f208;
      nuvec_s *from;
      if (ix != -1 && src->f50_50->f14[ix] != 0)
        from = (nuvec_s *)((char *)src + ix * 64 + 0xbc8);
      else
        from = &src->v80;
      if (FUN_005f14c0(&dst->f30, from, &vec)) {
        Unk5f3520Res *r =
            FUN_005f2d70(0, dst, &vec, type, &id, 1, 0, src, type->f40);
        if (r) {
          Unk_005f0ec0((GameObject_s *)src, (PLAYERITEMTYPE_s *)type);
          r->f248 = 0.5f;
          r->f10c |= 0x400;
          r->f23d = 1;
        }
        return r;
      }
    }
  }
  return 0;
}

struct Unk5f3630Entry {
  char pad0[4];
  u8 f4;
};
struct Unk5f3630Set {
  Unk5f3630Entry **entries;
  i8 pad4;
  i8 count;
  u8 f6;
};

// FUNCTION: LEGOBATMAN 0x005f3630
void Unk_005f3630(Unk5f3630Set *set) {
  FUN_005f2a00(FRAMETIME);
  if (set != 0) {
    i32 i = 0;
    if (set->count > 0) {
      do {
        set->entries[i]->f4 = 0;
        i++;
      } while (i < set->count);
    }
    set->f6 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005f3670
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop,
                             unsigned __int64 mask) {
  PLAYERITEM_s *node;
  PLAYERITEM_s *next;
  for (node = (PLAYERITEM_s *)NuListGetHead(&obj->list);
       node != 0; node = next) {
    next = (PLAYERITEM_s *)NuListGetNext(&obj->list,
                                         &node->link);
    u8 f = *((u8 *)node + 0x25) & 1;
    if ((f && a) || (!(*((u8 *)node + 0x25) & 1) && b)) {
      if (mask == 0 || (node->type->flags & mask) != 0)
        PlayerItems_RemoveItem(obj, node, drop);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f3700
void FUN_005f3700(GameObject_s *obj, i32 drop) {
  if (obj != 0)
    PlayerItems_RemoveItem(obj, obj->pb20, drop);
}

struct nuvec_s;
int PlayerItems_DropItem(GameObject_s *, PLAYERITEM_s *, int, nuvec_s *);

static f32 NuSinApprox(i32 angle);
f32 g_unk0096216c = 1.5f;

// FUNCTION: LEGOBATMAN 0x005f3720
int PlayerItems_DropItem(GameObject_s *obj, PLAYERITEM_s *item, int drop,
                         nuvec_s *vec) {
  i32 hit = 0;
  GameObject_s *o = (GameObject_s *)obj;
  PLAYERITEM_s *it = (PLAYERITEM_s *)item;
  if (obj == 0 || item == 0)
    return 0;
  f32 f = it->f20;
  Unk5f3720Id id = it->id_c;
  Unk5f3720Type *type = it->type_8_;
  i32 idx;
  if (it->anim != 0)
    idx = o->f54_54__->f24->f1dc[it->anim->id];
  else
    idx = o->f54_54__->f24->f208;
  PlayerItems_RemoveItem(obj, item, 0);
  Unk5f3720Mtx m;
  nuvec_s v;
  nuvec_s dir;
  nuvec_s u;
  if (idx != -1 && o->f50_50_->f14[idx] != 0) {
    *(numtx_s *)&m = o->mtx[idx];
    NuVecNorm((nuvec_s *)&m.r0, (nuvec_s *)&m.r0);
    NuVecNorm((nuvec_s *)&m.r1, (nuvec_s *)&m.r1);
    NuVecNorm((nuvec_s *)&m.r2, (nuvec_s *)&m.r2);
    v.x = o->v80.x;
    v.y = (o->collision_max.y - o->collision_min.y) * 0.75 + o->collision_min.y;
    v.z = o->v80.z;
    NuVecSub(&dir, &m.t, &v);
    if (NewRayCastScaleYMask(&v, &dir, 0.0f, 1.0f, 0, g_unk009623b4 | 0x1f) !=
        0)
      hit = 1;
  } else {
    NuMtxSetTranslation((numtx_s *)&m, &o->v80);
  }
  if (vec != 0) {
    u = *vec;
  } else {
    i32 ang = o->move_angle;
    u.x = NuSinApprox(ang) * 0.5 + o->velocity.x;
    u.z = NuSinApprox(ang + 0x4000) * 0.5 + o->velocity.z;
    u.y = 0.5f;
  }
  if (hit != 0) {
    i32 a = NuAtan2D(o->v80.x - m.t.x, o->v80.z - m.t.z);
    u.x = NuSinApprox(a) * 0.5;
    u.z = NuSinApprox(a + 0x4000) * 0.5;
    m.t.x = o->v80.x;
    m.t.z = o->v80.z;
  }
  i32 mode = 0;
  if ((type->flags & 0x8000) != 0)
    mode = 2;
  else if (drop != 0)
    mode = 1;
  return (i32)FUN_005f2d70(0, &m, &u, type, &id, mode, 0, 0, f);
}

// FUNCTION: LEGOBATMAN 0x005f39c0
void PlayerItems_DropItems(GameObject_s *obj, unsigned __int64 need,
                           unsigned __int64 exclude, i32 all, i32 drop) {
  if (obj != 0 && need != 0) {
    NULISTHDR *list = &obj->list;
    PLAYERITEM_s *node;
    PLAYERITEM_s *next;
    for (node = (PLAYERITEM_s *)NuListGetHead(list); node != 0; node = next) {
      next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
      if (all != 0 || (*((u8 *)node + 0x25) & 1) == 0) {
        unsigned __int64 f = node->type->flags;
        if ((f & need) != 0 && (f & exclude) == 0) {
          if (*((u8 *)obj + 0x24c) == 0xff && (f & 1) != 0) {
            nuvec_s v;
            u16 ang = qrand();
            v.x = NuSinApprox(ang) * g_unk0096216c + obj->vel[0];
            v.z = NuSinApprox(ang + 0x4000) * g_unk0096216c +
                  obj->vel[2];
            v.y = g_unk0096216c;
            PlayerItems_DropItem(obj, node, drop, &v);
          } else {
            PlayerItems_DropItem(obj, node, drop, 0);
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f3ae0
int PlayerItems_DropCurrentItem(GameObject_s *obj, int a, nuvec_s *v) {
  if (obj != 0)
    return PlayerItems_DropItem(obj, obj->pb20, a,
                                v);
  return 0;
}

extern i32 g_unk00960550;

// FUNCTION: LEGOBATMAN 0x005f3b10
static i32 FUN_005f3b10(u8 *obj, u8 *item, i32 a) {
  if (g_playeritem_962148 > 0.0f &&
      ((((PLAYERITEM_s *)item)->type->flags) & 1) != 0 &&
      (item[0x25] & 1) == 0 && item[0x24] == 0) {
    if (PlayerItems_DropItem((GameObject_s *)obj, (PLAYERITEM_s *)item, 0, 0) !=
        0) {
      return 1;
    }
  }
  if ((*(u8 **)&((PLAYERITEM_s *)item)->type)[0xfd] != 0) {
    i32 idx = FUN_005f0f60(obj, (Unk5f0f60Node *)item);
    if (idx == -1) {
      if (a != 0) {
        if ((item[0x25] & 1) == 0) {
          if (PlayerItems_DropItem((GameObject_s *)obj, (PLAYERITEM_s *)item, 1,
                                   0) == 0) {
            return 0;
          }
        } else {
          return 0;
        }
      }
    } else {
      u8 *slot;
      if (obj != 0) {
        item[0x26] = 0;
        FUN_005f11e0(obj);
      }
      slot = *(u8 **)&((PLAYERITEM_s *)item)->type + idx * 0x24 + 0x80;
      *(u8 **)&((PLAYERITEM_s *)item)->anim = slot;
      ((PLAYERITEM_s *)item)->f1c = *(f32 *)(slot + 0x1c);
    }
  } else {
    if (obj != 0) {
      item[0x26] = 0;
      FUN_005f11e0(obj);
    }
    *(u8 **)&((PLAYERITEM_s *)item)->anim = 0;
  }
  if (*(u8 **)&((GameObject_s *)obj)->item_b20 == item) {
    *(u8 **)&((GameObject_s *)obj)->item_b20 = 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005f3bf0
void FUN_005f3bf0(u8 *obj) {
  u8 *item;
  if (((GameObject_s *)obj)->b9db != g_unk00960550) {
    return;
  }
  u8 t = obj[0x9d9];
  if (t == 4) {
    item = *(u8 **)&((GameObject_s *)obj)->det;
    if (item != NULL && (item[0x27] & 1)) {
      if (FUN_005f3b10(obj, item, *(char *)&((GameObject_s *)obj)->b9e1) == 0) {
        FUN_005f3420(obj, *(u8 **)&((GameObject_s *)obj)->det, 2);
      }
      *(u8 **)&((GameObject_s *)obj)->det = NULL;
    }
    ((GameObject_s *)obj)->b9db = -1;
    ResetAnimPacket(&((GameObject_s *)obj)->anim_packet, -1);
  } else if (t == 5) {
    if (*(u8 **)&((GameObject_s *)obj)->det != NULL) {
      (*(u8 **)&((GameObject_s *)obj)->det)[0x26] = 2;
      FUN_005f11e0(obj);
      ((GameObject_s *)obj)->b9db = -1;
      ResetAnimPacket(&((GameObject_s *)obj)->anim_packet, -1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f44e0
void PlayerItems_Consume(GameObject_s *obj, u8 amount) {
  if (obj == NULL) {
    return;
  }
  if (obj->item_b20 == NULL || obj->item_b20->f8 == 0 || (obj->item_b20->flags & 1) ||
      obj->item_b20->count == 0) {
    return;
  }
  obj->item_b20->count -= amount;
  if (obj->item_b20->count <= 0) {
    if (g_playeritem_962148 > 0.0f) {
      obj->item_b20->f18 = g_playeritem_962148;
    } else {
      PlayerItems_DropCurrentItem((GameObject_s *)obj, 0, NULL);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00961aa4
i16 g_unk00961aa4 = -1;
// GLOBAL: LEGOBATMAN 0x00961aa8
i16 g_unk00961aa8 = -1;

// FUNCTION: LEGOBATMAN 0x005f3ca0
static int Unk_005f3ca0(GameObject_s *obj, PLAYERITEM_s *item, int a, int b) {
  u8 *o = (u8 *)obj;
  u8 *it = (u8 *)item;
  if (o != 0 && it != 0) {
    if (g_playeritem_962148 > 0.0f &&
        ((((PLAYERITEM_s *)it)->type->flags) & 1) != 0 && (it[0x25] & 1) == 0 &&
        it[0x24] == 0 && PlayerItems_DropItem(obj, item, 0, 0) != 0)
      return 1;
    if ((((PLAYERITEM_s *)it)->type->flags & 0x4000) != 0) {
      if (b != 0 && (it[0x25] & 1) == 0 &&
          PlayerItems_DropItem(obj, item, 1, 0) != 0)
        return 1;
      return 0;
    }
    if (a != 0)
      FUN_005f3bf0(o);
    if (it[0x26] != 0 && it[0x26] != 1) {
      if (a != 0) {
        FUN_005f3420(o, it, 1);
        o[0x9db] = (*(u8 *)&g_unk00960550);
        o[0x9d9] = 4;
        o[0x9e1] = (u8)b;
        u16 anim = ((PLAYERITEM_s *)it)->type->fd0;
        if (anim != 0xffff)
          ((GameObject_s *)o)->h9d0 = anim;
        else
          ((GameObject_s *)o)->s9d0 = g_unk00961aa4;
        f32 d = AnimDuration(((GameObject_s *)o)->type15b0, ((GameObject_s *)o)->s9d0, 0.0f,
                             0.0f, 1);
        ((GameObject_s *)o)->f98c = d;
        if (d <= 0.0f)
          ((GameObject_s *)o)->f98c = 0.5f;
        *(u8 **)&((GameObject_s *)o)->det = it;
        i16 sfx = ((PLAYERITEM_s *)it)->type->f_f0;
        if (sfx != -1)
          GameAudio_PlaySfxById(sfx, &((GameObject_s *)o)->v80, 0, 0);
      } else {
        i16 sfx = ((PLAYERITEM_s *)it)->type->f_f0;
        if (sfx != -1)
          GameAudio_PlaySfxById(sfx, &((GameObject_s *)o)->v80, 0, 0);
        return FUN_005f3b10(o, it, b);
      }
    }
  }
  return 1;
}


// FUNCTION: LEGOBATMAN 0x005f3e70
int PlayerItems_CanAddItem_005f3e70(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                    PLAYERITEM_s *skip) {
  if (obj == 0 || type == 0) {
    return 0;
  }
  int result = 1;
  NULISTHDR *list = &obj->list;
  PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list);
  PLAYERITEM_s *next;
  for (; node != 0; node = next) {
    next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
    if (skip != node) {
      u8 k = *((u8 *)node + 0x26);
      if (k == 2 || k == 3) {
        if (type->mask & ((PLAYERITEMTYPE_s *)node->type)->mask) {
          if (Unk_005f3ca0(obj, node, 0, 1) == 0) {
            result = 0;
          }
        }
      }
    }
  }
  return result;
}

struct Unk5f3f00Bits {
  u32 lo : 25;
  u32 b25 : 1;
};

// FUNCTION: LEGOBATMAN 0x005f3f00
u8 *Unk_005f3f00(u8 *obj, u8 *item, i32 c, i32 b) {
  if (obj != 0 && item != 0 &&
      !(g_playeritem_962148 > 0.0f &&
        ((((PLAYERITEM_s *)item)->type->flags) & 1) != 0 &&
        (item[0x25] & 1) == 0 && item[0x24] == 0) &&
      Unk_005edb40((Unk5edb40Item *)item) == 0) {
    FUN_005f3bf0(obj);
    item[0x27] |= 2;
    if (*(i16 *)&((PLAYERITEM_s *)item)->type->f5c != -1) {
      FUN_005f3bf0(obj);
      if (item[0x26] == 2) {
        ((PLAYERITEM_s *)item)->f18 = ((PLAYERITEM_s *)item)->type->f38;
      } else if (PlayerItems_CanAddItem_005f3e70((GameObject_s *)obj,
                                                 ((PLAYERITEM_s *)item)->type,
                                                 (PLAYERITEM_s *)item) != 0) {
        i16 sfx;
        if (b != 0) {
          FUN_005f3420(obj, item, 3);
          obj[0x9db] = (*(u8 *)&g_unk00960550);
          obj[0x9d9] = 5;
          *(u8 **)&((GameObject_s *)obj)->det = item;
          obj[0x9e1] = (u8)c;
          i16 anim = ((PLAYERITEM_s *)item)->type->f_d2;
          if (anim != -1)
            ((GameObject_s *)obj)->s9d0 = anim;
          else
            ((GameObject_s *)obj)->s9d0 = g_unk00961aa8;
          f32 d = AnimDuration(((GameObject_s *)obj)->type15b0, ((GameObject_s *)obj)->s9d0,
                               0.0f, 0.0f, 1);
          ((GameObject_s *)obj)->f98c = d;
          if (d <= 0.0f)
            ((GameObject_s *)obj)->f98c = 0.5f;
          sfx = ((PLAYERITEM_s *)item)->type->f_f2;
          if (sfx != -1)
            GameAudio_PlaySfxById(sfx, &((GameObject_s *)obj)->v80, 0, 0);
        } else {
          FUN_005f3420(obj, item, 2);
          u8 *type = *(u8 **)&((PLAYERITEM_s *)item)->type;
          *(u8 **)&((PLAYERITEM_s *)item)->anim = type + 0x5c;
          ((PLAYERITEM_s *)item)->f18 = *(f32 *)(type + 0x38);
          sfx = *(i16 *)(type + 0xf2);
          if (sfx != -1)
            GameAudio_PlaySfxById(sfx, &((GameObject_s *)obj)->v80, 0, 0);
        }
      }
      if (item[0x26] == 2) {
        if (c != 0)
          *(u8 **)&((GameObject_s *)obj)->item_b20 = item;
        return item;
      }
    }
  }
  return 0;
}

struct Unk5f40d0Type {
  u32 pad0[0x30 / 4];
  u64 flags;
  u32 pad38[(0x5c - 0x38) / 4];
  i16 anim;
  u16 pad5e;
  u32 pad60[(0xfc - 0x60) / 4];
  i8 prio;
  u8 pad_fd;
  u8 bit;
};
struct Unk5f40d0Item {
  NULISTLNK link;
  Unk5f40d0Type *type;
  u32 pad0c[(0x25 - 0xc) / 4];
  u8 pad24[1];
  u8 flags25;
  u8 state;
};

// FUNCTION: LEGOBATMAN 0x005f40d0
u8 *Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b) {
  if (obj != 0) {
    i32 best = -1;
    Unk5f40d0Item *cand = 0;
    if ((((GameObject_s *)obj)->carried_item_flags & need) == need) {
      NULISTHDR *list = &((GameObject_s *)obj)->list;
      Unk5f40d0Item *node = (Unk5f40d0Item *)NuListGetHead(list);
      Unk5f40d0Item *next;
      if (node != 0) {
        do {
          next = (Unk5f40d0Item *)NuListGetNext(list, &node->link);
          Unk5f40d0Type *t = node->type;
          if ((t->flags & need) == need &&
              (excl == 0 || (t->flags & excl) != excl)) {
            u64 held = ((GameObject_s *)obj)->ub48;
            if ((held == 0 || (node->flags25 & 1) == 0 || t->bit >= 0x40 ||
                 ((1ull << t->bit) & held) == 0) &&
                t->anim != -1 &&
                (cand == 0 ||
                 (((node->flags25 & 1) == 0 || (cand->flags25 & 1) != 0) &&
                  (((node->flags25 & 1) == 0 && (cand->flags25 & 1) != 0) ||
                   t->prio > best || node->state == 2 || node->state == 3)))) {
              best = t->prio;
              cand = node;
            }
          }
          node = next;
        } while (next != 0);
        if (cand != 0)
          return Unk_005f3f00(obj, (u8 *)cand, c, b);
      }
    }
  }
  return 0;
}

extern "C" void PlatInstRotate(i32 id, i32 rotate);

struct Unk5f4270Sub24 {
  char pad0[0x148];
  u32 f148;
  char pad14c[0x1dc - 0x14c];
  i8 f1dc[0x2c];
  i8 f208;
};
struct Unk5f4270Sub54 {
  char pad0[0x24];
  Unk5f4270Sub24 *f24;
};
struct Unk5f4270Sub50 {
  char pad0[0x14];
  i32 f14[1];
};
struct Unk5f4270Anim {
  i16 id;
  char pad2[0x1c - 2];
  f32 f1c;
};

// FUNCTION: LEGOBATMAN 0x005f4270
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                  GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                  i32 def, f32 f) {
  u8 *o = (u8 *)obj;
  GameObject_s *ob = (GameObject_s *)obj;
  PLAYERITEMTYPE_s *t = (PLAYERITEMTYPE_s *)type;
  if (obj == 0 || type == 0)
    return 0;
  if ((ob->f54_54____->f24->f148 & 0x80000000) != 0)
    return 0;
  if (PlayerItems_DontPickUpItemType(obj, type) != 0)
    return 0;
  if (def == 0) {
    NULISTLNK *n = NuListGetHead(&ob->list);
    while (n != 0) {
      NULISTLNK *next = NuListGetNext(&ob->list, n);
      PLAYERITEM_s *it = (PLAYERITEM_s *)n;
      if ((it->flags25 & 1) == 0 && ((t->flags ^ it->type->flags) & 0x400) == 0) {
        if (it->type->flags & 1)
          PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 0, 0);
        else
          PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 1, 0);
      }
      n = next;
    }
  }
  PLAYERITEM_s *it = (PLAYERITEM_s *)NuListGetHead(&ob->freeItems);
  if (it != 0) {
    NuListRemove(&ob->freeItems, (NULISTLNK *)it);
    memset(it, 0, 40);
    NuListAppend(&ob->list, (NULISTLNK *)it);
    it->flags |= 1;
    it->type = t;
    FUN_005edb90((Unk5edb90Id *)&it->fc, (WORLDINFO_s *)WORLD,
                 (char *)blowup);
    it->b24 = t->ffa;
    if (def != 0)
      it->flags25 |= 1;
    if (((GameObject_s *)o)->player_index != -1) {
      if (f > 0.0f)
        it->f20 = f;
      else
        it->f20 = it->type->f40;
    }
    if (((held != 0 || current != 0) &&
         Unk_005f3f00(o, (u8 *)it, current, 0) != 0) ||
        FUN_005f3b10(o, (u8 *)it, 1) != 0) {
      if (it->anim_14 != 0)
        it->f1c = it->anim_14->f1c;
      FUN_005f13d0((GameObject_s *)obj);
      if ((it->type->flags & 0x8000) != 0 && it->type->wf8 != -1) {
        if (((GameObject_s *)o)->sb54 != -1) {
          DeletePlatinst(((GameObject_s *)o)->sb54);
          ((GameObject_s *)o)->sb54 = -1;
          o[0xb57] = 0;
        }
        i32 idx;
        if (it->anim_14 != 0)
          idx = ob->f54_54____->f24->f1dc[it->anim_14->id];
        else
          idx = ob->f54_54____->f24->f208;
        if (idx != -1 && ob->f50_50__->f14[idx] != 0) {
          ((GameObject_s *)o)->sb54 =
              NewPlatPickupInst(o + idx * 0x40 + 0xb98, it->type->wf8);
          if (((GameObject_s *)o)->sb54 != -1) {
            PlatInstRotate(((GameObject_s *)o)->sb54, 1);
            o[0xb57] = 1;
          }
        }
      }
      return (PLAYERITEM_s *)it;
    }
  }
  return 0;
}

struct Unk5f4550Anim {
  i16 id;
};
struct Unk5f4550Sub24 {
  char pad0[0x1dc];
  i8 f1dc[0x2c];
  i8 f208;
};
struct Unk5f4550Sub54 {
  char pad0[0x24];
  Unk5f4550Sub24 *f24;
};
struct Unk5f4550Sub50 {
  char pad0[0x14];
  i32 f14[1];
};

// FUNCTION: LEGOBATMAN 0x005f4550
i32 FUN_005f4550(GameObject_s *a, u8 *b, i32 c) {
  if (a != 0 && b != 0) {
    nuvec_s v;
    nuvec_s *pv = 0;
    PLAYERITEM_s *best = 0;
    if ((((GameObject_s *)b)->flags140c & 0x80000000) == 0 && b[0x24c] == 0xff) {
      NULISTHDR *list = &((GameObject_s *)b)->list;
      PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list);
      PLAYERITEM_s *next;
      for (; node != 0; node = next) {
        next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
        if (node->b26 == 2 && (node->type->flags & 0x8000000000ull) == 0 &&
            PlayerItems_DontPickUpItemType(
                (GameObject_s *)a, (PLAYERITEMTYPE_s *)node->type) == 0) {
          if (c != -1) {
            u64 m = (u64)(i64)c;
            if ((node->type->flags & m) != m)
              continue;
          }
          if (best == 0 || (node->type->flags & 1) != 0)
            best = node;
        }
      }
      if (best != 0) {
        Unk5f4550Anim *an = best->f14;
        GameObject_s *ob = (GameObject_s *)b;
        i32 i1;
        if (an != 0)
          i1 = ob->f54_54_____->f24->f1dc[an->id];
        else
          i1 = ob->f54_54_____->f24->f208;
        nuvec_s *p1;
        if (i1 != -1 && ob->f50_50___->f14[i1] != 0)
          p1 = (nuvec_s *)(ob->fbc8 + i1 * 0x40);
        else
          p1 = &ob->v80;
        i32 i2;
        if (an != 0)
          i2 = a->f54_54_____->f24->f1dc[an->id];
        else
          i2 = a->f54_54_____->f24->f208;
        nuvec_s *p2;
        if (i2 != -1 && a->f50_50___->f14[i2] != 0)
          p2 = (nuvec_s *)(a->fbc8 + i2 * 0x40);
        else
          p2 = &a->v80;
        if (FUN_005f14c0(p1, p2, &v) != 0)
          pv = &v;
        i32 d = PlayerItems_DropItem((GameObject_s *)b, (PLAYERITEM_s *)best, 1,
                                     pv);
        if (d != 0)
          SetUnk5f06a0Field238((Unk5f06a0View *)d, (i32)a);
        return d;
      }
    }
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x00960584
extern i32 g_unk00960584b;
extern "C" void PlatOnOff(i32 index, i32 enabled);
// GLOBAL: LEGOBATMAN 0x0095f730
extern i32 GAMEPAD_SPECIAL;
struct Unk5f4730Anim {
  char pad0[0xce];
  i16 sce;
  char padd0[2];
  i16 sd2;
  char padd4[0xde - 0xd4];
  i16 sde;
};
struct Unk5f4730Ctl {
  char pad0[8];
  u32 f8;
  char padc[0x28 - 0xc];
  f32 f28;
};
struct Unk5f4730Info {
  char pad0[0xa0];
  f32 fa0;
};
struct Unk5f4730Mid {
  char pad0[0x24];
  Unk5f4730Info *p24;
};

// FUNCTION: LEGOBATMAN 0x005f4730
static void FUN_005f4730(GameObject_s *o) {
  i32 ready = 0;
  if (*(i32 *)(i8 *)&g_unk00960584b != -1 &&
      o->context_id == *(i32 *)(i8 *)&g_unk00960584b) {
    f32 reach = o->p54_54_->p24->fa0 * o->scale;
    f32 dist = o->velocity.x * o->velocity.x + o->velocity.y * o->velocity.y + o->velocity.z * o->velocity.z;
    if (dist <= reach * reach) {
      PlatOnOff(o->sb54, 1);
      o->bb57 = 1;
    } else {
      PlatOnOff(o->sb54, 0);
      o->bb57 = 0;
      if (!(o->flags1fc & 0x80))
        ready = 1;
    }
    if (o->b9d9 == 0) {
      f32 af;
      f32 *ap;
      if (o->gizmo != 0 && Unk5f1f20((GIZMOBLOWUP_s *)o->gizmo) == 0) {
        o->gizmo = 0;
        o->context_id = -1;
        return;
      }
      o->f98c = o->f98c - FRAMETIME;
      af = AnimListFrame((CHARACTERMODEL_s *)o->model_50, o->s9d0, 0);
      ap = AnimPlaying(&o->anim_packet, o->s9d0, 1, 0);
      if ((af > 1.0f && ap != 0 && *ap >= af) || o->f98c <= 0.0f) {
        GIZMOBLOWUP_s *g = o->gizmo;
        if (g != 0) {
          PLAYERITEMTYPE_s *t = PlayerItemType_FindFromIx(g->type->b106);
          if (t != 0) {
            void *item =
                PlayerItems_AddItem((GameObject_s *)o, t, (GIZMOBLOWUP_s *)g, 1,
                                    1, 0, t->f40);
            if (item != 0) {
              o->p9b8 = item;
              o->gizmo->flags |= 0x20000000;
              o->gizmo->b122 |= 1;
              GizmoBlowupBlowup((GIZMOBLOWUP_s *)o->gizmo, 0, 7, -1, 0, 1);
              o->gizmo = 0;
            }
          }
        }
      }
      if (o->f98c <= 0.0f) {
        GIZMOBLOWUP_s *n = (GIZMOBLOWUP_s *)o->p9b8;
        o->gizmo = n;
        if (n == 0) {
          o->context_id = -1;
          return;
        }
        o->b9d9 = 1;
        o->s9d0 = n->anim->sce;
        o->f998 = 0.1f;
        o->yaw58 = o->u246;
        o->move_angle = o->u246;
      }
    } else if (o->b9d9 == 1) {
      GIZMOBLOWUP_s *g = o->gizmo;
      if (g == 0 || !(g->b27 & 1) || g->anim == 0) {
        o->context_id = -1;
        return;
      }
      if (ready == 0 && !(o->p112c_112c->f8 & ((u32)GAMEPAD_SPECIAL))) {
        if (o->f998 > 0.0f) {
          o->f998 = o->f998 - FRAMETIME;
        } else {
          i32 anim;
          if (o->p112c_112c->f28 > 0.0f) {
            anim = g->anim->sde;
          } else {
            anim = g->anim->sce;
            o->yaw58 = o->u246;
            o->move_angle = o->u246;
          }
          if (anim != o->s9d0) {
            o->f998 = 0.2f;
            o->s9d0 = anim;
          }
        }
        return;
      }
      o->b9d9 = 2;
      i16 sd2 = g->anim->sd2;
      o->s9d0 = sd2;
      o->flags9e4 &= ~0x40;
      o->f98c = AnimDuration(o->type15b0, o->s9d0, 0.0f, 0.0f, 1);
      if (o->f98c <= 0.0f)
        o->f98c = 0.5f;
    } else if (o->b9d9 == 2) {
      f32 af;
      f32 *ap;
      o->f98c = o->f98c - FRAMETIME;
      af = AnimListFrame((CHARACTERMODEL_s *)o->model_50, o->s9d0, 0);
      ap = AnimPlaying(&o->anim_packet, o->s9d0, 1, 0);
      if ((af > 1.0f && ap != 0 && *ap >= af) || o->f98c <= 0.0f) {
        GIZMOBLOWUP_s *g = o->gizmo;
        if (g != 0 && (g->b27 & 1)) {
          if (PlayerItems_DropItem((GameObject_s *)o, (PLAYERITEM_s *)g, 0, 0))
            o->gizmo = 0;
        }
      }
      if (o->f98c <= 0.0f)
        o->context_id = -1;
    }
  }
}

// Keeps FUN_005f2270 alive and static until its caller (0x005f56d0) is in
// this file.
u8 *Unk_InlineUser_005f2270(u8 *obj, u8 *only) {
  return FUN_005f2270(obj, only);
}

// Keeps FUN_005f4730 alive and static until its caller (0x005f56d0) is in
// this file.
void Unk_InlineUser_005f4730(GameObject_s *o) { FUN_005f4730(o); }

struct Unk5f4b50Slot {
  PLAYERITEMTYPE_s *type;
  u32 id;
  u32 f4;
  f32 f8;
  u16 fc;
  i16 player;
  u16 flags;
  u16 pad16;
};
struct Unk5f4b50Type {
  char pad0[0x30];
  u64 flags;
};
struct Unk5f4b50Node {
  char pad0[8];
  Unk5f4b50Type *type;
};
// GLOBAL: LEGOBATMAN 0x00960584
extern i32 g_unk00960584b;

// FUNCTION: LEGOBATMAN 0x005f4b50
void FUN_005f4b50(WORLDINFO_s *world) {
  Unk5f4b50Slot *slot = (Unk5f4b50Slot *)g_unk00ac9ce8;
  for (i32 i = 0; i < 32; i++, slot++) {
    u32 *id = &slot->id;
    if (slot->flags & 1) {
      char *item = FUN_005edc20(world, id);
      if (g_unk00aca008 != 0 && slot->player != -1) {
        GameObject_s *obj = (GameObject_s *)Player[slot->player];
        PLAYERITEM_s *r = (PLAYERITEM_s *)PlayerItems_AddItem(
            obj, slot->type, (GIZMOBLOWUP_s *)item, (slot->flags >> 2) & 1,
            (slot->flags >> 3) & 1, 0, slot->f8);
        if (r != 0) {
          r->fc = *id;
          r->f10 = slot->f4;
        }
      }
      if (item != 0)
        ((GIZMOBLOWUP_s *)item)->flags |= 0x20000000;
    }
  }
  if (g_unk00aca008 == 0) {
    i32 i;
    char *base = (char *)((GameObject_s *)Obj);
    for (i = 0; i < HIGHGAMEOBJECT; i++) {
      char *e = base + i * 0x1648;
      if ((e[0x1fc] & 1) && (i8)e[0x24c] == -1) {
        NULISTHDR *list = (NULISTHDR *)(e + 0xb18);
        NULISTLNK *node = NuListGetHead(list);
        while (node != 0) {
          char *item = FUN_005edc20(world, (u32 *)((char *)node + 0xc));
          if (item != 0)
            ((GIZMOBLOWUP_s *)item)->flags |= 0x20000000;
          node = NuListGetNext(list, node);
        }
      }
    }
  }
  for (i32 j = 0; j < 8; j++) {
    GameObject_s *p = (GameObject_s *)Player[j];
    if (p != 0 && (p->flags1fc & 1)) {
      FUN_005f13d0((GameObject_s *)p);
      if (p->flags1fc & 0x1000) {
        NULISTHDR *list = &p->list;
        NULISTLNK *node = NuListGetHead(list);
        while (node != 0) {
          if (((Unk5f4b50Node *)node)->type->flags & 0x8000) {
            p->context_id = (*(i8 *)&g_unk00960584b);
            p->b9d9 = 1;
            p->grapple = node;
            break;
          }
          node = NuListGetNext(list, node);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005f4d80
static __declspec(noinline) void FUN_005f4d80(GameObject_s *obj, int flag,
                                              int arg) {
  NULISTHDR *list = &obj->list;
  NULISTLNK *next;
  for (NULISTLNK *n = NuListGetHead(list); n != 0; n = next) {
    PLAYERITEM_s *node = (PLAYERITEM_s *)n;
    next = NuListGetNext(list, n);
    if (!(*((u8 *)node + 0x27) & 2)) {
      if (flag != 0) {
        if (*((char *)obj + 0x9db) != g_unk00960550 ||
            *((u8 *)obj + 0x9d9) != 4) {
          Unk_005f3ca0(obj, node, 1, arg);
        } else if (obj->p9bc_9bc______ != node)
          Unk_005f3ca0(obj, node, 0, arg);
      } else
        Unk_005f3ca0(obj, node, 0, arg);
    }
  }
}

struct Unk5f52c0Inner {
  char pad0[0x1cc];
  short ix;
};
struct Unk5f52c0Mid {
  char pad0[0x24];
  Unk5f52c0Inner *inner;
};
// GLOBAL: LEGOBATMAN 0x0096214c
f32 g_unk0096214c = 2.0f;
// GLOBAL: LEGOBATMAN 0x00962150
i32 g_unk00962150 = 1;
// GLOBAL: LEGOBATMAN 0x00960584
extern i32 g_unk00960584b;
struct ACTIONINFO_s;
struct ACTIONINFO_s;
// GLOBAL: LEGOBATMAN 0x00942cb0
extern ACTIONINFO_s *g_unk00942cb0;
struct Unk5f4e00Slot {
  char pad0[4];
  u32 f4;
};
struct Unk5f4e00Mid {
  char pad0[8];
  Unk5f4e00Slot **slots;
};
struct Unk5f4e00Cfg {
  char pad0[0x24];
  struct Unk5f4e00Cfg2 *p24;
};
struct Unk5f4e00Cfg2 {
  char pad0[0x148];
  u32 f148;
};

// FUNCTION: LEGOBATMAN 0x005f4e00
void FUN_005f4e00(GameObject_s *obj) {
  u8 *o = (u8 *)obj;
  GameObject_s *ob = (GameObject_s *)obj;
  PLAYERITEM_s *n;
  PLAYERITEM_s *next;
  numtx_s loc;
  i32 flag = 0;
  if (!(ob->p54_54____->p24->f148 & 0x80000000)) {
    i32 ca = CurrentAnim(&((GameObject_s *)o)->anim_packet);
    if (ca != -1) {
      Unk5f4e00Slot **slot = &ob->p50_50_->slots[ca];
      if (ob->p50_50_->slots[ca] != 0 && ((*slot)->f4 & 0x100000)) {
        flag = 1;
        FUN_005f4d80(obj, 0, 1);
      }
    }
    i32 count;
    n = (PLAYERITEM_s *)NuListGetHead(&((GameObject_s *)o)->list);
    count = 0;
    for (; n != 0; n = next) {
      count++;
      next = (PLAYERITEM_s *)NuListGetNext(&((GameObject_s *)o)->list,
                                            (NULISTLNK *)n);
      n->flags &= 0xfd;
      if (n->f20 > 0.0f) {
        n->f20 -= FRAMETIME;
        if (n->f20 <= 0.0f) {
          n->f20 = 0.0f;
          FUN_005f2190((GameObject_s *)obj, (PLAYERITEM_s *)n, &loc);
          u64 tf = n->type->flags;
          if (tf & 0x1000) {
            PlayerItem_ReleaseBlowup(&n->fc, 1);
            if ((*(void (**)(PLAYERITEMTYPE_s *, Unk5f2ad0Obj *, i32)) &
                 g_unk00aca004) != 0)
              (*(void (**)(PLAYERITEMTYPE_s *, Unk5f2ad0Obj *, i32)) &
               g_unk00aca004)((PLAYERITEMTYPE_s *)n->type, (Unk5f2ad0Obj *)&loc,
                              0);
            PlayerItems_RemoveItem(obj, (PLAYERITEM_s *)n, 1);
          } else if (tf & 0x80) {
            PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 0, 0);
          }
        }
      }
    }
    for (n = (PLAYERITEM_s *)NuListGetHead(&((GameObject_s *)o)->list); n != 0;
         n = next) {
      next = (PLAYERITEM_s *)NuListGetNext(&((GameObject_s *)o)->list,
                                            (NULISTLNK *)n);
      u64 busy = n->type->flags & 0x8000;
      if (busy != 0 && (i32)ob->context_id != *(i32 *)(i8 *)&g_unk00960584b) {
        PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 0, 0);
        continue;
      }
      if (*(i32 *)(i8 *)&g_unk00960584b != -1 &&
          (i32)ob->context_id == *(i32 *)(i8 *)&g_unk00960584b && busy == 0) {
        n->f1c = SeekLinearF(n->f1c, 0.0f, g_unk0096214c * FRAMETIME);
      } else {
        i32 sel = ob->context_id;
        i32 act = *(i32 *)(u8 *)&g_unk00960550;
        if (ob->context_id == act && ob->b9d9 == 4 && ob->p9bc_9bc______ == n)
          goto seek_done;
        if (sel == act && ob->b9d9 == 5 && ob->p9bc_9bc______ == n)
          goto seek_done;
        {
          if (n->p14 != 0)
            n->f1c =
                SeekLinearF(n->f1c, n->p14->f1c, g_unk0096214c * FRAMETIME);
          else
            n->f1c = SeekLinearF(n->f1c, 0.0f, g_unk0096214c * FRAMETIME);
        }
      }
    seek_done:
      if (g_unk00aca000 != 0)
        g_unk00aca000((i32)obj, (i32)n, o + 0xb8, n->type, n->f20, 0, count);
      if (flag != 0)
        continue;
      switch (n->b26) {
      case 1:
        if ((i32)ob->context_id == *(i32 *)(u8 *)&g_unk00960550 && ob->b9d9 == 4 &&
            ob->p9bc_9bc______ == n)
          break;
        if (FUN_005f3b10((u8 *)obj, (u8 *)n, 1) == 0) {
          n->b26 = 2;
          FUN_005f11e0(o);
        }
        break;
      case 2:
        if (g_unk00aca8f8 != 0 &&
            ((n->flags25 & 1) || (n->type->flags & 0x2020001))) {
          Unk_005f3ca0((GameObject_s *)obj, (PLAYERITEM_s *)n, 1, 1);
          break;
        }
        if (g_playeritem_962148 > 0.0f && (n->type->flags & 1) &&
            !(n->flags25 & 1) && n->b24 == 0) {
          n->f18 -= FRAMETIME;
          if (n->f18 <= 0.0f)
            PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 0, 0);
          break;
        }
        if (ob->b24c_24c != 0xff && n->type->f38 > 0.0f) {
          n->f18 -= FRAMETIME;
          if (n->f18 <= 0.0f &&
              (((u32 *)((ACTIONINFO_s *)g_unk00942cb0))[ob->anim_packet.animation_index * 2 + 1] &
               0x200) &&
              g_unk00962150 != 0 && n->type->f40 == 0.0f) {
            n->f18 = 0.0f;
            Unk_005f3ca0((GameObject_s *)obj, (PLAYERITEM_s *)n, 1, 0);
          }
        }
        break;
      case 3:
        if ((i32)ob->context_id == *(i32 *)(u8 *)&g_unk00960550 && ob->b9d9 == 5 &&
            ob->p9bc_9bc______ == n)
          break;
        n->b26 = 2;
        FUN_005f11e0(o);
        n->p14 = &n->type->f5c;
        n->f18 = n->type->f38;
        break;
      }
    }
    if (ob->pb20 != 0) {
      if (ob->pb20->type == 0 || ob->pb20->b26 == 0)
        ob->pb20 = 0;
    }
    if (ob->pb20 == 0) {
      n = (PLAYERITEM_s *)NuListGetHead(&((GameObject_s *)o)->list);
      for (; n != 0; n = (PLAYERITEM_s *)NuListGetNext(
                         &((GameObject_s *)o)->list, (NULISTLNK *)n)) {
        if (n->b26 == 2) {
          ob->pb20 = n;
          break;
        }
      }
    }
    FUN_005f11e0(o);
    ob->fb48 = 0;
    ob->fb4c = 0;
  }
}

PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type,
                                  GIZMOBLOWUP_s *blowup, i32 held, i32 current,
                                  i32 def, f32 f);

// FUNCTION: LEGOBATMAN 0x005f52c0
void FUN_005f52c0(GameObject_s *obj, i32 current) {
  PLAYERITEMTYPE_s *type =
      PlayerItemType_FindFromIx(((GameObject_s *)obj)->mid_54->inner->ix);
  if (type != 0) {
    NULISTHDR *list = &obj->list;
    PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list);
    PLAYERITEM_s *next;
    for (; node != 0; node = next) {
      next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
      if (type == node->type) {
        PlayerItems_RemoveItem(obj, node, 1);
      }
    }
    PlayerItems_AddItem(obj, type, 0, 1, current, 1,
                        ((PLAYERITEMTYPE_s *)type)->f40);
  }
}

struct Unk5f5350TgtA {
  char pad0[0x58];
  nuvec_s pos;
  char pad64[0xa8 - 0x64];
  u8 fa8;
  char pada9[0xb0 - 0xa9];
  GIZMOBLOWUPTYPE_s *fb0;
};
struct Unk5f5350TgtB {
  char pad0[0x30];
  nuvec_s pos;
  char pad3c[0x244 - 0x3c];
  PLAYERITEMTYPE_s *f244;
};
struct Unk5f5350Sub {
  char pad0[0x148];
  i32 f148;
};
struct Unk5f5350Mid {
  char pad0[0x24];
  Unk5f5350Sub *f24;
};
// GLOBAL: LEGOBATMAN 0x00963238
i32 g_unk00963238 = -1;
// GLOBAL: LEGOBATMAN 0x00961ab0
i16 g_unk00961ab0 = -1;
// GLOBAL: LEGOBATMAN 0x00961ab4
i16 g_unk00961ab4 = -1;
// GLOBAL: LEGOBATMAN 0x00961ab8
i16 g_unk00961ab8 = -1;
// GLOBAL: LEGOBATMAN 0x00961abc
i16 g_unk00961abc = -1;
// GLOBAL: LEGOBATMAN 0x00961ac0
i16 g_unk00961ac0 = -1;
// GLOBAL: LEGOBATMAN 0x00961ac4
i16 g_unk00961ac4 = -1;
// GLOBAL: LEGOBATMAN 0x00961ac8
i16 g_unk00961ac8 = -1;
// GLOBAL: LEGOBATMAN 0x00961acc
i16 g_unk00961acc = -1;
// GLOBAL: LEGOBATMAN 0x00961ad0
i16 g_unk00961ad0 = -1;
// GLOBAL: LEGOBATMAN 0x00961ad4
i16 g_unk00961ad4 = -1;

static __forceinline f32 Unk5f5350Dur(GameObject_s *o) {
  return AnimDuration(o->type15b0, o->s9d0, 0.0f, 0.0f, 1);
}

// FUNCTION: LEGOBATMAN 0x005f5350
i32 FUN_005f5350(GameObject_s *obj, Unk5f5350TgtA *a, Unk5f5350TgtB *b) {
  GameObject_s *o = (GameObject_s *)obj;
  u32 fl = o->f54_54_______->f24->f148;
  if ((fl & 0x80000000) != 0)
    return 0;
  PLAYERITEMTYPE_s *t;
  nuvec_s *pos;
  f32 dur;
  i32 ok = 0;
  if (a != 0) {
    i8 ix = a->fb0->b106;
    t = (PLAYERITEMTYPE_s *)PlayerItemType_FindFromIx(ix);
    if (t != 0) {
      pos = &a->pos;
      if (ix != -1 && (a->fa8 & 4) != 0 &&
          ((fl & 0x200) == 0 || (o->flags1418 & 0x400000) != 0 ||
           (t->flags & 0x200000) == 0)) {
        if ((t->flags & 0x8000) != 0) {
          o->character_context = (*(i8 *)&g_unk00960584b);
          o->flags9e4 &= 0xf7ffffff;
          o->b9d9 = 0;
          o->grapple = a;
          o->b9e1 = 0;
          if (g_unk00963238 != -1 && t->fc8 == g_unk00963238)
            o->b9e1 = 1;
          o->s9d0 = t->fd0;
          o->move_angle = NuAtan2D(a->pos.x - o->position.x, a->pos.z - o->position.z);
          o->flags9e4 &= 0xffffffbf;
          dur = Unk5f5350Dur(o);
          o->f98c = dur;
          if (dur <= 0.0f)
            o->f98c = 0.5f;
          return 1;
        }
        if (PlayerItems_CanAddItem_005f3e70(obj, (PLAYERITEMTYPE_s *)t, 0) != 0) {
          o->character_context = (*(u8 *)&g_unk00960550);
          o->b9d9 = 0;
          o->grapple = a;
          o->move_angle = NuAtan2D(a->pos.x - o->position.x, a->pos.z - o->position.z);
          ok = 1;
        }
      }
    }
  } else if (b != 0 && (t = b->f244) != 0) {
    pos = &b->pos;
    if (PlayerItems_CanAddItem_005f3e70(obj, (PLAYERITEMTYPE_s *)t, 0) != 0) {
      o->character_context = (*(u8 *)&g_unk00960550);
      o->b9d9 = 1;
      o->grapple = b;
      o->move_angle = NuAtan2D(b->pos.x - o->position.x, b->pos.z - o->position.z);
      ok = 1;
    }
  }
  if (!ok)
    return 0;
  if ((t->flags & 0x8000) != 0) {
    o->s9d0 = t->fd0;
  } else if (pos && pos->y > o->v80.y) {
    if ((t->flags & 0x400) != 0)
      o->s9d0 = g_unk00961ab8;
    else
      o->s9d0 = g_unk00961ab0;
  } else {
    if ((t->flags & 0x400) != 0)
      o->s9d0 = g_unk00961abc;
    else
      o->s9d0 = g_unk00961ab4;
  }
  o->flags9e4 &= 0xffffffbf;
  o->f98c = AnimDuration(o->type15b0, o->s9d0, 0.0f, 0.0f, 1);
  if (o->f98c <= 0.0f)
    o->f98c = 0.5f;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005f5680
void FUN_005f5680(GameObject_s *obj) {
  if (*((u8 *)obj + 0x24c) == 0xff)
    PlayerItems_DropItems(obj, (unsigned __int64)-1, 0x20000000, 1, 1);
  else
    PlayerItems_DropItems(obj, 0x8001, 0x20000000, 0, 0);
}

struct PIPart {
  char pad0[0x148];
  u8 b148; // 0x148
  char pad149[0x1c4 - 0x149];
  void *f1c4; // 0x1c4
  char pad1c8[0x21c - 0x1c8];
  f32 f21c; // 0x21c
  char pad220[0x230 - 0x220];
  u32 id; // 0x230
  char pad234[0x244 - 0x234];
  PLAYERITEMTYPE_s *type; // 0x244
};
struct PIPlug {
  char pad0[0x10];
  nuvec_s pos; // 0x10
  char pad1c[0x22 - 0x1c];
  u16 plug_flags; // 0x22
  char pad24[0x2c - 0x24];
  i16 plugged; // 0x2c
  char pad2e[0x40 - 0x2e];
  f32 radius; // 0x40
  char pad44[0x8b - 0x44];
  u8 b8b; // 0x8b
};
struct PIPad {
  nupad_s *pad;
  char pad4[0x28 - 4];
  f32 stick; // 0x28
};

#define PIOBJ(object) ((GameObject_s *)(object))

// GLOBAL: LEGOBATMAN 0x00961990
i16 LEGOACT_SUPERCARRY_BASH = -1;
// GLOBAL: LEGOBATMAN 0x00961aac
i16 g_unk00961aac = -1;
// GLOBAL: LEGOBATMAN 0x00961ad8
i16 g_unk00961ad8 = -1;
// GLOBAL: LEGOBATMAN 0x00961adc
i16 g_unk00961adc = -1;
// GLOBAL: LEGOBATMAN 0x00961ae0
i16 DAT_00961ae0 = -1;
// GLOBAL: LEGOBATMAN 0x00961ae4
i16 g_unk00961ae4 = -1;
// GLOBAL: LEGOBATMAN 0x00961ae8
i16 g_unk00961ae8 = -1;
// GLOBAL: LEGOBATMAN 0x00961aec
i16 g_unk00961aec = -1;
// GLOBAL: LEGOBATMAN 0x00961af0
i16 g_unk00961af0 = -1;
// GLOBAL: LEGOBATMAN 0x00961af4
i16 g_unk00961af4 = -1;
// GLOBAL: LEGOBATMAN 0x00961af8
i16 DAT_00961af8 = -1;
// GLOBAL: LEGOBATMAN 0x00961b00
i16 g_unk00961b00 = -1;
// GLOBAL: LEGOBATMAN 0x00961b04
i16 g_unk00961b04 = -1;
// GLOBAL: LEGOBATMAN 0x00961b08
i16 g_unk00961b08 = -1;
// GLOBAL: LEGOBATMAN 0x00961b0c
i16 g_unk00961b0c = -1;
// GLOBAL: LEGOBATMAN 0x00961b10
u16 g_unk00961b10 = 65535;
// GLOBAL: LEGOBATMAN 0x00961b14
i16 g_unk00961b14 = -1;
// GLOBAL: LEGOBATMAN 0x00961b1c
i16 g_unk00961b1c = -1;
// GLOBAL: LEGOBATMAN 0x00961b20
i16 g_unk00961b20 = -1;
// GLOBAL: LEGOBATMAN 0x00961b24
i16 g_unk00961b24 = -1;
// GLOBAL: LEGOBATMAN 0x00961b28
u16 g_961b28 = 65535;
// GLOBAL: LEGOBATMAN 0x00961b2c
u16 g_961b2c = 65535;
// GLOBAL: LEGOBATMAN 0x00961b30
i32 g_unk00961b30 = 1;
// GLOBAL: LEGOBATMAN 0x00961c0c
i32 g_unk00961c0c = -1;
// GLOBAL: LEGOBATMAN 0x00961c14
i32 g_unk00961c14 = -1;
// GLOBAL: LEGOBATMAN 0x00961c18
i32 FireBoltCreatureMinikit = -1;
// GLOBAL: LEGOBATMAN 0x00961c20
i32 FireBoltCreatureDefault = -1;
// GLOBAL: LEGOBATMAN 0x00961c24
i32 FireBoltCreatureLarge = -1;
// GLOBAL: LEGOBATMAN 0x00961c2c
i32 FireBoltCreatureSmall = -1;
// GLOBAL: LEGOBATMAN 0x00961c34
i32 g_unk00961c34 = -1;
// GLOBAL: LEGOBATMAN 0x00961c38
i32 g_unk00961c38 = -1;
// GLOBAL: LEGOBATMAN 0x00961c3c
i32 g_unk00961c3c = -1;
// GLOBAL: LEGOBATMAN 0x00961c40
i32 g_unk00961c40 = -1;
// GLOBAL: LEGOBATMAN 0x00961c48
i32 g_unk00961c48 = -1;
// GLOBAL: LEGOBATMAN 0x00961c4c
i32 g_unk00961c4c = -1;
// GLOBAL: LEGOBATMAN 0x00961c50
i32 g_unk00961c50 = -1;
// GLOBAL: LEGOBATMAN 0x00961c54
i32 g_unk00961c54 = -1;
// GLOBAL: LEGOBATMAN 0x00961c58
i32 g_unk00961c58 = -1;
// GLOBAL: LEGOBATMAN 0x00961c5c
f32 BoltShootParameter = 0.1f;
// GLOBAL: LEGOBATMAN 0x00962170
f32 g_unk00962170 = 0.4f;
// GLOBAL: LEGOBATMAN 0x00962174
f32 g_unk00962174 = 0.6f;
// GLOBAL: LEGOBATMAN 0x00965604
extern f32 PUNCHGAP;

struct CONTEXTOPPONENT;
struct Unk0062bf50;
struct Unk0062bf60Obj;
struct Unk0062bff0Target;
struct Unk0062bf60Obj;
struct Unk0062c0f0Target;
struct GameObject_s;
struct Unk0062c160Target;
struct ViewA_005a7d20;
struct GameObject_s;

Unk0062c0f0Target *FUN_0062c0f0(Unk0062bf60Obj *o);
Unk0062c160Target *FUN_0062c160(GameObject_s *o);
i32 Unk_0062c5b0(char *obj);
void FUN_005a7d20(ViewA_005a7d20 *a, GameObject_s *b);
i32 FUN_004c56e0(char *obj);
i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent,
                          f32 range);

// The carried items' move and its buttons. While the move runs it steps the
// stage: 0 / 1 pick up a blowup / a part, 2 throw, 3 swing, 4 put away, 5 take
// out, 6 put into a plug, 7 hand over. Otherwise mode 0 plugs or swings the
// held item, mode 1 aims and throws, mode 2 swaps between the hand and the
// back.
// FUNCTION: LEGOBATMAN 0x005f56d0
void FUN_005f56d0(GameObject_s *obj, u32 attack_pressed, u32 use_pressed,
                  i32 mode) {
  i32 plug_flags = 0;
  i32 attack;
  i32 use;
  f32 start;
  f32 end;
  f32 from;
  f32 to;
  f32 dist;
  f32 *frame;
  if (*(i32 *)(u8 *)&g_unk00960550 == -1) {
    return;
  }
  if (PIOBJ(obj)->p54_54____->p24->f148 & 0x80000000) {
    return;
  }
  if (mode == 0) {
    FUN_005f4730((GameObject_s *)obj);
  }
  if (PIOBJ(obj)->fb84 > 0.0f) {
    PIOBJ(obj)->fb84 -= FRAMETIME;
    if (PIOBJ(obj)->fb84 < 0.0f) {
      PIOBJ(obj)->fb84 = 0.0f;
    }
  }
  attack = 0;
  use = 0;
  if (PIOBJ(obj)->context_id == *(i32 *)(u8 *)&g_unk00960550) {
    if (mode != 0) {
      return;
    }
    if (PIOBJ(obj)->b9d9 == 0 || PIOBJ(obj)->b9d9 == 1) {
      PIOBJ(obj)->f98c -= FRAMETIME;
      start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                            PIOBJ(obj)->s9d0, 0);
      frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->packet,
                          PIOBJ(obj)->s9d0, 1, 0);
      if ((start > 1.0f && frame != NULL && *frame >= start) ||
          PIOBJ(obj)->f98c <= 0.0f) {
        PLAYERITEM_s *item = NULL;
        if (PIOBJ(obj)->b9d9 == 0) {
          GIZMOBLOWUP_s *blowup = ((GIZMOBLOWUP_s *)PIOBJ(obj)->grapple);
          if (blowup != NULL) {
            if (Unk5f1f20((GIZMOBLOWUP_s *)blowup)) {
              PLAYERITEMTYPE_s *type =
                  (PLAYERITEMTYPE_s *)PlayerItemType_FindFromIx(blowup->type->b106);
              if (type != NULL) {
                item = (PLAYERITEM_s *)PlayerItems_AddItem(
                    obj, (PLAYERITEMTYPE_s *)type, (GIZMOBLOWUP_s *)blowup, 1,
                    1, 0, type->f40);
                if (item != NULL) {
                  ((GIZMOBLOWUP_s *)PIOBJ(obj)->grapple)->flags |= 0x20000000;
                  ((GIZMOBLOWUP_s *)PIOBJ(obj)->grapple)->b122 |= 1;
                  GizmoBlowupBlowup((GIZMOBLOWUP_s *)PIOBJ(obj)->grapple, 0, 7, -1,
                                    0, 1);
                  PIOBJ(obj)->grapple = NULL;
                  if (PIOBJ(obj)->flags9e4 & 0x8000000) {
                    PlayerItem_ReleaseBlowup(&item->id.flags, 1);
                  }
                  Unk_005f0ec0((GameObject_s *)obj, (PLAYERITEMTYPE_s *)type);
                  item->flags |= 4;
                }
              }
            } else {
              PIOBJ(obj)->grapple = NULL;
            }
          }
        } else if (PIOBJ(obj)->b9d9 == 1) {
          PIPart *part = ((PIPart *)PIOBJ(obj)->grapple);
          if (part != NULL && (part->b148 & 1)) {
            PLAYERITEMTYPE_s *type = part->type;
            if (type != NULL) {
              GIZMOBLOWUP_s *blowup = (GIZMOBLOWUP_s *)FUN_005edc20(
                  (WORLDINFO_s *)WORLD, &part->id);
              item = (PLAYERITEM_s *)PlayerItems_AddItem(
                  obj, (PLAYERITEMTYPE_s *)type, blowup, 1, 1, 0, part->f21c);
              if (item != NULL) {
                ((PIPart *)PIOBJ(obj)->grapple)->f1c4 = NULL;
                KillPart((PART_s *)PIOBJ(obj)->grapple, 2);
                PIOBJ(obj)->grapple = NULL;
                Unk_005f0ec0((GameObject_s *)obj, (PLAYERITEMTYPE_s *)type);
                item->flags |= 4;
              }
            }
          }
        }
        if (item != NULL && (item->type->flags & 7)) {
          PIOBJ(obj)->fb84 = 5.0f;
        }
        if (PIOBJ(obj)->f98c <= 0.0f) {
          PIOBJ(obj)->context_id = -1;
        }
      } else if (PIOBJ(obj)->b9d9 == 0) {
        if (PIOBJ(obj)->grapple != NULL &&
            !Unk5f1f20((GIZMOBLOWUP_s *)PIOBJ(obj)->grapple)) {
          PIOBJ(obj)->grapple = NULL;
        }
      } else if (PIOBJ(obj)->b9d9 == 1) {
        if (PIOBJ(obj)->grapple != NULL &&
            !(((PIPart *)PIOBJ(obj)->grapple)->b148 & 1)) {
          PIOBJ(obj)->grapple = NULL;
        }
      }
    } else if (PIOBJ(obj)->b9d9 == 4) {
      PIOBJ(obj)->f98c -= FRAMETIME;
      start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                            PIOBJ(obj)->s9d0, 0);
      end = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                          PIOBJ(obj)->s9d0, 1);
      frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->packet,
                          PIOBJ(obj)->s9d0, 1, 0);
      PLAYERITEM_s *item = ((PLAYERITEM_s *)PIOBJ(obj)->grapple);
      if (item != NULL && item->type != NULL && item->p14 != NULL) {
        f32 t;
        from = item->p14->f1c;
        to = item->type->bfd ? item->type->holstered_scale : 0.0f;
        if (start >= 1.0f && end >= 1.0f && end > start) {
          if (frame != NULL) {
            t = (*frame - start) / (end - start);
            if (t > 1.0f) {
              t = 1.0f;
            } else if (t < 0.0f) {
              t = 0.0f;
            }
            item->f1c = (1.0f - t) * from + t * to;
          } else {
            item->f1c = from;
          }
        } else {
          ((PLAYERITEM_s *)PIOBJ(obj)->grapple)->f1c =
              SeekLinearF(item->f1c, to, g_unk0096214c * FRAMETIME);
        }
      }
      if ((end > 1.0f && frame != NULL && *frame >= end) ||
          PIOBJ(obj)->f98c <= 0.0f) {
        item = ((PLAYERITEM_s *)PIOBJ(obj)->grapple);
        if (item != NULL && (item->flags & 1)) {
          if (!FUN_005f3b10((u8 *)obj, (u8 *)item, PIOBJ(obj)->b9e1_9e1)) {
            FUN_005f3420((u8 *)obj, (u8 *)PIOBJ(obj)->grapple, 2);
          }
          PIOBJ(obj)->grapple = NULL;
        }
        if (PIOBJ(obj)->f98c <= 0.0f) {
          PIOBJ(obj)->context_id = -1;
        }
      }
    } else if (PIOBJ(obj)->b9d9 == 5) {
      PIOBJ(obj)->f98c -= FRAMETIME;
      start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                            PIOBJ(obj)->s9d0, 0);
      end = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                          PIOBJ(obj)->s9d0, 1);
      frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->packet,
                          PIOBJ(obj)->s9d0, 1, 0);
      PLAYERITEM_s *item = ((PLAYERITEM_s *)PIOBJ(obj)->grapple);
      if (item != NULL && item->type != NULL) {
        f32 t;
        from = item->type->bfd ? item->type->holstered_scale : 0.0f;
        to = item->type->f5c.f1c;
        if (start >= 1.0f && end >= 1.0f && end > start) {
          if (frame != NULL) {
            t = (*frame - start) / (end - start);
            if (t > 1.0f) {
              t = 1.0f;
            } else if (t < 0.0f) {
              t = 0.0f;
            }
            item->f1c = (1.0f - t) * from + t * to;
          } else {
            item->f1c = from;
          }
        } else {
          ((PLAYERITEM_s *)PIOBJ(obj)->grapple)->f1c =
              SeekLinearF(item->f1c, to, g_unk0096214c * FRAMETIME);
        }
      }
      if ((start > 1.0f && frame != NULL && *frame >= start) ||
          PIOBJ(obj)->f98c <= 0.0f) {
        item = ((PLAYERITEM_s *)PIOBJ(obj)->grapple);
        if (item != NULL && (item->flags & 1) &&
            item->p14 != &item->type->f5c) {
          FUN_005f3420((u8 *)obj, (u8 *)item, 2);
          ((PLAYERITEM_s *)PIOBJ(obj)->grapple)->f18 =
              ((PLAYERITEM_s *)PIOBJ(obj)->grapple)->type->f38;
          if (PIOBJ(obj)->b9e1_9e1) {
            PIOBJ(obj)->pb20 = ((PLAYERITEM_s *)PIOBJ(obj)->grapple);
          }
          ((PLAYERITEM_s *)PIOBJ(obj)->grapple)->p14 =
              &((PLAYERITEM_s *)PIOBJ(obj)->grapple)->type->f5c;
        }
        if (PIOBJ(obj)->f98c <= 0.0f) {
          PIOBJ(obj)->context_id = -1;
        }
      }
    } else if (PIOBJ(obj)->b9d9 == 6) {
      PIOBJ(obj)->f98c -= FRAMETIME;
      start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                            PIOBJ(obj)->s9d0, 0);
      frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->packet,
                          PIOBJ(obj)->s9d0, 1, 0);
      if ((start > 1.0f && frame != NULL && *frame >= start) ||
          PIOBJ(obj)->f98c <= 0.0f) {
        if (PIOBJ(obj)->grapple != NULL &&
            (((PLAYERITEM_s *)PIOBJ(obj)->grapple)->flags & 1) &&
            PIOBJ(obj)->plug != NULL) {
          ((PLAYERITEM_s *)PIOBJ(obj)->grapple)->flags |= 2;
          PIPlug *plug = PIOBJ(obj)->plug;
          if (plug->plugged == 0) {
            PLAYERITEM_s *item = ((PLAYERITEM_s *)PIOBJ(obj)->grapple);
            PIItemId id = item->id;
            u32 flags = PlayerItems_CombineFlags((Unk5edb70A *)item->type,
                                                 (PIItemId *)&id);
            PlayerItems_RemoveItem(obj, (PLAYERITEM_s *)item, 0);
            PIOBJ(obj)->grapple = NULL;
            Plug_Plug((Unk66ebf0 *)plug, (i32)obj, flags);
            FUN_005edec0((PIItemId *)&id);
            PlayerItem_ReleaseBlowup(&id.flags, 0);
          }
        }
        if (PIOBJ(obj)->f98c <= 0.0f) {
          PIOBJ(obj)->context_id = -1;
        }
      }
    } else if (PIOBJ(obj)->b9d9 == 3) {
      PIOBJ(obj)->f98c -= FRAMETIME;
      start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                            PIOBJ(obj)->s9d0, 0);
      frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->packet,
                          PIOBJ(obj)->s9d0, 1, 0);
      if ((start > 1.0f && frame != NULL && *frame >= start) ||
          PIOBJ(obj)->f98c <= 0.0f) {
        if (PIOBJ(obj)->grapple != NULL &&
            (((PLAYERITEM_s *)PIOBJ(obj)->grapple)->flags & 1)) {
          Unk_005f3f00((u8 *)obj, (u8 *)PIOBJ(obj)->grapple, 1, 0);
          ((PLAYERITEM_s *)PIOBJ(obj)->grapple)->flags |= 2;
          GIZMOBLOWUP_s *blowup = PIOBJ(obj)->targets.blowup;
          if (blowup != NULL) {
            if (!(blowup->flags & 1) && (blowup->flags & 0x4000) &&
                (blowup->flags & 0x800000) &&
                !(PIOBJ(obj)->collision_max.y < blowup->bounds_min.y) &&
                !(PIOBJ(obj)->collision_min.y > blowup->bounds_max.y)) {
              if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, 1, 1, 0, 1)) {
                u16 sfx = ((PLAYERITEM_s *)PIOBJ(obj)->grapple)->type->hit_sfx;
                if (sfx != 0xffff) {
                  GameAudio_PlaySfxById((i16)sfx,
                                        &PIOBJ(obj)->v80, 0, 0);
                }
                NewBuzz(PIOBJ(obj)->f_112c_->pad, 0.1f, 0);
              }
              NewRumble(PIOBJ(obj)->f_112c_->pad, 0.5f, 0);
            }
          } else if (ObjOpponentStillThere(obj, PIOBJ(obj)->targets.opponent,
                                           PUNCHGAP)) {
            ObjHitObj(obj, PIOBJ(obj)->targets.opponent, 1,
                      ObjHitObj_Flags(obj) | 0x2000, 0, 1);
            if (((PLAYERITEM_s *)PIOBJ(obj)->grapple)->type->flags & 8) {
              if ((*(void (**)(PLAYERITEMTYPE_s *, Unk5f2ad0Obj *, i32)) &
                   g_unk00aca004) != NULL) {
                numtx_s hand;
                FUN_005f2190((GameObject_s *)obj,
                             (PLAYERITEM_s *)PIOBJ(obj)->grapple, &hand);
                (*(void (**)(PLAYERITEMTYPE_s *, Unk5f2ad0Obj *, i32)) &
                 g_unk00aca004)(
                    (PLAYERITEMTYPE_s *)((PLAYERITEM_s *)PIOBJ(obj)->grapple)->type,
                    (Unk5f2ad0Obj *)&hand, (i32)obj);
              }
              PlayerItem_ReleaseBlowup(&((PLAYERITEM_s *)PIOBJ(obj)->grapple)->id.flags,
                                       1);
              PlayerItems_RemoveItem(obj, (PLAYERITEM_s *)PIOBJ(obj)->grapple, 1);
            }
            PIOBJ(obj)->grapple = NULL;
          }
        }
        if (PIOBJ(obj)->f98c <= 0.0f) {
          PIOBJ(obj)->context_id = -1;
        }
      }
    } else if (PIOBJ(obj)->b9d9 == 2) {
      if (PIOBJ(obj)->grapple != NULL && (((PLAYERITEM_s *)PIOBJ(obj)->grapple)->flags & 1)) {
        ((PLAYERITEM_s *)PIOBJ(obj)->grapple)->flags |= 2;
        if (PIOBJ(obj)->targets.blowup != NULL) {
          FUN_0062c880((char *)obj, (i32)PIOBJ(obj)->targets.blowup, 9);
        } else if (PIOBJ(obj)->targets.opponent != NULL) {
          FUN_0062c880((char *)obj, (i32)PIOBJ(obj)->targets.opponent, 8);
        } else if (PIOBJ(obj)->targets.part != NULL) {
          FUN_0062c880((char *)obj, (i32)PIOBJ(obj)->targets.part, 10);
        }
        PIOBJ(obj)->f98c -= FRAMETIME;
        start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                              PIOBJ(obj)->s9d0, 0);
        frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->packet,
                            PIOBJ(obj)->s9d0, 1, 0);
        if ((start > 1.0f && frame != NULL && *frame >= start) ||
            PIOBJ(obj)->f98c <= 0.0f) {
          FUN_005f3160(obj, (PLAYERITEM_s *)PIOBJ(obj)->grapple);
          PLAYERITEM_s *item = ((PLAYERITEM_s *)PIOBJ(obj)->grapple);
          if (item->flags25 & 1) {
            if (item->type->index < 0x40) {
              PIOBJ(obj)->ub48 |= (u64)1 << item->type->index;
            }
            FUN_005f3b10((u8 *)obj, (u8 *)item, 0);
          } else {
            PlayerItems_RemoveItem(obj, (PLAYERITEM_s *)item, 0);
          }
          PIOBJ(obj)->grapple = NULL;
          if (PIOBJ(obj)->f98c <= 0.0f) {
            PIOBJ(obj)->f98c = 0.0f;
            PIOBJ(obj)->b9d9 = 0xff;
            PIOBJ(obj)->context_id = -1;
          }
        }
      } else {
        PIOBJ(obj)->context_id = -1;
      }
    } else if (PIOBJ(obj)->b9d9 == 7) {
      if (PIOBJ(obj)->grapple != NULL && (((PLAYERITEM_s *)PIOBJ(obj)->grapple)->flags & 1)) {
        ((PLAYERITEM_s *)PIOBJ(obj)->grapple)->flags |= 2;
      }
      PIOBJ(obj)->f98c -= FRAMETIME;
      start = AnimListFrame((CHARACTERMODEL_s *)PIOBJ(obj)->model,
                            PIOBJ(obj)->s9d0, 0);
      frame = AnimPlaying((ANIMPACKET_s *)PIOBJ(obj)->packet,
                          PIOBJ(obj)->s9d0, 1, 0);
      if ((start > 1.0f && frame != NULL && *frame >= start) ||
          PIOBJ(obj)->f98c <= 0.0f) {
        if (PIOBJ(obj)->grapple != NULL &&
            (((PLAYERITEM_s *)PIOBJ(obj)->grapple)->flags & 1) &&
            PIOBJ(obj)->plug != NULL) {
          PIPlug *plug = PIOBJ(obj)->plug;
          if (!(plug->b8b & 0x10)) {
            PIItemId id = ((PLAYERITEM_s *)PIOBJ(obj)->grapple)->id;
            FUN_005a7d20((ViewA_005a7d20 *)plug, (GameObject_s *)obj);
            FUN_005edec0((PIItemId *)&id);
            PlayerItems_RemoveItem(obj, (PLAYERITEM_s *)PIOBJ(obj)->grapple, 0);
          }
          PIOBJ(obj)->grapple = NULL;
        }
        if (PIOBJ(obj)->f98c <= 0.0f) {
          PIOBJ(obj)->context_id = -1;
        }
      }
    }
  } else {
    if (PIOBJ(obj)->ground_flags != 0 && ObjLandReady((GameObject_s *)obj)) {
      if (attack_pressed) {
        attack = 1;
      } else if (use_pressed) {
        use = 1;
      }
    }
    if (mode == 0) {
      if ((PIOBJ(obj)->b1fc & 0x80) && PIOBJ(obj)->ground_flags != 0 &&
          ObjLandReady((GameObject_s *)obj)) {
        if (IsUnk0062bf50Clear((Unk0062bf50 *)obj, 0xe)) {
          plug_flags = GetUnk5f1810((GameObject_s *)obj);
          if ((u16)plug_flags) {
            PIPlug *plug = (PIPlug *)Plug_FindNearest(
                (Unk66e8b0List *)*(void **)&WORLD->plug_sys,
                &PIOBJ(obj)->v80, &dist, 1, plug_flags, 0);
            if (plug != NULL && dist < plug->radius * plug->radius) {
              FUN_0062c880((char *)obj, (i32)plug, 0xe);
            }
          }
        }
        if (use) {
          Unk0062c160Target *target = FUN_0062c160((GameObject_s *)obj);
          if (target != NULL) {
            PIPlug *plug = (PIPlug *)Plug_FindNearest(
                (Unk66e8b0List *)*(void **)&WORLD->plug_sys,
                &PIOBJ(obj)->v80, &dist, 1, plug_flags,
                (Unk66e8b0Ent *)target);
            if (plug != NULL && dist < plug->radius * plug->radius) {
              for (PLAYERITEM_s *item = (PLAYERITEM_s *)NuListGetHead(&PIOBJ(obj)->list);
                   item != NULL; item = (PLAYERITEM_s *)NuListGetNext(
                                     &PIOBJ(obj)->list, &item->link)) {
                if (plug->plug_flags &
                    PlayerItems_CombineFlags((Unk5edb70A *)item->type,
                                             (PIItemId *)&item->id)) {
                  if (Unk_005f3f00((u8 *)obj, (u8 *)item, 1, 1)) {
                    PIOBJ(obj)->context_id = (*(u8 *)&g_unk00960550);
                    PIOBJ(obj)->b9d9 = 6;
                    PIOBJ(obj)->grapple = item;
                    PIOBJ(obj)->plug = plug;
                    PIOBJ(obj)->s9d0 = g_unk00961aac;
                    PIOBJ(obj)->move_angle =
                        NuAtan2D(plug->pos.x - PIOBJ(obj)->position.x,
                                 plug->pos.z - PIOBJ(obj)->position.z);
                    f32 length = AnimDuration(PIOBJ(obj)->type15b0,
                                              PIOBJ(obj)->s9d0, 0.0f, 0.0f, 1);
                    PIOBJ(obj)->f98c = length;
                    if (length <= 0.0f) {
                      PIOBJ(obj)->f98c = 0.5f;
                    }
                    use = 0;
                    attack = 0;
                  }
                  break;
                }
              }
            }
          }
        }
      }
      if (use || attack) {
        PLAYERITEM_s *item;
        if (attack &&
            (PlayerItems_GetAllCarriedItemFlags(obj) & 0x100000000ull) &&
            ((PlayerItems_GetField64((char *)obj) & 0x100000000ull) ||
             !(PlayerItems_GetAllCarriedItemFlags(obj) & 1))) {
          item = (PLAYERITEM_s *)Unk_005f40d0((u8 *)obj, 0x100000000ull, 0, 1, 0);
          if (item != NULL && FUN_004c56e0((char *)obj)) {
            item->flags |= 2;
            return;
          }
        }
        if (PlayerItems_GetAllCarriedItemFlags(obj) & 4) {
          PITargets targets;
          SelectOpponent(obj, g_unk00962170, g_unk00962174, 1,
                         PIOBJ(obj)->use_action == 5, (CONTEXTOPPONENT_s *)&targets,
                         3);
          item = NULL;
          if (targets.opponent != NULL || targets.blowup != NULL) {
            item = (PLAYERITEM_s *)Unk_005f40d0((u8 *)obj, 4, 0, 1, 0);
          } else if (attack) {
            if ((PlayerItems_GetField64((char *)obj) & 4) &&
                !(PlayerItems_GetAllCarriedItemFlags(obj) & 0x8000001)) {
              item = (PLAYERITEM_s *)Unk_005f40d0((u8 *)obj, 4, 0, 1, 1);
            } else if (PlayerItems_GetAllCarriedItemFlags(obj) & 0x80) {
              item = (PLAYERITEM_s *)Unk_005f40d0((u8 *)obj, 4, 0, 1, 1);
            }
          }
          if (item != NULL) {
            PIOBJ(obj)->targets = targets;
            PIOBJ(obj)->b9d9 = 3;
            PIOBJ(obj)->grapple = item;
            if (item->type != NULL && item->type->swing_anim != 0xffff &&
                PIOBJ(obj)->model->model_data_b[(i16)item->type->swing_anim] != NULL) {
              PIOBJ(obj)->s9d0 = item->type->swing_anim;
            } else {
              // The original assigns it twice.
              PIOBJ(obj)->s9d0 = LEGOACT_SUPERCARRY_BASH;
              PIOBJ(obj)->s9d0 = LEGOACT_SUPERCARRY_BASH;
            }
            PIOBJ(obj)->flags9e4 &= ~0x40;
            f32 length = AnimDuration(PIOBJ(obj)->type15b0, PIOBJ(obj)->s9d0,
                                      0.0f, 0.0f, 1);
            PIOBJ(obj)->f98c = length;
            if (length <= 0.0f) {
              PIOBJ(obj)->f98c = 0.5f;
            }
            PIOBJ(obj)->context_id = (*(u8 *)&g_unk00960550);
            item->flags |= 2;
            use = 0;
          }
        }
      }
    } else if (mode == 1) {
      i32 need;
      u64 carried = PIOBJ(obj)->carried_item_flags;
      if (PIOBJ(obj)->b1fc & 0x80) {
        need = 2;
      } else {
        need = 0x10000000;
      }
      if ((carried & need) && PIOBJ(obj)->ground_flags != 0 &&
          ObjLandReady((GameObject_s *)obj)) {
        i32 kind = 0xb;
        WorldInfo_CurrentlyActive();
        FUN_005f1850((u8 *)obj, need);
        i32 target = (i32)PIOBJ(obj)->aim_target_b24;
        if (target != 0 && PIOBJ(obj)->aim_type == 1) {
          kind = 8;
        } else if (target != 0 && PIOBJ(obj)->aim_type == 2) {
          kind = 9;
        } else if (target != 0 && PIOBJ(obj)->aim_type == 3) {
          kind = 10;
        }
        if (kind == 0xb && (PlayerItems_GetField64((char *)obj) & 2)) {
          FUN_0062c880((char *)obj, (i32)1, 0xb);
        } else {
          FUN_0062c880((char *)obj, (i32)target, kind);
        }

        if (attack) {
          need |= 0x8000000;
        }
        if ((use || attack) && PIOBJ(obj)->glow.glow_object != NULL) {
          PLAYERITEM_s *item;
          GIZMOBLOWUP_s *blowup;
          if (PIOBJ(obj)->glow.glow_kind == 9 &&
              (blowup = (GIZMOBLOWUP_s *)FUN_0062bff0((Unk0062bf60Obj *)obj)) !=
                  NULL) {
            if (blowup->type->b106 == -1) {
              item = (PLAYERITEM_s *)Unk_005f40d0((u8 *)obj, need, 0x100, 1, 1);
            } else if (blowup->ba4 & 0x42) {
              item =
                  (PLAYERITEM_s *)Unk_005f40d0((u8 *)obj, need | 0x800000, 0, 1, 1);
            } else {
              item = (PLAYERITEM_s *)Unk_005f40d0((u8 *)obj, need | 0x100, 0, 1, 1);
            }
          } else if (PIOBJ(obj)->glow.glow_kind == 8 ||
                     PIOBJ(obj)->glow.glow_kind == 10) {
            item = (PLAYERITEM_s *)Unk_005f40d0((u8 *)obj, need, 0, 1, 1);
          } else if (PIOBJ(obj)->glow.glow_kind == 11 &&
                     (!(PIOBJ(obj)->p54_54____->p24->f148 & 0x200) ||
                      (PIOBJ(obj)->flags1418 & 0x400000) || attack ||
                      (PlayerItems_GetField64((char *)obj) & 2))) {
            item = (PLAYERITEM_s *)Unk_005f40d0((u8 *)obj, need, 0, 1, 1);
          } else {
            return;
          }
          if (item != NULL &&
              !(item->type->index < 0x40 &&
                (((u64)1 << item->type->index) & PIOBJ(obj)->ub48))) {
            PIOBJ(obj)->context_id = (*(u8 *)&g_unk00960550);
            PIOBJ(obj)->flags9e4 &= ~0x20000;
            PIOBJ(obj)->b9d9 = 2;
            PIOBJ(obj)->grapple = item;
            if (item->type != NULL && item->type->throw_anim != 0xffff &&
                PIOBJ(obj)->model->model_data_b[(i16)item->type->throw_anim] != NULL) {
              PIOBJ(obj)->s9d0 = item->type->throw_anim;
            } else {
              PIOBJ(obj)->s9d0 = g_unk00961ad8;
            }
            f32 length = AnimDuration(PIOBJ(obj)->type15b0, PIOBJ(obj)->s9d0,
                                      0.0f, 0.0f, 1);
            PIOBJ(obj)->f98c = length;
            if (length <= 0.0f) {
              PIOBJ(obj)->f98c = 0.5f;
            }
            memset(&PIOBJ(obj)->targets, 0, sizeof(PIOBJ(obj)->targets));
            if (PIOBJ(obj)->glow.glow_object != NULL) {
              if (PIOBJ(obj)->glow.glow_kind == 8 &&
                  (g_unk00aca00c == NULL ||
                   !g_unk00aca00c(obj, PIOBJ(obj)->glow.glow_object))) {
                PIOBJ(obj)->targets.opponent =
                    (GameObject_s *)PIOBJ(obj)->glow.glow_object;
              } else if (PIOBJ(obj)->glow.glow_kind == 9) {
                PIOBJ(obj)->targets.blowup = (GIZMOBLOWUP_s *)PIOBJ(obj)->glow.glow_object;
              } else if (PIOBJ(obj)->glow.glow_kind == 10) {
                PIOBJ(obj)->targets.part = PIOBJ(obj)->glow.glow_object;
              }
            }
          }
        }
      }
    }
  }
  if (mode == 0) {
    if ((PIOBJ(obj)->b1fc & 0x80) && PIOBJ(obj)->ground_flags != 0 &&
        ObjLandReady((GameObject_s *)obj)) {
      if (IsUnk0062bf50Clear((Unk0062bf50 *)obj, 0xd)) {
        u8 *part = FUN_005f2270((u8 *)obj, NULL);
        if (part != NULL) {
          FUN_0062c880((char *)obj, (i32)part, 0xd);
        }
      }
      if (use) {
        u8 *part = (u8 *)FUN_0062c0f0((Unk0062bf60Obj *)obj);
        if (part != NULL) {
          part = FUN_005f2270((u8 *)obj, part);
          if (part != NULL) {
            FUN_005f5350(obj, NULL, (Unk5f5350TgtB *)part);
          }
        }
      }
    }
  } else if (mode == 2 && PIOBJ(obj)->context_id != *(i32 *)(u8 *)&g_unk00960550 &&
             (!(PIOBJ(obj)->p54_54____->p24->f148 & 0x200) ||
              (PIOBJ(obj)->flags1418 & 0x400000))) {
    FUN_0062c880((char *)obj, (i32)1, 0x21);
    if (Unk_0062c5b0((char *)obj) && use && (PIOBJ(obj)->b1fc & 0x80)) {
      PLAYERITEM_s *held = NULL;
      PLAYERITEM_s *stowed = NULL;
      for (PLAYERITEM_s *item = (PLAYERITEM_s *)NuListGetHead(&PIOBJ(obj)->list);
           item != NULL;
           item = (PLAYERITEM_s *)NuListGetNext(&PIOBJ(obj)->list, &item->link)) {
        if (item->b26 == 2) {
          if (held == NULL ||
              ((held->type->flags & 1) && !(item->type->flags & 1))) {
            held = item;
          }
        } else if (item->b26 == 0 && !(item->type->flags & 1)) {
          if (stowed == NULL || ((stowed->flags25 & 1) && (item->flags25 & 1))) {
            stowed = item;
          }
        }
      }
      i32 standing = PIOBJ(obj)->f_112c_->stick > 0.0f ? 0 : 1;
      if (held != NULL) {
        Unk_005f3ca0(obj, (PLAYERITEM_s *)held, standing, 0);
      } else if (stowed != NULL) {
        Unk_005f3f00((u8 *)obj, (u8 *)stowed, 1, standing);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00635020
u32 GizmoPickups_TotalScore(void *world) {
  Unk_WorldInfo5220 *system = ((WORLDINFO_s *)world)->p5220;
  Unk_WorldInfo5220Entry *pickup = system->list;
  u32 score = 0;
  if (pickup != 0) {
    for (i32 i = 0; i < system->count; ++i, ++pickup)
      score += GizmoPickupSys->types[pickup->type_index].score;
  }
  return score;
}

// FUNCTION: LEGOBATMAN 0x00635070
i32 GizmoPickup_NumberOfType(WORLDINFO_s *world, i32 type_index,
                             char type_code) {
  Unk_WorldInfo5220 *runtime = world->p5220;
  Unk_WorldInfo5220Entry *pickup = runtime->list;
  i32 count = 0;
  if (type_code == 0 && type_index == -1)
    return 0;
  for (i32 index = 0; index < runtime->count; ++index, ++pickup) {
    if (type_code != 0) {
      if (pickup->type_code == type_code)
        count++;
    } else if (pickup->type_index == type_index) {
      count++;
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x006350d0
Unk_WorldInfo5220Entry *GizmoPickup_FindByName(WORLDINFO_s *world, char *name) {
  if (world != 0 && name != 0) {
    Unk_WorldInfo5220Entry *pickup = world->p5220->list;
    if (pickup != 0) {
      for (i32 index = 0; index < world->p5220->count; ++index, ++pickup) {
        if (NuStrICmp(pickup->name, name) == 0)
          return pickup;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00635130
void GizmoPickup_TurnOnPickup(Unk_WorldInfo5220Entry *pickup, i32 on) {
  if (pickup != 0) {
    if (on != 0) {
      pickup->enabled = 1;
      pickup->visible = 1;
      pickup->activated = 1;
    } else {
      pickup->enabled = 0;
      pickup->visible = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00635150
i32 GizmoPickup_BeenTurnedOn(Unk_WorldInfo5220Entry *pickup) {
  return pickup != 0 ? pickup->activated : 0;
}

// FUNCTION: LEGOBATMAN 0x00635170
void GizmoPickups_PostLoad(void *a, void *b) {}

struct Pk635180Ent {
  char pad0[8];
  f32 x;
  f32 y;
  f32 z;
  char pad14[4];
  u16 flags;
  char pad1a[0xb];
  u8 player;
  char pad26[6];
};
struct Pk635180Set {
  Pk635180Ent *ents;
  i32 pad4;
  i32 count;
};
struct Pk635180Area {
  char pad0[0x5220];
  Pk635180Set *set;
};

extern f32 AreaPickupScale;

// FUNCTION: LEGOBATMAN 0x00635180
Pk635180Ent *GizmoPickup_InBox(Pk635180Area *area, i32 player, f32 *centre,
                               f32 *half) {
  Pk635180Set *set = area->set;
  Pk635180Ent *e = set->ents;
  if (e == 0) {
    return 0;
  }
  GIZMOPICKUPTYPE_s *t = &((GIZMOPICKUPSYS_s *)GizmoPickupSys)->types[player];
  if (t->disabled == 0) {
    f32 r = t->f34 * AreaPickupScale;
    nuvec_s min;
    nuvec_s max;
    min.x = centre[0] - r;
    max.x = half[0] + r;
    min.y = centre[1] - r;
    max.y = half[1] + r;
    min.z = centre[2] - r;
    max.z = half[2] + r;
    for (i32 i = 0; i < set->count; i++, e++) {
      if (e->player == player && (e->flags & 2) && (e->flags & 4) &&
          !(e->flags & 8) &&
          !(e->x < min.x || e->x > max.x || e->z < min.z || e->z > max.z ||
            e->y < min.y || e->y > max.y)) {
        return e;
      }
    }
  }
  return 0;
}


// GLOBAL: LEGOBATMAN 0x009652e0
extern f32 g_unk009652e0;
// GLOBAL: LEGOBATMAN 0x009652cc
extern f32 AreaPickupScale;
// GLOBAL: LEGOBATMAN 0x00acd9c0
i32 (*g_unk00acd9c0)(GameObject_s *, f32 *);
// GLOBAL: LEGOBATMAN 0x00aca574
extern i32 VehicleArea;
unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
i32 SphereSphereOverlapScaleY(nuvec_s *position_a, float radius_a,
                              float scale_a, nuvec_s *position_b,
                              float radius_b, float scale_b);

// FUNCTION: LEGOBATMAN 0x006352d0
static Unk_WorldInfo5220Entry *
GizmoPickups_CollideList(GameObject_s *obj, Unk_WorldInfo5220Entry *pickups,
                         i32 count) {
  if (pickups == 0)
    return 0;
  i32 collide_2d = (obj->character_data->model_flags & 0x2000) != 0 && VehicleArea != 0;
  f32 collide_scale = 1.0f;
  if (g_unk00acd9c0 != 0)
    collide_2d = g_unk00acd9c0(obj, &collide_scale);
  i32 magnet = Cheats_CheckFlags(0x8000) != 0 || obj->f1278 > 0.0f;
  f32 normal = AreaPickupScale;
  f32 scaled = normal;
  if (magnet != 0)
    scaled = g_unk009652e0 * normal;
  scaled *= collide_scale;
  if (collide_2d != 0 && VehicleArea != 0)
    scaled += scaled;
  Unk_WorldInfo5220Entry *p = pickups;
  for (i32 i = 0; i < count; i++, p++) {
    GIZMOPICKUPTYPE_s *type = &GizmoPickupSys->types[p->type_index];
    if ((type->flags & 0x10) || !(p->state & 1) || (p->state & 8) ||
        !(p->state & 2) || (!(p->state & 0x10) && !(p->b15 & 4)))
      continue;
    if ((p->state & 0x40) && GizmoPickupSys->type_c != -1)
      type = &GizmoPickupSys->types[GizmoPickupSys->type_c];
    else if ((p->state & 0x100) && GizmoPickupSys->type_e != -1)
      type = &GizmoPickupSys->types[GizmoPickupSys->type_e];
    if (type->disabled != 0)
      continue;
    if (p->b15 & 4)
      return p;
    f32 radius_y;
    f32 radius_x;
    if (type->score > 0) {
      radius_x = type->f34 * scaled;
      if (magnet != 0)
        radius_y = type->f38 * scaled;
      else
        radius_y = type->f18 * scaled;
    } else {
      radius_x = type->f34 * normal;
      if (magnet != 0)
        radius_y = type->f38 * normal;
      else
        radius_y = type->f18 * normal;
    }
    nuvec_s *pos = &p->position;
    if (obj->collision_min.x > pos->x + radius_x || obj->collision_max.x < pos->x - radius_x ||
        obj->collision_min.z > pos->z + radius_x || obj->collision_max.z < pos->z - radius_x)
      continue;
    i32 flat = collide_2d;
    if (flat != 0 && (type->flags & 0x80))
      flat = 0;
    if (flat == 0) {
      if (obj->collision_min.y > pos->y + radius_y || obj->collision_max.y < pos->y - radius_y)
        continue;
      if (flat == 0 && obj->f1158 == 0) {
        if (SphereSphereOverlapScaleY(pos, radius_x, radius_y, &obj->v80,
                                      obj->collision_radius, obj->height))
          return p;
        continue;
      }
    }
    f32 dx = pos->x - obj->v80.x;
    f32 dz = pos->z - obj->v80.z;
    radius_x += obj->radius;
    f32 radius = radius_x;
    if (!(dx * dx + dz * dz >= radius * radius))
      return p;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00635620
Unk_WorldInfo5220Entry *GizmoPickups_Collide(WORLDINFO_s *world,
                                             GameObject_s *object, i32 unused) {
  if (world == 0 || (object->flags1f8 & 0x40000) != 0)
    return 0;
  i32 temporary;
  Unk_WorldInfo5220Entry *pickup = GizmoPickups_CollideList(
      (GameObject_s *)object, world->p5220->temp_list, 64);
  if (pickup != 0) {
    temporary = 1;
  } else {
    temporary = 0;
    pickup = GizmoPickups_CollideList((GameObject_s *)object, world->p5220->list,
                                      world->p5220->count);
  }
  if (pickup != 0) {
    Techno_FindOperator(object, 0, &object);
    pickup->state |= 8;
    if (temporary != 0)
      pickup->state &= 0xfffe;
    i32 type_index = (pickup->state & 0x40) && GizmoPickupSys->type_c != -1
                         ? GizmoPickupSys->type_c
                     : (pickup->state & 0x100) && GizmoPickupSys->type_e != -1
                         ? GizmoPickupSys->type_e
                         : pickup->type_index;
    // The collection sound name is at +0x08 of the type.
    if (GizmoPickupSys->types[type_index].collect_sfx != 0)
      PlaySfx(GizmoPickupSys->types[type_index].collect_sfx, &pickup->position);
    Pk635620Fn fn =
        *(Pk635620Fn *)&(&GizmoPickupSys->types[type_index])->collect;
    if (fn != 0)
      fn(world, pickup, type_index, object, 0);
    if ((GizmoPickupSys->types[type_index].flags & 0x40) &&
        GizmoPickupSys->types[type_index].score == 0)
      g_unk00aca430++;
    return pickup;
  }
  return 0;
}

struct MiniKitMsg {
  char *text;
  char text_buffer[0x90];
  nuvec_s position;
  char pad_a0[0x54];
  u8 red;
  u8 green;
  u8 blue;
  u8 alpha;
  char pad_f8[7];
  u8 parameter_fb;
  u8 parameter_fc;
};
extern char *g_unk00a957fc;
extern char *g_unk00a95800;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
i32 FUN_0073c990(f64 v);
// FUNCTION: LEGOBATMAN 0x00635760
void GameMsg_Draw_MiniKitDetector(MiniKitMsg *message, nuvec_s *position,
                                  f32 scale) {
  f32 excess = 1e9f;
  nuvec_s screen = *position;
  i32 clipped = 0;
  f32 y;
  f32 distance;
  i32 alpha;
  if (message->parameter_fb != 0) {
    NuVecNeg(&screen, &screen);
    clipped = 1;
    screen.x = screen.x < 0.0f ? -0.825f : 0.825f;
    screen.y = screen.y < 0.0f ? -0.825f : 0.825f;
  }
  if (screen.x >= 0.825f) {
    excess = screen.x - 0.825f;
    screen.x = 0.825f;
    clipped = 1;
    NuStrCpy(message->text_buffer, ">");
  } else if (screen.x <= -0.825f) {
    excess = -0.825f - screen.x;
    screen.x = -0.825f;
    clipped = 1;
    NuStrCpy(message->text_buffer, "<");
  }
  if (screen.y >= 0.825f) {
    y = screen.y - 0.825f;
    screen.y = 0.825f;
    if (clipped == 0 || (excess != 1.0e9 && y > excess)) {
      clipped = 1;
      NuStrCpy(message->text_buffer, ((const char *)g_unk00a957fc) != NULL
                                         ? ((const char *)g_unk00a957fc)
                                         : "?");
    }
  } else if (screen.y <= -0.825f) {
    y = -0.825f - screen.y;
    screen.y = -0.825f;
    if (clipped == 0 || (excess != 1.0e9 && y > excess)) {
      clipped = 1;
      NuStrCpy(message->text_buffer, ((const char *)g_unk00a95800) != NULL
                                         ? ((const char *)g_unk00a95800)
                                         : "?");
    }
  }
  distance =
      NuVecDist(&message->position, &((GAMECAMERA_s *)GameCam)->position, NULL);
  distance = distance / (f32)((WORLDINFO_s *)WorldInfo_CurrentlyActive())
                            ->current_level->reflect_range;
  if (distance > 1.0f) {
    distance = 1.0f;
  }
  if (distance < 0.25f) {
    alpha = 0x80;
  } else if (distance < 0.75f) {
    alpha = (i32)((1.0f - (distance - 0.25f) * 2.0f) * 64.0f + 64.0f);
  } else {
    alpha = 0x40;
  }
  if (clipped != 0) {
    message->red = 0xff;
    if (message->parameter_fb != 0) {
      message->blue = 0;
      message->green = 0;
    } else {
      message->blue = 0xff;
      message->green = 0xff;
    }
    message->parameter_fc = 0;
  } else {
    message->red = 0;
    message->green = 0xff;
    message->blue = 0;
    message->parameter_fc = 4;
  }
  message->alpha = (u8)alpha;
  Text3DEx(message->text != NULL ? message->text : message->text_buffer,
           screen.x, screen.y, screen.z, scale, scale, scale,
           message->parameter_fc, message->red, message->green, message->blue,
           alpha);
}

// FUNCTION: LEGOBATMAN 0x00635c80
void ResetCoinPacket(COINPACKET_s *packet) {
  if (packet != 0) {
    packet->scale = 1.0f;
    packet->double_score_timer = 0.0f;
    packet->active = 1;
  }
}


// FUNCTION: LEGOBATMAN 0x00635de0
i32 CoinsGoToMainTotal() {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  if (world->area != 0 && (world->area->flags & 0x40) != 0)
    return 1;
  if (SuperStory != 0)
    return 1;
  if (world->area != 0 && (world->area->flags & 0x100) != 0)
    return 1;
  if (world->current_level != 0 && (world->current_level->flags & 0x400) != 0)
    return 1;
  return 0;
}

struct Unk00635e30Obj {
  char pad0[0xe];
  u8 active;
  u8 padf;
};

void Text_MakeScore(u32 score, char *text);
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz,
              u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
static f32 NuSinApprox(i32 angle);
extern f32 g_unk00965308;
extern f32 g_unk0096530c;
extern f32 g_unk00965310;
extern f32 text3d_width;
i32 g_unk00965318[1] = {-1};
i32 g_unk0096531c = -1;
// GLOBAL: LEGOBATMAN 0x00965304
f32 HudCoinAdjustY = -0.006f;
// GLOBAL: LEGOBATMAN 0x009631d4
i32 g_unk009631d4 = -1;
// GLOBAL: LEGOBATMAN 0x00acd9c4
f32 g_unk00acd9c4[2];

// FUNCTION: LEGOBATMAN 0x00635e30
void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember_positions,
                    f32 icon_phase, i32 red, i32 green, i32 blue) {
  char text[32];
  f32 size;
  f32 x;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  Text_MakeScore((u32)total, text);
  size = g_unk00965308 * scale;
  Text3DEx(text, 0.0f, y + HudCoinAdjustY, 1.0f, size, size, size, 0, red,
           green, blue, (u8)(i32)((f64)icon_phase * 128.0));
  i32 angle = (i32)((f64)icon_phase * 16384.0);
  size = g_unk0096530c * scale * NuSinApprox(angle);
  if ((*(Unk00635e30Obj **)&world->lev_objs)[(*(i32 *)&g_unk00965318)]
          .active != 0) {
    x = (f32)(-((f64)text3d_width * 0.5) - (f64)(g_unk00965310 * scale));
    if (remember_positions != 0) {
      g_unk00acd9c4[0] = x;
    }
    DrawPanel3DObject(x, y, 1.0f, size, size, size, 0, 0, 0,
                      (nuhspecial_s *)&(*(Unk00635e30Obj **)&world->lev_objs)[(*(i32 *)&g_unk00965318)],
                      0, 1.0f);
  }
  i32 object = g_unk0096531c;
  if ((*(Unk00635e30Obj **)&world->lev_objs)[object].active != 0) {
    x = (f32)((f64)(g_unk00965310 * scale) + (f64)text3d_width * 0.5);
    if (remember_positions != 0) {
      g_unk00acd9c4[1] = x;
    } else {
      object = g_unk009631d4;
    }
    DrawPanel3DObject(
        x, y, 1.0f, size, size, size, 0, 0, 0,
        (nuhspecial_s *)&(*(Unk00635e30Obj **)&world->lev_objs)[object],
        0, 1.0f);
  }
}

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "minikitworld.h"
#include "../batman/apicharsys_s.h"
#include "supercounter.h"
#include "apiobject_unk_types.h"
#include <stddef.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005ed9b0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x005ed9d0
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x005eda10
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005edab0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x005edac0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x005edae0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct CHARPLATFORM_s {
  nuhspecial_s special; // 0x00
  i16 object_id;        // 0x0c
  i16 platform_id;      // 0x0e
  GameObject_s *object; // 0x10
};

struct CHARPLATFORMSYS_s {
  nugscn_s *scene; // 0x00
  i32 platform_count;
  CHARPLATFORM_s platforms[1];
};

i32 Arcade_GetMode(u32 *flags);

struct Unk00636080Obj {
  char pad0[0x30];
  nuvec_s pos;
  char pad3c[0x13e - 0x3c];
  u16 s13e;
};

struct Unk00636060Msg {
  u8 unk_00[0x88];
  f32 x; // 0x88
  u8 unk_8c[0x101 - 0x8c];
  i8 index; // 0x101
};

// name is a pairing hint (Mac order): verify
// FUNCTION: LEGOBATMAN 0x00636060
void GameMsg_DrawAdjustNewPos_CoinToTotal(Unk00636060Msg *msg) {
  msg->x = g_unk00acd9c4[msg->index];
}

// FUNCTION: LEGOBATMAN 0x00636080
void PartUpdate_Heart(Unk00636080Obj *o) {
  nuvec_s pos = o->pos;
  o->s13e = (u16)(i32)((f64)o->s13e + FRAMETIME * 16384.0);
  NuMtxSetRotationY((numtx_s *)o, o->s13e);
  NuMtxTranslate((numtx_s *)o, &pos);
}

extern u32 g_unkab0880;
extern i32 g_unk00aca57c;
i32 g_unkacd9cc;
i32 FUN_0048da20(char *world, i32 *o1, i32 *o2, i32 *o3, i32 *o4, i32 *o5,
                 i32 *o6, i32 *o7);

struct Cfg00636110 {
  char pad0[0x7c];
  u32 f7c;
  char pad1[0xb4 - 0x80];
  u32 fb4;
};
struct Obj00636110 {
  char pad0[0x130];
  Cfg00636110 *cfg;
};

// FUNCTION: LEGOBATMAN 0x00636110
void SetBonusCoinTarget(Obj00636110 *w) {
  u32 v;
  if ((w->cfg != 0 && (v = w->cfg->fb4) > 0) || (v = ((u32)g_unkacd9cc)) != 0) {
    g_unkab0880 = v;
    return;
  }
  i32 t;
  v = FUN_0048da20((char *)w, &t, 0, 0, 0, 0, 0, 0);
  g_unkab0880 = v;
  if (((u32)g_unk00aca57c) != 0 && w->cfg != 0 &&
      (w->cfg->f7c & 0x40000) != 0) {
    v = (u32)t;
    g_unkab0880 = v;
  }
  if (v > 1000000) {
    g_unkab0880 = 1000000;
  }
  if (netclient != 0) {
    g_unkab0880 = 1000000;
  }
}

// FUNCTION: LEGOBATMAN 0x006361a0
i32 CanDrawCoins(u32 arg) {
  void *p = *(void **)(arg + 0x130);
  if ((p == 0 || (*(u32 *)((u8 *)p + 0x7c) & 0x140) == 0) && SuperStory == 0 &&
      ChallengeMode == 0 && (MISSIONDATA_s *)Mission_Active(0) == 0 &&
      Arcade_GetMode(&arg) != 0) {
    return 0;
  }
  return 1;
}

struct PlatEnt3c {
  char pad0[0x18];
  char name2[0x10];
  char name[8];
  void *g30;
  void *g34;
  u32 f38;
};
struct PlatSys3c {
  PlatEnt3c *items;
  i32 count;
};
struct PlatWorld {
  char pad0[0x2b0c];
  void *gizmo_sys;
  char pad2b10[0x51c8 - 0x2b10];
  PlatSys3c *sys;
};
extern i32 pickup_gizmotype_id;

struct MiniKitScene {
  char pad0[0x54];
  void **anim_data;
};
struct MiniKit {
  nuhspecial_s special;
  nuinstanim_s *inst_anim;
  void *anim_data;
  f32 end_frame;
  char special_name[16];
  char pickup_name[8];
  void *at_gizmo;
  void *pickup;
  u32 flags;
};
struct MiniKitSys {
  MiniKit *items;
  i32 count;
};

// FUNCTION: LEGOBATMAN 0x00636200
void SpecialMiniKits_Configure(MiniKitWorld *world, char *config) {
  MiniKit *cursor;
  MiniKitSys temporary;
  NUFPAR *parser;
  world->minikits = NULL;
  if (world->scn140 == NULL) {
    return;
  }
  parser = NuFParCreateMem("specialminikits", config, 0xffff);
  if (parser == NULL) {
    return;
  }
  world->buf = (world->buf + 3U) & ~3U;
  memset(&temporary, 0, sizeof(temporary));
  temporary.items = (MiniKit *)world->buf;
  cursor = temporary.items;
  while (NuFParGetLine(parser) != 0 && NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "specialminikit") != 0) {
      continue;
    }
    memset(cursor, 0, sizeof(*cursor));
    cursor->flags |= 1;
    while (NuFParGetWord(parser) != 0) {
      if (NuStrICmp(parser->word_buf, "pickup") == 0) {
        if (NuFParGetWord(parser) != 0 &&
            NuStrLen(parser->word_buf) < (i32)sizeof(cursor->pickup_name)) {
          NuStrCpy(cursor->pickup_name, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "at_object") == 0) {
        if (NuFParGetWord(parser) != 0) {
          NuSpecialFind((nugscn_s *)world->scn140,
                        (nuhspecial_s *)&cursor->special, parser->word_buf, 1);
          cursor->flags &= ~0x20;
        }
      } else if (NuStrICmp(parser->word_buf, "at_gizmo") == 0) {
        if (NuFParGetWord(parser) != 0 &&
            NuStrLen(parser->word_buf) < (i32)sizeof(cursor->special_name)) {
          NuStrCpy(cursor->special_name, parser->word_buf);
          cursor->flags |= 0x20;
        }
      } else if (NuStrICmp(parser->word_buf, "draw_at_start") == 0) {
        cursor->flags = (cursor->flags & ~1U) | 2;
      } else if (NuStrICmp(parser->word_buf, "draw_while_animating") == 0) {
        cursor->flags = (cursor->flags & ~1U) | 4;
      } else if (NuStrICmp(parser->word_buf, "draw_at_end") == 0) {
        cursor->flags = (cursor->flags & ~1U) | 8;
      } else if (NuStrICmp(parser->word_buf, "orientate") == 0) {
        cursor->flags |= 0x10;
      }
    }
    if (cursor->pickup_name[0] == '\0') {
      continue;
    }
    if ((cursor->flags & 0x20) == 0 &&
        NuSpecialExistsFn((nuhspecial_s *)&cursor->special) != 0) {
    } else if ((cursor->flags & 0x20) == 0 || cursor->special_name[0] == '\0') {
      continue;
    }
    if (NuSpecialExistsFn((nuhspecial_s *)&cursor->special) != 0) {
      cursor->inst_anim = (nuinstanim_s *)NuSpecialGetInstAnim(
          (nuhspecial_s *)&cursor->special);
      if (cursor->inst_anim != NULL) {
        cursor->anim_data =
            cursor->special.scene_0_->anim_data[cursor->inst_anim->anim_ix];
        cursor->end_frame = NuAnimEndFrameOld(cursor->anim_data);
      }
    }
    ++temporary.count;
    ++cursor;
  }
  NuFParDestroy((NuPadUnk006dd5b0 *)parser);
  if (temporary.count <= 0) {
    return;
  }
  world->buf = (u32)cursor;
  world->minikits = (MiniKitSys *)world->buf;
  *world->minikits = temporary;
  world->buf = (world->buf + sizeof(MiniKitSys) + 3U) & ~3U;
}

// FUNCTION: LEGOBATMAN 0x00636520
void FUN_00636520(PlatWorld *world) {
  if (world->sys != NULL && ((u8 *)GizmoPickupSys)[0xb] != 0xff) {
    PlatEnt3c *e = world->sys->items;
    for (i32 i = 0; i < world->sys->count; i++, e++) {
      e->g34 = GizmoFindByName((GIZMOSYS_s *)world->gizmo_sys,
                               pickup_gizmotype_id, e->name);
      if (e->f38 & 0x20) {
        e->g30 = GizmoFindByName((GIZMOSYS_s *)world->gizmo_sys, -1, e->name2);
      }
    }
  }
}

struct Unk636930Item {
  char name[8];
  nuvec_s position; // 0x08
  char pad14[4];
  u16 flags; // 0x18
  char pad1a[0x25 - 0x1a];
  u8 type_index; // 0x25
  u16 rotation;  // 0x26
  f32 timer;     // 0x28
};
struct Unk636930Gizmo {
  u8 *object;
  u8 pad4[2];
  u8 type_id; // 0x06
};
struct WORLDINFO_s;
struct SUPERCOUNTER;
struct SC_WORLD2;
struct SC_PICKUP {
  char pad0[4];
  Unk636930Gizmo *position_gizmo;
};
struct SUPERCOUNTER;
struct MISSIONSYS_s;
extern MISSIONSYS_s *MissionSys;
// GLOBAL: LEGOBATMAN 0x009c5828
extern i32 MiniCutCam;
// GLOBAL: LEGOBATMAN 0x00967a14
extern i32 turret_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00960a3c
extern i32 buildit_gizmotype_id;
i32 Missions_PickupsOff(MISSIONSYS_s *ms);
void SuperCounters_ResetProcessed(WORLDINFO_s *o);
void MiniKitDetector(nuvec_s *position);

struct GIZMOSYS_s;
struct GIZMO_s;
i32 GizmoGetVisibility(GIZMOSYS_s *sys, GIZMO_s *gizmo);

// FUNCTION: LEGOBATMAN 0x006365a0
void SpecialMiniKits_Draw(MiniKitWorld *world) {
  MiniKit *item;
  nuvec_s scale;
  nuvec_s *position;
  numtx_s matrix;
  scale.x = AreaPickupScale;
  scale.y = AreaPickupScale;
  scale.z = AreaPickupScale;
  if (world->minikits == NULL || GizmoPickupSys->type_b == -1 ||
      ((u8 *)&GizmoPickupSys->types[GizmoPickupSys->type_b])[0xf] != 0) {
    return;
  }
  u16 spin =
      (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 4.0f) * 0.25 * 65536.0);
  u16 tilt = (u16)(i32)((f64)NuSinApprox(spin * 2) * 1820.0);
  item = world->minikits->items;
  for (i32 index = 0; index < world->minikits->count; ++index, ++item) {
    if ((item->flags & 0x20) != 0) {
      if (item->at_gizmo == NULL) {
        continue;
      }
      if (GizmoGetVisibility(world->f_2b0c,
                             (GIZMO_s *)item->at_gizmo) == 0) {
        continue;
      }
      position = (nuvec_s *)GizmoGetPos(world->f_2b0c,
                                        (GIZMO_s *)item->at_gizmo);
      if (position == NULL) {
        continue;
      }
      NuMtxSetScale(&matrix, &scale);
      NuMtxTranslate(&matrix, position);
    } else {
      if (NuSpecialGetVisibilityFn((nuhspecial_s *)&item->special) == 0) {
        continue;
      }
      if ((item->flags & 1) == 0 && item->inst_anim != NULL &&
          item->anim_data != NULL) {
        u8 *animation = (u8 *)item->inst_anim;
        if (!(((item->flags & 2) != 0 && (animation[0x50] & 8) == 0 &&
               ((nuinstanim_s *)animation)->ltime <= 1.0f) ||
              ((item->flags & 8) != 0 && (animation[0x50] & 8) == 0 &&
               ((nuinstanim_s *)animation)->ltime >= item->end_frame) ||
              ((item->flags & 4) != 0 && (animation[0x50] & 1) != 0))) {
          continue;
        }
      }
      position = NuSpecialGetDrawPos((nuhspecial_s *)&item->special);
      matrix = *NuSpecialGetDrawMtx((nuhspecial_s *)&item->special);
      NuVecNorm((nuvec_s *)&matrix, (nuvec_s *)&matrix);
      NuVecNorm((nuvec_s *)((f32 *)&matrix + 4),
                (nuvec_s *)((f32 *)&matrix + 4));
      NuVecNorm((nuvec_s *)((f32 *)&matrix + 8),
                (nuvec_s *)((f32 *)&matrix + 8));
      NuMtxPreScale(&matrix, &scale);
    }
    if (item->pickup == NULL) {
      continue;
    }
    u8 *pickup = *(u8 **)item->pickup;
    GIZMOPICKUPTYPE_s *type;
    if ((pickup[0x18] & 0x40) != 0 && GizmoPickupSys->type_c != -1) {
      type = &GizmoPickupSys->types[GizmoPickupSys->type_c];
    } else {
      type = &GizmoPickupSys->types[pickup[0x25]];
    }
    if (type == NULL) {
      continue;
    }
    if ((item->flags & 0x10) == 0) {
      NuMtxSetScale(&matrix, &scale);
      NuMtxRotateY(&matrix, spin);
      NuMtxRotateX(&matrix, tilt);
      NuMtxTranslate(&matrix, position);
    }
    NuSpecialDrawAt((nuhspecial_s *)(world->f_2b04 +
                                     type->model_id * 0x10),
                    &matrix);
  }
}

struct nuvec_s;
extern nuvec_s v010;

// FUNCTION: LEGOBATMAN 0x00636890
void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e) {
  if (b != 0) {
    AddPickups(type, 0, b, 0, pos, &v010, 5.0f, d, 1.0f, 2000000.0f, 0, e, 0);
  } else {
    AddPickups(type, ReleaseHearts(), 0, 0, pos, &v010, 5.0f, d, 1.0f,
               2000000.0f, 0, e, 0);
  }
}


// FUNCTION: LEGOBATMAN 0x00636930
static void FUN_00636930(WORLDINFO_s *world, Unk636930Item *pickup, i32 count,
                         i32 play_nearby) {
  i32 detectors;
  i32 index;
  i32 eligible;
  i32 complete;
  f32 nearest_distance;
  nuvec_s *nearest;
  GIZMOPICKUPTYPE_s *type;
  SUPERCOUNTER *counter;
  SC_PICKUP *counter_pickup;
  Unk636930Gizmo *gizmo;
  i32 effect_flags;
  nuvec_s position;
  f32 distance;
  f32 timer;
  if (pickup == NULL || Missions_PickupsOff(MissionSys)) {
    return;
  }
  nearest_distance = 10000.0f;
  nearest = NULL;
  detectors = 0;
  if (play_nearby && g_unk00a97d6c.FadeSysFade == 0.0f &&
      NuFmod(GameTimer.time_elapsed_mod_seconds, 0.2f) < (f64)0.1f) {
    if (Cheats_CheckFlags(0x200)) {
      detectors = 1;
    }
    if (Cheats_CheckFlags(0x40000)) {
      detectors |= 2;
    }
  }
  SuperCounters_ResetProcessed((WORLDINFO_s *)world);
  for (index = 0; index < count; ++index, ++pickup) {
    if (!(pickup->flags & 1)) {
      continue;
    }
    pickup->rotation += FRAMETIME * 16384.0;
    pickup->flags |= 0x20;
    if ((pickup->flags & 0x40) && GizmoPickupSys->type_c != -1) {
      type = &GizmoPickupSys->types[GizmoPickupSys->type_c];
    } else if ((pickup->flags & 0x100) && GizmoPickupSys->type_e != -1) {
      type = &GizmoPickupSys->types[GizmoPickupSys->type_e];
    } else {
      type = &GizmoPickupSys->types[pickup->type_index];
    }
    if (!(pickup->flags & 8) && ((GIZMOPICKUPTYPE_s *)type)->disabled == 0) {
      effect_flags = type->flags;
      if (effect_flags & 0x2c) {
        eligible = 1;
        counter = SuperCounter_FindFromNameAndLevel(
            pickup->name, (SC_WORLD2 *)world, &counter_pickup);
        if (counter != NULL) {
          complete = 0;
          if ((!(pickup->flags & 2) || !(pickup->flags & 4)) &&
              !(((SUPERCOUNTER *)counter)->processed_flags & 1) &&
              counter_pickup->position_gizmo != NULL) {
            gizmo = counter_pickup->position_gizmo;
            if (gizmo->type_id == turret_gizmotype_id) {
              if (gizmo->object[0x13a] & 0x20) {
                complete = 1;
              }
            } else if (gizmo->type_id == blowup_gizmotype_id) {
              if (gizmo->object[0xa0] & 1) {
                complete = 1;
              }
            } else if (gizmo->type_id == buildit_gizmotype_id) {
              if (gizmo->object[0x71] == 2) {
                complete = 1;
              }
            }
          }
          if (complete ||
              SuperCounter_AnyCollected((SUPERCOUNTER *)counter,
                                        (WORLDINFO_s *)world) ||
              ((((SUPERCOUNTER *)counter)->processed_flags & 1) &&
               (((SUPERCOUNTER *)counter)->processed_flags & 2))) {
            eligible = 0;
          }
          ((SUPERCOUNTER *)counter)->processed_flags |= 2;
        }
        if (eligible) {
          if (((detectors & 1) && (effect_flags & 4)) ||
              ((detectors & 2) && (effect_flags & 8))) {
            position.x = pickup->position.x;
            position.y = pickup->position.y + 0.2f;
            position.z = pickup->position.z;
            MiniKitDetector(&position);
          }
          if (play_nearby) {
            distance = NuVecDistSqr(
                &pickup->position,
                &((GAMECAMERA_s *)GameCam)->position, NULL);
            if (distance < nearest_distance) {
              nearest_distance = distance;
              nearest = &pickup->position;
            }
          }
        }
      }
    }
    if (pickup->timer > 0.0f) {
      if (pickup->timer <= 2.0f) {
        if (pickup->timer <= 0.0f) {
          pickup->flags &= ~2;
        } else if (((u32)GameTimer.update_count) % 6 >= 3) {
          pickup->flags &= ~0x20;
        }
      }
      if (MiniCutCam != 2) {
        timer = pickup->timer - FRAMETIME;
        pickup->timer = timer;
        if (timer < 0.0f) {
          pickup->flags &= ~1;
        }
      }
    }
    if (((GIZMOPICKUPTYPE_s *)type)->disabled == 0 && !(pickup->flags & 8) &&
        (pickup->flags & 2) && (pickup->flags & 4) &&
        ((GIZMOPICKUPTYPE_s *)type)->update_fn != NULL) {
      ((GIZMOPICKUPTYPE_s *)type)->update_fn(world, pickup);
    }
  }
  if (nearest != NULL) {
    f32 volume = 1.0f - NuFsqrt(nearest_distance) / 10.0;
    if (volume < 0.1f) {
      volume = 0.1f;
    }
    GameAudio_PlaySfxAndSetVolume(0x37, nearest, volume);
  }
}

// FUNCTION: LEGOBATMAN 0x00636d00
void GizmoPickups_Update(WORLDINFO_s *o, void *, f32) {
  if (o != 0) {
    FUN_00636930(o, (Unk636930Item *)o->p5220->a, o->p5220->count, 1);
    FUN_00636930(o, (Unk636930Item *)o->p5220->b, 0x40, 0);
  }
}

// from saga legoapi/characters/core/charplatforms.cpp
// FUNCTION: LEGOBATMAN 0x00638f90
void CharPlatforms_Configure(WORLDINFO_s *world, char *config) {
  world->char_platform_sys = NULL;
  if (world->scn140 == NULL)
    return;

  NUFPAR *parser = NuFParCreateMem("CharPlatforms", config, 0xffff);
  if (parser == NULL)
    return;

  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  CHARPLATFORMSYS_s *system = (CHARPLATFORMSYS_s *)world->buf104.void_ptr;
  world->char_platform_sys = system;
  system->scene = world->scn140;
  world->char_platform_sys->platform_count = 0;

  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0)
      break;
    if (NuStrICmp(parser->word_buf, "char_platform") != 0 ||
        NuFParGetWord(parser) == 0)
      continue;

    system = world->char_platform_sys;
    CHARPLATFORM_s *platform = &system->platforms[system->platform_count];
    platform->object_id = CharIDFromName(parser->word_buf);
    if (platform->object_id == -1 || NuFParGetWord(parser) == 0)
      continue;
    if (NuSpecialFind(world->scn140, &platform->special, parser->word_buf, 1) ==
        0)
      continue;

    platform->platform_id = -1;
    platform->object = NULL;
    world->char_platform_sys->platform_count++;
  }

  NuFParDestroy((NuPadUnk006dd5b0 *)parser);
  if (world->char_platform_sys->platform_count > 0) {
    world->buf104.addr = (world->buf104.addr + sizeof(CHARPLATFORMSYS_s) +
                          (world->char_platform_sys->platform_count - 1) *
                              sizeof(CHARPLATFORM_s) +
                          3) &
                         ~3;
  } else {
    world->char_platform_sys = NULL;
  }
}

struct CharPlatformEntry {
  u8 pad00[2];
  i16 plat_id;
  GameObject_s *object;
  u8 pad08[0x0c];
};

struct CharPlatformSys {
  u8 pad00[4];
  i32 count;
  u8 pad08[0x0c];
  CharPlatformEntry entries[1];
};

struct Unk639100Entry {
  char pad0[0xc];
  i16 id;
  i16 plat;
  GameObject_s *object;
};
struct Unk639100Sys {
  char pad0[4];
  i32 count;
  Unk639100Entry entries[1];
};
extern i32 HIGHGAMEOBJECT;
struct GameObject_s;
extern GameObject_s *Obj;

// FUNCTION: LEGOBATMAN 0x00639100
void FUN_00639100(Unk639100Sys *sys) {
  if (sys != 0) {
    GameObject_s *o = ((GameObject_s *)Obj);
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
      if ((o->flags1fc & 1) != 0) {
        o->platform_id = -1;
      }
    }
    i32 i = 0;
    if (i < sys->count) {
      Unk639100Entry *e = sys->entries;
      do {
        NuSpecialSetVisibility(e, 0);
        e->plat = (i16)FindPlatInst(NuSpecialGetInstanceix((nuhspecial_s *)e));
        e->object = 0;
        if (e->plat != -1) {
          GameObject_s *g = FindGameObject(e->id, 0, 0, 0, 1);
          if (g != 0) {
            g->platform_id = e->plat;
            e->object = g;
          }
        }
        i++;
        e++;
      } while (i < sys->count);
    }
  }
}


// FUNCTION: LEGOBATMAN 0x006391b0
void FUN_006391b0(Unk639100Sys *sys) {
  if (sys == 0) {
    return;
  }
  for (i32 i = 0; i < sys->count; i++) {
    Unk639100Entry *e = &sys->entries[i];
    if (e->id == -1) {
      continue;
    }
    i32 vis = 0;
    GameObject_s *o = (GameObject_s *)((GameObject_s *)Obj);
    for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
      if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) && o->b257 == 0 &&
          o->platform_id == e->plat) {
        numtx_s *m = NuSpecialGetDrawMtx((nuhspecial_s *)e);
        if (m != 0) {
          f32 *src;
          if ((o->flags1310 & 0x20) &&
              *(char *)(o->character_data->game_24 + 0x222) != -1 &&
              *(i32 *)(o->f50 +
                       *(char *)(o->character_data->game_24 + 0x222) * 4 +
                       0x14) != 0) {
            src = (f32 *)((char *)o + 0xb98 +
                          *(char *)(o->character_data->game_24 + 0x222) * 64);
          } else {
            src = o->mtx_b8;
          }
          *m = *(numtx_s *)src;
          f32 t = GameTimer.time_elapsed + GameTimer.time_elapsed;
          if (t < 1.0f) {
            m->m31 = m->m31 - (1.0f - t);
          }
          NuSpecialUpdate((nuhspecial_s *)e);
        }
        vis = 1;
        break;
      }
    }
    NuSpecialSetVisibility(e, vis);
  }
}

// FUNCTION: LEGOBATMAN 0x006392e0
GameObject_s *CharPlatform_FindObjFromPlatID(CharPlatformSys *sys,
                                             i32 plat_id) {
  if (sys == 0) {
    return 0;
  }
  for (i32 i = 0; i < sys->count; i++) {
    if (sys->entries[i].object != 0 && sys->entries[i].plat_id == plat_id) {
      return sys->entries[i].object;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006394f0
i32 FaceOpponent(GameObject_s *object, nuvec_s *position) {
  if (position == 0) {
    GameObject_s *target = object->force_target;
    if (target != 0) {
      if (!(target->flags1fc & 1) || !(target->flags1fc & 0x1000)) {
        return 0;
      }
      if (target->b257 != 0) {
        return 0;
      }
      position = &target->position;
    } else {
      if (object->blowup_target == 0) {
        return 0;
      }
      position = &object->blowup_target->mid_position;
    }
  }
  if (position != 0) {
    object->facing_angle = NuAtan2D(position->x - object->position.x,
                                    position->z - object->position.z);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00639670
void SetWeaponOut(GameObject_s *object) {
  if (g_unk00962144 == 0) {
    char context = object->b9db;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->b9db = -1;
    }
    object->weapon_scale = 1.0f;
    object->flags130c |= 0x80000;
    object->weapon_scale_state = 0;
  }
}

i32 GameAudio_GetPlrSfxBits(void *object_ptr);

// GLOBAL: LEGOBATMAN 0x00ace08c
i32 WeaponInOut_NoAIJediSfx;

static __forceinline void FastWeaponOutSfx(GameObject_s *object) {
  if (object->weapon_scale_state == 1)
    return;
  i32 current_animation = CurrentAnim(&object->anim_packet);
  if (current_animation != -1) {
    if (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation] !=
            0 &&
        (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation]
             ->flags4 &
         0x100000) != 0)
      return;
  }
  u32 model_flags = object->p54->model_flags;
  if ((model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x53, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
    }
  } else if ((model_flags & 0x80) != 0) {
    GameAudio_PlaySfx(0x5b, &object->v80, 0, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x006396c0
void FastWeaponOut(GameObject_s *object, i32 force_sound) {
  if (g_unk00962144 == 0) {
    char context = object->b9db;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->b9db = -1;
    }
    if (force_sound != 0 && object->weapon_scale == 0.0f)
      FastWeaponOutSfx(object);
    object->weapon_scale_rate = 5.0f;
    object->weapon_scale_state = 1;
  }
}

i32 (*Fighting_WeaponOutActionFn)(GameObject_s *);
extern "C" float NuAnimEndFrame(void *animation_data);
// FUNCTION: LEGOBATMAN 0x006397b0

void SlowWeaponOut(GameObject_s *object) {
  i32 action;
  f32 end;
  f32 start;
  f32 finish;
  if (g_unk00962144 == 0) {
    if (LEGOCONTEXT_WEAPONOUT != -1 && Fighting_WeaponOutActionFn != NULL) {
      action = Fighting_WeaponOutActionFn(object);
      if (action != -1 && ((void **)object->p50->p0c)[action] != NULL) {
        end = NuAnimEndFrame(((void **)object->p50->p0c)[action]);
        start = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 0);
        if (start < 1.0f) {
          start = 1.0f;
        }
        if (start >= 1.0f && start < end) {
          finish = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 1);
          if (finish > end) {
            finish = end;
          }
          if (finish > start) {
            object->b9db = (i8)LEGOCONTEXT_WEAPONOUT;
            object->s9d0 = (i16)action;
            object->f98c =
                AnimDuration(object->type15b0, (i16)action, 0.0f, 0.0f, 1);
            object->weapon_scale = 0.0f;
            return;
          }
        }
      }
    }
    FastWeaponOut(object, 1);
  }
}

static __forceinline f32 DecTimer(f32 *p) {
  *p -= FRAMETIME;
  return *p;
}
// FUNCTION: LEGOBATMAN 0x00639900
void WeaponOutCode(GameObject_s *object) {
  f32 start;
  f32 end;
  f32 *time;
  if (g_unk00962144 != 0 || LEGOCONTEXT_WEAPONOUT == -1 ||
      object->b9db != LEGOCONTEXT_WEAPONOUT) {
    return;
  }
  if (object->p112c->f28 > 0.0f &&
      (*((u8 *)object->p54->p24 + 0x147) & 1) == 0) {
    if (object->weapon_scale == 0.0f && object->weapon_scale_state != 1) {
      FastWeaponOut(object, 0);
    }
    object->b9db = -1;
    return;
  }
  if ((((u8 *)object)[0x39] && object->anim_packet.blend_animation_b != object->s9d0) ||
      (!((u8 *)object)[0x39] &&
       object->anim_packet.animation_index != object->s9d0)) {
    object->weapon_scale = 0.0f;
    return;
  }
  start = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
  object->f98c -= FRAMETIME;
  if (object->f98c <= 0.0f) {
    object->b9db = -1;
    if (object->weapon_scale != 0.0f) {
      return;
    }
  } else {
    if (object->weapon_scale != 0.0f || object->weapon_scale_state == 1 ||
        object->requested_anim != object->s9d0) {
      return;
    }
    time = ((u8 *)object)[0x39] ? &object->anim_packet.blend_target_time
                                : &object->anim_frame;
    if (!(*time >= start)) {
      return;
    }
  }
  end = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 1);
  object->weapon_scale_state = 1;
  object->weapon_scale_rate =
      1.0f / AnimDuration(object->type15b0, object->s9d0, start, end, 0);
  if ((object->p54->model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x53, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
    }
  } else {
    GameAudio_PlaySfx(0x5b, &object->v80, 0, 1);
  }
  ResetCharacterIdle((char *)object, 1, object->s162c);
}

// FUNCTION: LEGOBATMAN 0x00639b10
void KeepWeaponOut(GameObject_s *object) {
  if (g_unk00962144 == 0) {
    object->weapon_scale = 1.0f;
    object->flags130c |= 0x80000;
    object->weapon_scale_state = 0;
    object->flags140c |= 0x100;
  }
}

// FUNCTION: LEGOBATMAN 0x00639b50
void SetWeaponIn(GameObject_s *object) {
  if (g_unk00962144 == 0) {
    char context = object->b9db;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->b9db = -1;
    }
    object->weapon_scale = 0.0f;
    object->flags130c &= ~0x80000;
    object->weapon_scale_state = 0;
  }
}

static __forceinline void FastWeaponInSfx(GameObject_s *object) {
  if (object->weapon_scale_state == 2)
    return;
  i32 current_animation = CurrentAnim(&object->anim_packet);
  if (current_animation != -1) {
    if (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation] !=
            0 &&
        (((Unk_GameObject50_08_204 **)object->p50->p08)[current_animation]
             ->flags4 &
         0x200000) != 0)
      return;
  }
  u32 model_flags = object->p54->model_flags;
  if ((model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x52, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
    }
  } else if ((model_flags & 0x80) != 0) {
    GameAudio_PlaySfx(0x5a, &object->v80, 0, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00639ba0
void FastWeaponIn(GameObject_s *object, i32 force_sound) {
  if (g_unk00962144 == 0) {
    char context = object->b9db;
    if (context != -1 &&
        (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
      object->b9db = -1;
    }
    if (force_sound != 0 && object->weapon_scale == 1.0f)
      FastWeaponInSfx(object);
    object->weapon_scale_rate = 5.0f;
    object->weapon_scale_state = 2;
  }
}

// FUNCTION: LEGOBATMAN 0x005f3440
void PlayerItems_RemoveItem(GameObject_s *obj, PLAYERITEM_s *item, i32 drop) {
  if (obj != 0 && item != 0 && (item->flags & 1) != 0) {
    PLAYERITEMTYPE_s *type = item->type;
    if ((type->flags & 0x8000) != 0 && type->wf8 != -1 &&
        obj->sb54 != -1) {
      DeletePlatinst(obj->sb54);
      obj->sb54 = -1;
      *((u8 *)obj + 0xb57) = 0;
    }
    if (obj->pb20 == item)
      obj->pb20 = 0;
    if (drop != 0)
      PlayerItem_ReleaseBlowup((u32 *)&item->pos, drop);
    NuListRemove(&obj->list, &item->link);
    memset(item, 0, sizeof(*item));
    NuListAppend(&obj->freeItems, &item->link);
    FUN_005f13d0((GameObject_s *)obj);
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_playeritems_unk(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
}

extern i32 g_unk00960480;
extern i32 GAMEPAD_ACTION;
extern f32 FRAMETIME;

struct Unk0063a2f0Def {
  char pad0[0x13c];
  u32 flags;
};
struct Unk0063a2f0Inner {
  char pad0[0x24];
  Unk0063a2f0Def *def;
};
struct Unk0063a2f0Obj {
  char pad0[0x54];
  Unk0063a2f0Inner *inner;
  char pad58[0x9db - 0x58];
  i8 b9db;
  char pad9dc[3];
  u8 b9df;
};
extern i32 g_unk009604a8;

i32 GameAudio_GetPlrSfxBits(void *object_ptr);
struct Unk0063a2a0Obj {
  char pad0[0x80];
  nuvec_s v80;
  char pad8c[0x9a8 - 0x8c];
  void *p9a8;
};

struct APICHARSYS_s;
struct ACTIONINFO_s;
extern ACTIONINFO_s *g_unk00942cb0;

struct Obj0063a110 {
  char pad0[0x11d8];
  f32 f11d8;
  f32 f11dc;
  char pad1[0x130c - 0x11e0];
  u32 f130c;
  char pad2[0x131d - 0x1310];
  u8 f131d;
};

i32 (*Fighting_WeaponInActionFn)(GameObject_s *);

// FUNCTION: LEGOBATMAN 0x00639c90
void SlowWeaponIn(GameObject_s *object) {
  i32 action;
  f32 end;
  f32 start;
  f32 finish;
  if (g_unk00962144 == 0) {
    if (LEGOCONTEXT_WEAPONIN != -1) {
      action = -1;
      if (Fighting_WeaponInActionFn != NULL) {
        action = Fighting_WeaponInActionFn(object);
      }
      if (((void **)object->p50->p0c)[action] != NULL) {
        end = NuAnimEndFrame(((void **)object->p50->p0c)[action]);
        start = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 0);
        if (start < 1.0f) {
          start = 1.0f;
        }
        if (start >= 1.0f && start < end) {
          finish = AnimListFrame((CHARACTERMODEL_s *)object->p50, action, 1);
          if (finish > end) {
            finish = end;
          }
          if (finish > start) {
            object->b9db = (i8)LEGOCONTEXT_WEAPONIN;
            object->s9d0 = (i16)action;
            object->f98c =
                AnimDuration(object->type15b0, (i16)action, 0.0f, 0.0f, 1);
            object->weapon_scale = 1.0f;
            return;
          }
        }
      }
    }
    FastWeaponIn(object, 1);
  }
}

// FUNCTION: LEGOBATMAN 0x00639dd0
void WeaponInCode(GameObject_s *object) {
  f32 start;
  f32 left;
  f32 *time;
  if (g_unk00962144 != 0 || LEGOCONTEXT_WEAPONIN == -1 ||
      object->b9db != LEGOCONTEXT_WEAPONIN) {
    return;
  }
  if (object->p112c->f28 > 0.0f &&
      (*((u8 *)object->p54->p24 + 0x147) & 1) == 0) {
    if (object->weapon_scale == 1.0f && object->weapon_scale_state != 2) {
      FastWeaponIn(object, 0);
    }
    object->b9db = -1;
    return;
  }
  if ((((u8 *)object)[0x39] && object->anim_packet.blend_animation_b != object->s9d0) ||
      (!((u8 *)object)[0x39] &&
       object->anim_packet.animation_index != object->s9d0)) {
    object->weapon_scale = 1.0f;
    return;
  }
  start = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 0);
  left = object->f98c - FRAMETIME;
  object->f98c = left;
  if (left <= 0.0f) {
    object->b9db = -1;
    if (object->weapon_scale != 1.0f) {
      return;
    }
  } else {
    if (object->weapon_scale != 1.0f || object->weapon_scale_state == 2 ||
        object->requested_anim != object->s9d0) {
      return;
    }
    time = ((u8 *)object)[0x39] ? &object->anim_packet.blend_target_time
                                : &object->anim_frame;
    if (!(*time >= start)) {
      return;
    }
  }
  f32 end = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 1);
  object->weapon_scale_state = 2;
  object->weapon_scale_rate =
      1.0f / AnimDuration(object->type15b0, object->s9d0, start, end, 0);
  if ((object->p54->model_flags & 8) != 0) {
    if (object->b24c != -1 || WeaponInOut_NoAIJediSfx == 0) {
      GameAudio_PlaySfx(0x52, &object->v80, GameAudio_GetPlrSfxBits(object), 1);
    }
  } else {
    GameAudio_PlaySfx(0x5a, &object->v80, 0, 1);
  }
  ResetCharacterIdle((char *)object, 1, object->s162c);
}

// FUNCTION: LEGOBATMAN 0x0063a110
void FUN_0063a110(Obj0063a110 *o) {
  if (g_unk00962144 != 0) {
    return;
  }
  switch (o->f131d) {
  case 1:
    o->f11d8 = SeekLinearF(o->f11d8, 1.0f, o->f11dc * FRAMETIME);
    if (o->f11d8 >= 1.0f) {
      o->f130c |= 0x80000;
      o->f131d = 0;
    }
    break;
  case 2:
    o->f11d8 = SeekLinearF(o->f11d8, 0.0f, o->f11dc * FRAMETIME);
    if (o->f11d8 <= 0.0f) {
      o->f130c &= ~0x80000;
      o->f131d = 0;
    }
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00639fe0
void FUN_00639fe0(GameObject_s *object) {
  if (g_unk00962144 != 0) {
    return;
  }
  object->flags130c &= ~0x80000;
  object->weapon_scale = 0.0f;
  object->flags140c &= ~0x100;
  object->weapon_scale_state = 0;
}

// FUNCTION: LEGOBATMAN 0x0063a020
void FUN_0063a020(GameObject_s *object) {
  if (g_unk00962144 != 0) {
    return;
  }
  char context = object->b9db;
  if (context != -1 &&
      (context == LEGOCONTEXT_WEAPONOUT || context == LEGOCONTEXT_WEAPONIN)) {
    return;
  }
  i32 anim = CurrentAnim(&object->anim_packet);
  if (anim == -1) {
    return;
  }
  if (((Unk_GameObject50_08_204 **)object->p50->p08)[anim] == 0) {
    return;
  }
  u32 f = ((Unk_GameObject50_08_204 **)object->p50->p08)[anim]->flags4;
  if (f & 0x100000) {
    if (!(object->weapon_scale > 0.0f)) {
      return;
    }
    if (*((u8 *)object + 0x38) & 4) {
      if (*((u8 *)object + 0x39) != 0) {
        FastWeaponIn(object, 0);
        return;
      }
    } else if (object->weapon_scale_state == 2) {
      return;
    }
    SetWeaponIn(object);
  } else if (f & 0x200000) {
    if (!(object->weapon_scale < 1.0f)) {
      return;
    }
    if (*((u8 *)object + 0x38) & 4) {
      if (*((u8 *)object + 0x39) != 0) {
        FastWeaponOut(object, 0);
        return;
      }
    } else if (object->weapon_scale_state == 1) {
      return;
    }
    SetWeaponOut(object);
  }
}

// FUNCTION: LEGOBATMAN 0x0063a200
i32 NewBlockAction(GameObject_s *obj) {
  i32 list[3];
  i32 n = 0;
  i32 i;
  for (i = 0; n < 3 && i < ((APICHARSYS_s *)apicharsys)->model_id_capacity; i++) {
    if ((((ACTIONINFO_s *)g_unk00942cb0)[i].flags & 8) &&
        obj->model->tab[i] != 0) {
      list[n] = i;
      n++;
    }
  }
  if (n == 0)
    return 0;
  i32 v;
  if (n > 1) {
    do {
      v = list[qrand() / (0xffff / n + 1)];
    } while (v == obj->s12fc);
  } else {
    v = list[0];
  }
  obj->s12fc = (i16)v;
  obj->s9d0 = (i16)v;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0063a2a0
void FUN_0063a2a0(Unk0063a2a0Obj *obj) {
  if (obj->p9a8 != NULL && ObjBlocking((GameObject_s *)obj->p9a8) != 0) {
    GameAudio_PlaySfx(0x54, &obj->v80, GameAudio_GetPlrSfxBits(obj->p9a8), 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0063a2f0
i32 FUN_0063a2f0(Unk0063a2f0Obj *obj) {
  i32 id = obj->b9db;
  if ((((CHARCONTEXTINFO_s *)CInfo)[id].flags & 0x10000) != 0) {
    return 1;
  }
  if (g_unk0096049c != -1 && id == g_unk0096049c && obj->b9df == 3) {
    return 1;
  }
  if ((obj->inner->def->flags & 0x8000) && g_unk009604a8 != 0 &&
      id == g_unk009604a8) {
    return 1;
  }
  return 0;
}

struct Unk0063a360Obj {
  char pad0[0x50];
  void *model;           // 0x50
  Unk0063a2f0Inner *p54; // 0x54
  char pad58[2];
  u16 facing; // 0x5a
  char pad5c[0x80 - 0x5c];
  nuvec_s v80; // 0x80
  char pad8c[0xac - 0x8c];
  f32 radius; // 0xac
  char padb0[0x1dc - 0xb0];
  f32 bounds_radius; // 0x1dc
  char pad1e0[0x9a8 - 0x1e0];
  Unk0063a360Obj *force_target; // 0x9a8
  char *blowup;                 // 0x9ac
  char pad9b0[0x9d0 - 0x9b0];
  i16 s9d0; // 0x9d0
  char pad9d2[0x9db - 0x9d2];
  i8 b9db; // 0x9db
  char pad9dc[3];
  u8 b9df; // 0x9df
  char pad9e0[0x1440 - 0x9e0];
  f32 velocity_x; // 0x1440
  f32 f1444;
  f32 velocity_z; // 0x1448
};
extern i32 g_unk0096049c;
extern "C" f32 NuFsqrt(f32 f);

// FUNCTION: LEGOBATMAN 0x0063a360
i32 StepBackFromTarget(Unk0063a360Obj *object) {
  nuvec_s *target_position;
  char *blowup = object->blowup;
  f32 inner_distance;
  f32 outer_distance;
  f32 speed;
  f32 distance_squared;
  f32 blend;
  if (blowup != 0) {
    target_position = (nuvec_s *)(blowup + 0x58);
    if (g_unk009604a8 != -1 && object->b9db == g_unk009604a8) {
      inner_distance = object->radius * 1.75 + *(f32 *)(blowup + 0xb4);
      outer_distance = object->radius * 2.25 + *(f32 *)(blowup + 0xb4);
    } else if (g_unk0096049c != -1 && object->b9db == g_unk0096049c &&
               object->b9df == 3) {
      inner_distance = object->radius * 0.75 + *(f32 *)(blowup + 0xb4);
      outer_distance = object->radius * 2.25 + *(f32 *)(blowup + 0xb4);
    } else {
      inner_distance = object->radius * 0.75 + *(f32 *)(blowup + 0xb4);
      outer_distance = object->radius * 1.25 + *(f32 *)(blowup + 0xb4);
    }
  } else {
    if ((object->p54->def->flags & 0x8000) == 0 || object->force_target == 0) {
      return 0;
    }
    if ((g_unk009604a8 == -1 || object->b9db != g_unk009604a8) &&
        (g_unk0096049c == -1 || object->b9db != g_unk0096049c ||
         object->b9df != 3)) {
      return 0;
    }
    target_position = &object->force_target->v80;
    inner_distance =
        object->bounds_radius * 1.75 + object->force_target->bounds_radius;
    outer_distance =
        object->bounds_radius * 2.25 + object->force_target->bounds_radius;
  }
  if (target_position == 0) {
    return 0;
  }
  speed = AnimSpeedZ((CHARACTERMODEL_s *)object->model, object->s9d0);
  if (speed == 0.0f) {
    return 0;
  }
  distance_squared = NuVecXZDistSqr(&object->v80, target_position, 0);
  if (distance_squared >= outer_distance * outer_distance) {
    return 0;
  }
  if (inner_distance * inner_distance >= distance_squared) {
    blend = 1.0f;
  } else {
    blend = 1.0f - (NuFsqrt(distance_squared) - inner_distance) /
                       (outer_distance - inner_distance);
  }
  speed = (-speed - speed) * blend + speed;
  object->velocity_x = NuSinApprox(object->facing) * speed;
  object->velocity_z = speed * NuSinApprox(object->facing + 0x4000);
  return 1;
}

i32 Player_HasDoubleWeaponDamage(GameObject_s *object);

// FUNCTION: LEGOBATMAN 0x0063a5a0
void FUN_0063a5a0(GameObject_s *o, u8 v) {
  o->flags9e4 |= 0x40;
  o->b131e |= 5;
  o->b131f = v;
  if (*((u8 *)o + 0x1fc) & 0x80) {
    if (Player_HasDoubleWeaponDamage((GameObject_s *)o) != 0) {
      o->b131f += o->b131f;
    }
  }
  if (o->p9a8 != NULL && ObjBlocking((GameObject_s *)o->p9a8) != 0) {
    GameAudio_PlaySfx(0x54, &o->v80, GameAudio_GetPlrSfxBits(o->p9a8), 0);
  }
}

struct nuvec_s;
void FUN_005a0300(i32 sfx_id, char *obj, nuvec_s *position, i32 unused);
i32 (*g_unk00ace090)(char *);

// FUNCTION: LEGOBATMAN 0x0063a620
void FUN_0063a620(char *obj) {
  if (g_unk00ace090 != NULL) {
    if (g_unk00ace090(obj) == 2) {
      ((GameObject_s *)obj)->loc[27].m12 = 0.0f;
      ((GameObject_s *)obj)->character_context = 0xff;
    } else if (g_unk00960480 != -1 &&
               NewBlockAction((GameObject_s *)obj) != 0) {
      u8 c = (u8)g_unk00960480;
      ((GameObject_s *)obj)->f98c = 0.3f;
      ((GameObject_s *)obj)->character_context = c;
      FUN_005a0300(0, obj, NULL, 1);
    } else {
      ((GameObject_s *)obj)->character_context = 0xff;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063a690
void FUN_0063a690(GameObject_s *obj_) {
  char *obj = (char *)obj_;
  if (g_unk00960480 != -1 && ((GameObject_s *)obj)->context_id == g_unk00960480) {
    if (((GameObject_s *)obj)->f98c > 0.0f) {
      ((GameObject_s *)obj)->f98c = ((GameObject_s *)obj)->f98c - FRAMETIME;
    } else if ((*(u32 *)(*(char **)&((GameObject_s *)obj)->aux + 4) &
                ((u32)GAMEPAD_ACTION)) == 0) {
      ((GameObject_s *)obj)->context_id = -1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063a6f0
void FUN_0063a6f0(char *obj) {
  if (g_unk00960480 != -1 && *(i8 *)(obj + 0x9db) == g_unk00960480) {
    if (*(f32 *)(obj + 0x98c) > 0.0f) {
      *(f32 *)(obj + 0x98c) = *(f32 *)(obj + 0x98c) - FRAMETIME;
    } else if ((*(u32 *)(*(char **)(obj + 0x112c) + 4) &
                ((u32)GAMEPAD_ACTION)) == 0) {
      *(i8 *)(obj + 0x9db) = -1;
    }
  }
}

struct Unk63acd0Inner {
  char pad0[0x14e];
  u8 b14e;
};
struct Unk63acd0Link {
  char pad0[0x24];
  Unk63acd0Inner *p24;
};
struct Unk63acd0Obj {
  char pad0[0x50];
  Unk5e7600Obj *p50;
  Unk63acd0Link *p54;
};

struct Unk63a750Anim {
  u8 pad0[0xa];
  u8 locator;
};
struct Unk63a750Model {
  u8 pad0[8];
  Unk63a750Anim **anims;
};
struct Unk63a750CharData {
  u8 pad0[0xb0];
  f32 movement_speed; // 0xb0
  u8 padb4[0x13c - 0xb4];
  u32 flags13c;
  u8 pad140[0x148 - 0x140];
  u32 flags148;
  u8 pad14c[0x1b4 - 0x14c];
  u16 sfx;
};
struct Unk63a750Def {
  u8 pad0[4];
  u32 flags4;
  u8 pad8[0x24 - 8];
  Unk63a750CharData *data;
};

struct GameObject_s;
struct GameObject_s;
struct AiAlertObj;
i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent,
                          f32 gap);
void GameCam_HitJudder(void);
// GLOBAL: LEGOBATMAN 0x009604ac
extern i32 g_unk009604ac;
// GLOBAL: LEGOBATMAN 0x00ace0a0
i32 (*g_unk00ace0a0)(GameObject_s *, GameObject_s *);
// GLOBAL: LEGOBATMAN 0x00ace0a4
void (*g_unk00ace0a4)(GameObject_s *, nuvec_s *);
// GLOBAL: LEGOBATMAN 0x00ace0a8
void (*g_unk00ace0a8)(GameObject_s *, GameObject_s *);
// GLOBAL: LEGOBATMAN 0x00ace0ac
i32 g_unk00ace0ac;
// GLOBAL: LEGOBATMAN 0x00ace0b0
i32 g_unk00ace0b0;
// GLOBAL: LEGOBATMAN 0x009364b8
extern u16 g_unk009364b8;
// GLOBAL: LEGOBATMAN 0x00ac7454
extern i32 g_unk00ac7454;
// GLOBAL: LEGOBATMAN 0x0096561c
extern i32 g_unk0096561c;
// GLOBAL: LEGOBATMAN 0x00965620
extern f32 g_unk00965620;
// GLOBAL: LEGOBATMAN 0x00ab3994
u8 *g_unk00ab3994;

// FUNCTION: LEGOBATMAN 0x0063a750
nuvec_s *FUN_0063a750(GameObject_s *attacker, GameObject_s *target, f32 unused,
                      f32 gap) {
  nuvec_s *hit_position = NULL;
  i32 hit_flag = 0;
  attacker->flags9e4 |= 0x40;
  if ((attacker->flags1fc & 0x80) && g_unk009604ac != -1 &&
      attacker->context_id == g_unk009604ac &&
      attacker->model_50___->anims[attacker->s9d0] != NULL) {
    attacker->attack_locator =
        attacker->model_50___->anims[attacker->s9d0]->locator;
  }

  if (target != NULL) {
    if ((target->flags1fc & 1) && (target->flags1fc & 0x1000) && target->dead == 0 &&
        !(attacker->collision_max.y < target->collision_min.y) &&
        !(attacker->collision_min.y > target->collision_max.y)) {
      if (g_unk00960480 != -1 && target->context_id == g_unk00960480) {
        NewBlockAction((GameObject_s *)target);
        hit_position = &target->v80;
        if (g_unk00ace0a8 != NULL) {
          g_unk00ace0a8(attacker, target);
        }
      } else if ((target->flags1fc & 0x80) &&
                 ((g_unk009604ac != -1 && target->context_id == g_unk009604ac &&
                   !(attacker->def->flags4 & 0x40000000)) ||
                  (g_unk0096049c != -1 && target->context_id == g_unk0096049c &&
                   attacker->b9df == 3))) {
      } else if (ObjOpponentStillThere((GameObject_s *)attacker,
                                       (GameObject_s *)target, gap)) {
        i32 damage = 1;
        if (g_unk00ace0a0 != NULL) {
          damage = g_unk00ace0a0(attacker, target);
        }
        if (damage != -1 && Cheats_CheckFlags(0x800) != 0) {
          damage *= 2;
        }
        if (target->player_index == -1 &&
            (attacker->def->data->flags13c & 0x800000)) {
          damage = -1;
        }
        if (attacker->s15b0 == g_unk009364b8) {
          damage = 2;
        }
        if (!(((CHARCONTEXTINFO_s *)CInfo)[target->context_id].flags & 0x80)) {
          if (!ObjBlocking((GameObject_s *)target) &&
              !CannotKill((GameObject_s *)target)) {
            if (attacker->def->data->sfx != 0xffff) {
              GameAudio_PlaySfxById((i16)attacker->def->data->sfx,
                                    &target->v80, 0, 0);
              g_unk00ac7454 = 1;
            }
            ObjHitObj((GameObject_s *)attacker, (GameObject_s *)target, damage,
                      ObjHitObj_Flags((GameObject_s *)attacker) | 0x40, 0, 1);
          } else {
            HitRumble((GameObject_s *)attacker);
            HitRumble((GameObject_s *)target);
            if (!(((CHARCONTEXTINFO_s *)CInfo)[target->context_id].flags &
                  0x80000000)) {
              target->move_angle =
                  NuAtan2D(attacker->v80.x - target->v80.x,
                           attacker->v80.z - target->v80.z);
            }
          }
          hit_position = &target->v80;
        }
        if (!(target->flags1fc & 2)) {
          f32 impulse = target->def->data->movement_speed;
          if (attacker->scaled_radius > 1.0f) {
            impulse /= attacker->scaled_radius;
          }
          u16 angle = attacker->move_angle;
          if (attacker->flags9e4 & 0x80) {
            angle += 0x8000;
          }
          target->velocity.x += NuSinApprox(angle) * impulse;
          target->velocity.z += NuSinApprox(angle + 0x4000) * impulse;
        }
        if ((attacker->flags1fc & 0x80) && target->player_index == -1 &&
            !(target->f1534 > 0.0f) && !(target->flags1410 & 0x4000000) &&
            ((g_unk00ace0ac && (attacker->def->data->flags148 & 0x100000)) ||
             (g_unk00ace0b0 && (attacker->def->data->flags148 & 0x200000)))) {
          if (attacker->b9da < 0xff) {
            attacker->b9da++;
          }
          if (attacker->b9da > 1 || attacker->pb88_b88->locator > 1) {
            ScoreMultiplier_IncrementMultiplier((GameObject_s *)attacker, 1,
                                                g_unk0096561c, g_unk00965620);
          }
          hit_flag = 1;
          if (g_unk00ab3994 != NULL &&
              attacker->b9da > *g_unk00ab3994) {
            *g_unk00ab3994 = attacker->b9da;
          }
          ScoreMultiplier_DrawGameMessage((GameObject_s *)attacker,
                                          (GameObject_s *)target);
        }
      } else if (attacker->def->data->sfx != 0xffff) {
        GameAudio_PlaySfxById((i16)attacker->def->data->sfx,
                              &attacker->v80, 0, 0);
      }
    }
  } else {
    GIZMOBLOWUP_s *blowup = attacker->blowup;
    if (blowup != NULL && !(blowup->flags & 1) && (blowup->flags & 0x4000) &&
        (blowup->flags & 0x800000) && !(attacker->collision_max.y < blowup->bounds_min.y) &&
        !(attacker->collision_min.y > blowup->bounds_max.y)) {
      AlertSurroundingCreatures((AiAlertObj *)attacker, &attacker->v80, 1);
      hit_position = &attacker->blowup->mid_position;
      if (GizmoBlowupBlowup((GIZMOBLOWUP_s *)attacker->blowup, 1, 1, 1, NULL,
                            1)) {
        NewBuzzFrames(*attacker->f_112c__, 2, 0);
      }
      NewRumble(*attacker->f_112c__, 0.25f, 0);
    }
  }

  if (attacker->b9df == 1 && hit_flag == 0) {
    attacker->b9da = 0;
  }
  if (hit_position != NULL) {
    attacker->flags1310 |= 0x800;
    if (attacker->flags1fc & 0x80) {
      GameCam_HitJudder();
    }
  } else {
    attacker->flags1310 &= ~0x800;
  }
  if (g_unk00ace0a4 != NULL) {
    g_unk00ace0a4(attacker, hit_position);
  }
  return hit_position;
}

// FUNCTION: LEGOBATMAN 0x0063acd0
i32 FUN_0063acd0(Unk63acd0Obj *obj, i32 idx, Unk5e7600Ent *ents, i32 n,
                 i16 *out, i32 max) {
  if (idx != -1 && n > 0 && (ents[idx].mask & 0x10) &&
      obj->p50->flags[idx] != 0) {
    i32 *flags = obj->p50->flags;
    i32 j = (idx + 1) % n;
    for (i32 k = 0; k < n; k++) {
      if ((ents[j].mask & 0x10) && flags[j] != 0 && (obj->p54->p24->b14e & 1)) {
        *out = (i16)j;
        return 1;
      }
      j = (j + 1) % n;
    }
  }
  return CollectMatching(obj->p50, ents, n, 0x10, out, max);
}

// GLOBAL: LEGOBATMAN 0x009605b0
extern i32 g_9605b0;

// FUNCTION: LEGOBATMAN 0x0063ad70
void FUN_0063ad70(char *obj, char *target, i32 idx) {
  f32 local[3];
  f32 zero = 0.0f;
  i32 has = (*(i32 **)(*(char **)(obj + 0x50) + 0xc))[idx] != 0;
  if (target) {
    if (*(f32 *)(obj + 0x1270) > zero) {
      i32 g = g_9605b0;
      if (g != -1) {
        *(f32 *)(obj + 0x1270) = zero;
        *(u8 *)(obj + 0x9db) = (u8)g;
        if (has) {
          *(i16 *)(obj + 0x9d0) = (i16)idx;
        }
      }
      *(i16 *)(obj + 0x5a) =
          (i16)NuAtan2D(*(f32 *)(target + 0x58) - *(f32 *)(obj + 0x5c),
                        *(f32 *)(target + 0x60) - *(f32 *)(obj + 0x64));
      GizmoBlowUp_Hit((BoltObj_s *)obj, (nuvec_s *)local, 1,
                      *(f32 *)(obj + 0x1dc) * 2.0f, (nuvec_s *)(obj + 0x178),
                      (nuvec_s *)(obj + 0x184), 0, 4, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0063ae50
void Unk_0063ae50(void) {}
