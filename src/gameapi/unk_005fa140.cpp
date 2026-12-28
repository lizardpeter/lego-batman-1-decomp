// gameapi/unk_005fa140.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <stdlib.h>

#include "../batman/levels_unk_api.h"
#include "../nu2api/nucore/numem_unk_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "characters_unk_api.h"
#include "unk_005f8a40_api.h"
#include "area_unk.h"

// FUNCTION: LEGOBATMAN 0x005fa140
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005fa140(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

i16 g_unk009629c8 = 300;
i16 g_unk009629cc = 600;

iptr NuAToI(const char *s);
i32 Cheat_FindByName(char *name);
void Cheat_SetArea(i32 cheat, iptr area_id);

struct AREADATA_s;
extern AREADATA_s *ADataList;
extern i32 g_unk00aca598;
extern i32 g_unk00aca59c;
i32 InStory(void);

// FUNCTION: LEGOBATMAN 0x005fa160
i32 FUN_005fa160(i32 area) {
  if (area > -1) {
    if (g_unk00aca598 != 0 && !InStory()) {
      return 0;
    }
    if (g_unk00aca59c != 0 && (((AREADATA_s *)ADataList)[area].flags & 0x40)) {
      return 0;
    }
    if (((AREADATA_s *)ADataList)[area].flags & 0x400000) {
      return 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005fa1c0
AREADATA_s *Areas_ConfigureList(char *path, variptr_u *buffer,
                                variptr_u *buffer_end, i32 max_count,
                                i32 *count_out) {
  NUFPAR *parser;
  iptr index;
  i32 area_count;
  i32 in_area;
  AREADATA_s *area_base;
  AREADATA_s *area;

  parser = NuFParCreate(path);
  if (parser == 0) {
    Unk_005fa130(path);
    if (count_out != 0) {
      *count_out = 0;
    }
    return 0;
  }

  area_base = (AREADATA_s *)((*(u32 *)buffer + 3) & ~3u);
  *(AREADATA_s **)buffer = area_base;
  area = area_base;
  area_count = 0;
  in_area = 0;

  while (NuFParGetLine(parser) != 0) {
    NuFParGetWord(parser);
    if (parser->word_buf[0] == '\0') {
      continue;
    }

    if (in_area != 0) {
      if (NuStrICmp(parser->word_buf, "area_end") == 0) {
        in_area = 0;
        if (area->dir[0] != '\0' && area->file[0] != '\0' &&
            area->level_count > 0 && (area->flags & 0x20) == 0) {
          ++area_count;
          ++area;
        }
      } else if (NuStrICmp(parser->word_buf, "psp_only") == 0) {
      } else if (NuStrICmp(parser->word_buf, "dir") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x40) {
          NuStrCpy(area->dir, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "file") == 0) {
        if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < 0x20) {
          NuStrCpy(area->file, parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "level") == 0) {
        if (area->level_count >= 12 || NuFParGetWord(parser) == 0) {
          continue;
        }
        Level_FindByName(parser->word_buf, &index);
        if (index != -1) {
          i32 slot;

          for (slot = 0; slot < area->level_count; ++slot) {
            if (area->levels[slot] == index) {
              break;
            }
          }
          if (slot == area->level_count) {
            area->levels[area->level_count] = (i16)index;
            ++area->level_count;
          }
        }
      } else if (NuStrICmp(parser->word_buf, "single_buffer") == 0) {
        area->flags |= 8;
      } else if (NuStrICmp(parser->word_buf, "minikit") == 0) {
        area->flags |= 0x10;
        if (NuFParGetWord(parser) != 0) {
          area->minikit_id = (i16)CharIDFromName(parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "boss") == 0) {
        if (NuFParGetWord(parser) != 0) {
          area->boss_id = (i16)CharIDFromName(parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "test_area") == 0) {
        area->flags |= 0x20;
      } else if (NuStrICmp(parser->word_buf, "hub_area") == 0) {
        area->flags |= 0x40;
      } else if (NuStrICmp(parser->word_buf, "override_things_scene") == 0) {
        area->flags |= 0x400;
      } else if (NuStrICmp(parser->word_buf, "vehicle_area") == 0 ||
                 NuStrICmp(parser->word_buf, "driving_vehicle_area") == 0) {
        area->flags = (area->flags & 0xffe7ffff) | 1;
      } else if (NuStrICmp(parser->word_buf, "flying_vehicle_area") == 0) {
        area->flags = (area->flags & 0xffefffff) | 0x80001;
      } else if (NuStrICmp(parser->word_buf, "floating_vehicle_area") == 0) {
        area->flags = (area->flags & 0xfff7ffff) | 0x100001;
      } else if (NuStrICmp(parser->word_buf, "ending_area") == 0) {
        area->flags |= 2;
      } else if (NuStrICmp(parser->word_buf, "bonus_area") == 0) {
        area->flags |= 4;
      } else if (NuStrICmp(parser->word_buf, "super_bonus_area") == 0) {
        area->flags |= 0x104;
      } else if (NuStrICmp(parser->word_buf, "nocharactercollision") == 0 ||
                 NuStrICmp(parser->word_buf, "nocharactercollisions") == 0 ||
                 NuStrICmp(parser->word_buf, "no_character_collision") == 0 ||
                 NuStrICmp(parser->word_buf, "no_character_collisions") == 0) {
        area->flags |= 0x80;
      } else if (NuStrICmp(parser->word_buf, "nopickupgravity") == 0 ||
                 NuStrICmp(parser->word_buf, "no_pickup_gravity") == 0) {
        area->flags |= 0x200;
      } else if (NuStrICmp(parser->word_buf, "no_gold_brick") == 0) {
        area->flags |= 0x800;
      } else if (NuStrICmp(parser->word_buf, "no_completion_points") == 0) {
        area->flags |= 0x2000;
      } else if (NuStrICmp(parser->word_buf, "never_add_coins") == 0) {
        area->flags |= 0x40000;
      } else if (NuStrICmp(parser->word_buf, "no_freeplay") == 0) {
        area->flags |= 0x1000;
      } else if (NuStrICmp(parser->word_buf, "hero_area") == 0 ||
                 NuStrICmp(parser->word_buf, "hero") == 0) {
        area->flags |= 0x4000;
      } else if (NuStrICmp(parser->word_buf, "villain_area") == 0 ||
                 NuStrICmp(parser->word_buf, "villain") == 0) {
        area->flags |= 0x8000;
      } else if (NuStrICmp(parser->word_buf, "pickups_to_panel") == 0) {
        area->flags |= 0x200000;
      } else if (NuStrICmp(parser->word_buf, "enable_characterbuffergrow") ==
                 0) {
        area->flags |= 0x10000;
      } else if (NuStrICmp(parser->word_buf, "disable_characterbuffershrink") ==
                 0) {
        area->flags &= 0xfffdffff;
      } else if (NuStrICmp(parser->word_buf, "super_character_buffer") == 0) {
        area->flags |= 0x400000;
      } else if (NuStrICmp(parser->word_buf, "no_hubexit_cutscene") == 0) {
        area->flags |= 0x800000;
      } else if (NuStrICmp(parser->word_buf, "coin_total") == 0) {
        area->coin_total = abs(NuFParGetInt(parser));
        if (area->coin_total > 0xee6b2800) {
          area->coin_total = 0xee6b2800;
        }
      } else if (NuStrICmp(parser->word_buf, "name_id") == 0 ||
                 NuStrICmp(parser->word_buf, "name") == 0) {
        area->s78 = (i16)NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "text_id") == 0 ||
                 NuStrICmp(parser->word_buf, "text") == 0) {
        area->first_line = (i16)NuFParGetInt(parser);
        if (NuFParGetWord(parser) != 0) {
          area->line_count = (u8)abs(NuAToI(parser->word_buf));
        }
      } else if (NuStrICmp(parser->word_buf, "timetrial_time") == 0) {
        area->challenge_trial_time = (u16)NuFParGetInt(parser);
      } else if (NuStrICmp(parser->word_buf, "redbrick_cheat") == 0 ||
                 NuStrICmp(parser->word_buf, "redbrick_extra") == 0) {
        if (NuFParGetWord(parser) != 0) {
          area->cheat = (i8)Cheat_FindByName(parser->word_buf);
        }
      } else if (NuStrICmp(parser->word_buf, "minikits_required") == 0) {
        area->req7a = (u8)abs(NuFParGetInt(parser));
      } else if (NuStrICmp(parser->word_buf, "change_mass") == 0 ||
                 NuStrICmp(parser->word_buf, "mass") == 0) {
        area->object_scale = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "icon_scale") == 0) {
        area->icon_scale = NuFParGetFloat(parser);
      }
      continue;
    }

    if (NuStrICmp(parser->word_buf, "area_start") == 0 &&
        area_count < max_count) {
      in_area = 1;
      area->dir[0] = '\0';
      area->file[0] = '\0';
      area->levels[0] = -1;
      area->s78 = -1;
      area->flags = 0x20000;
      area->index = (u8)area_count;
      area->level_count = 0;
      area->cheat = -1;
      area->super_counter_count = 0;
      area->f_88 = 0;
      area->alternative_count = 0;
      area->f_a4 = 0;
      area->challenge_trial_time = 0;
      area->f_8e[0] = 0xff;
      area->f_8e[1] = 0xff;
      area->area_music = -1;
      area->minikit_id = -1;
      area->boss_id = -1;
      area->f_98 = 0;
      area->f_9c = 0;
      area->first_line = -1;
      area->line_count = 1;
      area->f_a8 = 0;
      area->f_ac = 0;
      area->coin_total = 0;
      area->object_scale = 1.0f;
      area->icon_scale = 1.0f;
    }
  }

  NuFParDestroy((NuPadUnk006dd5b0 *)parser);
  if (area_count > 0) {
    *(AREADATA_s **)buffer = area;
    if (count_out != 0) {
      *count_out = area_count;
    }
    for (index = 0; index < area_count; ++index) {
      if (area_base[index].challenge_trial_time == 0 &&
          (area_base[index].flags & 0x100) == 0) {
        if ((area_base[index].flags & 4) != 0) {
          area_base[index].challenge_trial_time = g_unk009629c8;
        } else if ((area_base[index].flags & 0x10) != 0) {
          area_base[index].challenge_trial_time = g_unk009629cc;
        }
      }
      if (area_base[index].cheat != -1) {
        Cheat_SetArea(area_base[index].cheat, index);
      }
      if ((area_base[index].flags & 4) != 0) {
        area_base[index].flags &= 0xffffffef;
      }
    }
    return area_base;
  }
  Unk_005fa130(path);
  return 0;
}

extern i32 AREACOUNT;

typedef struct AreaModelEntry {
  i16 id;
  u8 flag;
  u8 attr;
} AreaModelEntry;

// FUNCTION: LEGOBATMAN 0x005facd0
static void Area_ShuffleModelList(AreaModelEntry *list, i32 count) {
  AreaModelEntry tmp[48];
  i32 i;
  i32 n;
  AreaModelEntry *out;

  NuMemCpy(tmp, list, count * 4);
  n = 0;
  for (i = 0; i < count; i++) {
    if (tmp[i].attr & 0x10) {
      list[n] = tmp[i];
      n++;
    }
  }
  i = 0;
  if (0 < count) {
    out = list + n;
    do {
      if ((tmp[i].attr & 0x10) == 0) {
        *out = tmp[i];
        out++;
      }
      i++;
    } while (i < count);
  }
}

// FUNCTION: LEGOBATMAN 0x005fad40
void Areas_ConfigurePlayersAndResidents(variptr_u *buffer) {
  i32 a;
  AREADATA_s *area;
  char path[0x100];
  AreaModelEntry players[8];
  AreaModelEntry residents[64];
  i32 player_count;
  i32 resident_count;
  NUFPAR *parser;
  AreaModelEntry *res;
  iptr id;

  if (((AREADATA_s *)ADataList) == 0) {
    return;
  }
  *(u32 *)buffer = (*(u32 *)buffer + 3) & ~3u;
  area = (AREADATA_s *)ADataList;
  for (a = 0; a < AREACOUNT; a++, area++) {
    area->f_a8 = 0;
    area->f_ac = 0;
    if (area->flags & 2) {
      continue;
    }
    player_count = 0;
    resident_count = 0;
    res = residents;
    NuStrCpy(path, "levels\\");
    NuStrCat(path, area->dir);
    NuStrCat(path, "\\");
    NuStrCat(path, area->file);
    NuStrCat(path, ".txt");
    parser = NuFParCreate(path);
    if (parser == 0) {
      continue;
    }
    while (NuFParGetLine(parser) != 0) {
      if (NuFParGetWord(parser) == 0 ||
          NuStrICmp(parser->word_buf, "character") != 0 ||
          NuFParGetWord(parser) == 0) {
        continue;
      }
      id = CharIDFromName(parser->word_buf);
      if (id == -1 || NuFParGetWord(parser) == 0) {
        continue;
      }
      if (NuStrICmp(parser->word_buf, "player") == 0) {
        players[player_count].id = (i16)id;
        players[player_count].flag = 1;
        players[player_count].attr = 4;
        player_count++;
      } else if (NuStrICmp(parser->word_buf, "resident") == 0) {
        res->id = (i16)id;
        res->flag = 1;
        res->attr = 0;
        while (NuFParGetWord(parser) != 0) {
          if (NuStrICmp(parser->word_buf, "expendable") == 0) {
            res->attr |= 1;
          } else if (NuStrICmp(parser->word_buf, "boss") == 0) {
            res->attr |= 0x10;
          }
        }
        resident_count++;
        res++;
      }
    }
    NuFParDestroy((NuPadUnk006dd5b0 *)parser);
    if (area->f_a8 == 0 && player_count > 0) {
      area->f_a8 = *(u32 *)buffer;
      NuMemCpy((void *)area->f_a8, players, player_count * 4);
      *(i16 *)(area->f_a8 + player_count * 4) = -1;
      *(u32 *)buffer = area->f_a8 + player_count * 4 + 4;
    }
    if (area->f_ac == 0 && resident_count > 0) {
      area->f_ac = *(u32 *)buffer;
      NuMemCpy((void *)area->f_ac, residents, resident_count * 4);
      Area_ShuffleModelList((AreaModelEntry *)area->f_ac, resident_count);
      *(i16 *)(area->f_ac + resident_count * 4) = -1;
      *(u32 *)buffer = area->f_ac + resident_count * 4 + 4;
    }
  }
}
