// gameapi/ripples_unk.cpp: placed by tools/new.py; file name unproven.

#include "ripples_unk_api.h"

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"
#include "ripples_unk.h"
#include <stddef.h>

#include "../batman/unk_004395a0_api.h"
#include "../nu2api/nu3d/numtl_unk_api.h"
#include "../nu2api/nu3d/nuspecial_unk_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/nufile/nufpar_com_unk_api.h"
#include "../nu2api/nufile/nufpar_unk_api.h"
#include "../nu2api/nuvp_unk_api.h"
#include "terrain_unk_api.h"
#include "utilities_unk_api.h"
#include "utilities_unk_vars.h"

void RE_texture_name(NUFPAR *parser);
void RE_effect_type(NUFPAR *parser);
void RE_start_colour(NUFPAR *parser);
void RE_end_colour(NUFPAR *parser);
void RE_life(NUFPAR *parser);
void RE_start_radius(NUFPAR *parser);
void RE_end_radius(NUFPAR *parser);
// GLOBAL: LEGOBATMAN 0x00967130
nufpcomjmp_s RippleEffect_ConfigKeywords[8] = {{"texture_name", (void (*)(NUFPAR *))RE_texture_name}, {"effect_type", (void (*)(NUFPAR *))RE_effect_type}, {"start_colour", (void (*)(NUFPAR *))RE_start_colour}, {"end_colour", (void (*)(NUFPAR *))RE_end_colour}, {"life", (void (*)(NUFPAR *))RE_life}, {"start_radius", (void (*)(NUFPAR *))RE_start_radius}, {"end_radius", (void (*)(NUFPAR *))RE_end_radius}};
// GLOBAL: LEGOBATMAN 0x00ad1bec
WORLDINFO_s *RE_worldinfo;
// GLOBAL: LEGOBATMAN 0x00ad1bf0
RIPPLEEFFECT_s *RE_rippleeffect;

// FUNCTION: LEGOBATMAN 0x00655b50
void RE_texture_name(NUFPAR *parser) {
  if (NuFParGetWord(parser) && NuStrLen(parser->word_buf) < 16)
    NuStrCpy(RE_rippleeffect->texture_name, parser->word_buf);
}

// FUNCTION: LEGOBATMAN 0x00655ba0
void RE_start_colour(NUFPAR *parser) {
  RE_rippleeffect->start_color.r = NuFParGetInt(parser);
  RE_rippleeffect->start_color.g = NuFParGetInt(parser);
  RE_rippleeffect->start_color.b = NuFParGetInt(parser);
  RE_rippleeffect->start_color.a = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00655bf0
void RE_end_colour(NUFPAR *parser) {
  RE_rippleeffect->end_color.r = NuFParGetInt(parser);
  RE_rippleeffect->end_color.g = NuFParGetInt(parser);
  RE_rippleeffect->end_color.b = NuFParGetInt(parser);
  RE_rippleeffect->end_color.a = NuFParGetInt(parser);
}

// FUNCTION: LEGOBATMAN 0x00655ca0
void RippleEffects_Configure(WORLDINFO_s *world, char *config) {
  world->ripple_effects = 0;
  world->ripple_effect_count = 0;
  NUFPAR *parser = NuFParCreateMem("rippleeffects", config, 0xffff);
  if (parser == 0)
    return;
  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  world->ripple_effects = (RIPPLEEFFECT_s *)world->buf104.addr;
  RIPPLEEFFECT_s *effect = world->ripple_effects;
  NuFParPushCom(parser, RippleEffect_ConfigKeywords);
  i32 active = 0;
  while (NuFParGetLine(parser)) {
    NuFParGetWord(parser);
    if (parser->word_buf[0] == 0)
      continue;
    if (active) {
      if (NuStrICmp(parser->word_buf, "rippleeffects_end") == 0) {
        active = 0;
        if (effect->texture_name[0] != 0) {
          effect++;
          world->ripple_effect_count++;
        }
      } else {
        NuFParInterpretWord(parser);
      }
    } else if (world->ripple_effect_count < 2 &&
               NuStrICmp(parser->word_buf, "rippleeffects_start") == 0) {
      active = 1;
      effect->lifetime = 2.0f;
      RE_worldinfo = world;
      RE_rippleeffect = effect;
      effect->initial_size = 0.0f;
      effect->texture_name[0] = 0;
      effect->end_size = 1.0f;
      effect->start_color.r = 0x40;
      effect->start_color.g = 0x40;
      effect->start_color.b = 0x40;
      effect->start_color.a = 0xff;
      effect->end_color.r = 0;
      effect->end_color.g = 0;
      effect->end_color.b = 0;
      effect->end_color.a = 0;
      effect->material = 0;
    }
  }
  NuFParDestroy((NuPadUnk006dd5b0 *)parser);
  if (world->ripple_effect_count > 0) {
    world->buf104.addr =
        ((u32)(world->ripple_effects + world->ripple_effect_count) + 15) & ~15;
    for (i32 i = 0; i < world->ripple_effect_count; i++)
      InitRippleMtl(world->ripple_effects[i].texture_name,
                    &world->ripple_effects[i].material, (i32 *)&world->buf104,
                    (void **)&world->bufEnd108);
  } else {
    world->ripple_effects = 0;
  }
}

// GLOBAL: LEGOBATMAN 0x00967124
char *RippleEffectNames[2] = {"watereffect", "forcefield"};

// FUNCTION: LEGOBATMAN 0x00655e50
i32 LookupRippleEffectIndex(char *name) {
  for (i32 i = 0; i < 2; i++) {
    if (NuStrICmp(RippleEffectNames[i], name) == 0)
      return i;
  }
  return -1;
}

struct RIPPLE_NODE {
  NUMTX matrix;      // 0x00
  NUVEC velocity;    // 0x40
  numtl_s *material; // 0x4c
  f32 size;          // 0x50
  f32 initial_size;  // 0x54
  f32 end_size;      // 0x58
  RGBA color;        // 0x5c
  RGBA start_color;  // 0x60
  RGBA end_color;    // 0x64
  f32 age;           // 0x68
  f32 lifetime;      // 0x6c
  f32 delay;         // 0x70
  u16 flags;         // 0x74
  u8 pad76[2];
  RIPPLE_NODE *next;     // 0x78
  RIPPLE_NODE *previous; // 0x7c
};

struct ripple_set_s {
  u16 capacity;           // 0x00
  u16 active_count;       // 0x02
  RIPPLE_NODE *nodes;     // 0x04
  RIPPLE_NODE *free_head; // 0x08
  RIPPLE_NODE *newest;    // 0x0c
  RIPPLE_NODE *oldest;    // 0x10
};

// GLOBAL: LEGOBATMAN 0x00ad1bf4
static RIPPLE_NODE **eraselist = 0;
// GLOBAL: LEGOBATMAN 0x00ad1bf8
static i32 RippleEraseCount = 0;

// FUNCTION: LEGOBATMAN 0x00655e90
static void SetupMainPoolPtrs(RIPPLE_NODE *nodes, i32 count) {
  i32 i;
  if (nodes != NULL) {
    for (i = 1; i < count - 1; ++i) {
      nodes[i].next = &nodes[i + 1];
      nodes[i].previous = &nodes[i - 1];
    }
    nodes[0].next = &nodes[1];
    nodes[0].previous = &nodes[count - 1];
    nodes[count - 1].next = &nodes[0];
    nodes[count - 1].previous = &nodes[count - 2];
  }
}

// FUNCTION: LEGOBATMAN 0x00655f40
static RIPPLE_NODE *RippleAllocNodes(VARIPTR *buffer, i32 count) {
  RIPPLE_NODE *nodes = (RIPPLE_NODE *)((buffer->addr + 127) & ~127u);
  buffer->addr = (u32)nodes + count * sizeof(*nodes);
  return nodes;
}

// FUNCTION: LEGOBATMAN 0x00655f50
RIPPLE_NODE **__fastcall RippleAllocEraseList(VARIPTR *buffer, i32 count) {
  RIPPLE_NODE **erase_list = (RIPPLE_NODE **)((buffer->addr + 3) & ~3u);
  buffer->addr = (u32)(erase_list + count);
  return erase_list;
}

// FUNCTION: LEGOBATMAN 0x00655f60
static RIPPLE_NODE *RippleAllocPool(VARIPTR *buffer, i32 count) {
  RIPPLE_NODE *nodes = RippleAllocNodes(buffer, count);
  SetupMainPoolPtrs(nodes, count);
  eraselist = RippleAllocEraseList(buffer, count);
  return nodes;
}

// FUNCTION: LEGOBATMAN 0x00655ef0
void RippleReset(RIPPLE_SET *set) {
  u16 count = set->capacity;
  RIPPLE_NODE *nodes = set->nodes;
  memset(set->nodes, 0, set->capacity * sizeof(*set->nodes));
  memset(set, 0, sizeof(*set));
  set->nodes = nodes;
  set->capacity = count;
  SetupMainPoolPtrs(set->nodes, set->capacity);
  set->free_head = set->nodes;
}

// FUNCTION: LEGOBATMAN 0x00655f90
RIPPLE_SET *__fastcall RippleAllocSet(VARIPTR *buffer) {
  RIPPLE_SET *set = (RIPPLE_SET *)((buffer->addr + 3) & ~3u);
  buffer->addr = (u32)(set + 1);
  return set;
}

// from saga-pc legoapi/ripples.cpp
// FUNCTION: LEGOBATMAN 0x00655fa0
void InitRipples(RIPPLE_SET **result, VARIPTR *buffer, VARIPTR *unused_end,
                 i32 count) {
  RIPPLE_NODE *nodes;
  i32 node_count;
  *result = RippleAllocSet(buffer);
  node_count = count <= 0 ? 0 : count;
  if (node_count >= 64) {
    node_count = 64;
  }
  (*result)->capacity = (u16)node_count;
  (*result)->active_count = 0;
  nodes = RippleAllocPool(buffer, (*result)->capacity);
  (*result)->nodes = nodes;
  (*result)->free_head = (*result)->nodes;
  (*result)->newest = NULL;
  (*result)->oldest = NULL;
}

// FUNCTION: LEGOBATMAN 0x00656040
static RIPPLE_NODE *RippleAllocNode(RIPPLE_SET *set) {
  RIPPLE_NODE *free_head = set->free_head;
  RIPPLE_NODE *newest = set->newest;
  if (set->active_count < set->capacity) {
    RIPPLE_NODE *node = free_head;
    if (free_head->next == free_head) {
      free_head = NULL;
    } else {
      free_head->next->previous = free_head->previous;
      free_head->previous->next = free_head->next;
      free_head = free_head->next;
    }
    if (newest != NULL) {
      node->next = newest->next;
      node->next->previous = node;
      node->previous = newest;
      newest->next = node;
    } else {
      node->next = node;
      node->previous = node;
    }
    newest = node;
    set->active_count++;
    set->free_head = free_head;
    set->newest = newest;
    if (set->active_count == set->capacity) {
      set->free_head = NULL;
    }
    return node;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006560b0
static void RippleFreeNode(RIPPLE_SET *set, RIPPLE_NODE *node) {
  RIPPLE_NODE *free_head = set->free_head;
  RIPPLE_NODE *newest = set->newest;
  if (set->active_count > 0) {
    if (node->previous != NULL) {
      node->previous->next = node->next;
    } else {
      newest = node->next;
    }
    if (node->next != NULL) {
      node->next->previous = node->previous;
    }
    if (free_head == NULL) {
      node->previous = node;
      node->next = node;
    } else {
      node->next = free_head->next;
      free_head->next = node;
      node->previous = free_head;
      node->next->previous = node;
    }
    --set->active_count;
    set->free_head = node;
    set->newest = newest;
    if (set->active_count == 0) {
      set->newest = NULL;
      set->oldest = NULL;
    }
  }
}

extern f32 FRAMETIME;

/* Frees an expired node, moving the oldest mark past it first. */
// FUNCTION: LEGOBATMAN 0x00656200
static void RippleErase(RIPPLE_SET *set, RIPPLE_NODE *node) {
  if (set != NULL && node != NULL) {
    if (node == set->oldest) {
      set->oldest = set->oldest->next;
    }
    RippleFreeNode(set, node);
  }
}

// Keeps the out-of-line copy of RippleErase alive and static (UpdateRippleSet
// inlines it); no caller of 0x00656200 is known.
#pragma inline_depth(0)
void Unk_InlineUser_00656200(RIPPLE_SET *set, RIPPLE_NODE *node) {
  RippleErase(set, node);
}
#pragma inline_depth()

// FUNCTION: LEGOBATMAN 0x00656220
void UpdateRippleSet(RIPPLE_SET *set) {
  RIPPLE_NODE *node;
  RIPPLE_NODE *next;
  i32 i;
  if (set == NULL) {
    return;
  }
  node = set->newest;
  for (i = 0; i < set->active_count; ++i) {
    if (node == NULL) {
      continue;
    }
    next = node->next;
    if (node->age <= node->lifetime) {
      if (node->delay > 0.0f) {
        node->delay -= FRAMETIME;
      } else {
        f32 ratio = node->age / node->lifetime;
        u16 flags = node->flags;
        if ((flags & 1) != 0) {
          node->size = node->initial_size +
                       (node->end_size - node->initial_size) * ratio;
        }
        if ((flags & 2) != 0) {
          node->color.a =
              (u8)(i32)(node->start_color.a +
                        (node->end_color.a - node->start_color.a) * ratio);
        }
        if ((flags & 4) != 0) {
          node->color.r =
              (u8)(i32)(node->start_color.r +
                        (node->end_color.r - node->start_color.r) * ratio);
          node->color.g =
              (u8)(i32)(node->start_color.g +
                        (node->end_color.g - node->start_color.g) * ratio);
          node->color.b =
              (u8)(i32)(node->start_color.b +
                        (node->end_color.b - node->start_color.b) * ratio);
        }
        if ((flags & 8) != 0) {
          node->matrix.m30 += node->velocity.x;
          node->matrix.m31 += node->velocity.y;
          node->matrix.m32 += node->velocity.z;
        }
      }
      node->age += FRAMETIME;
    } else {
      eraselist[RippleEraseCount++] = node;
    }
    node = next;
  }
  for (i = 0; i < RippleEraseCount; ++i) {
    node = eraselist[i];
    RippleErase(set, node);
    eraselist[i] = NULL;
  }
  RippleEraseCount = 0;
}

extern u32 PickupFlickerFrame;
extern "C" void DrawRipple(RIPPLE_NODE *node);

// FUNCTION: LEGOBATMAN 0x006565d0
void DrawRippleSet(RIPPLE_SET *set) {
  if (PickupFlickerFrame >= 3) {
    if (set != NULL) {
      RIPPLE_NODE *node = set->newest;
      for (i32 i = 0; i < set->active_count; i++) {
        if (node != NULL) {
          DrawRipple(node);
          node = node->next;
        }
      }
    }
  }
}

struct NURND_VERTEX3D {
  NUVEC position;
  NUVEC normal;
  u32 colour;
  f32 u, v;
};

// FUNCTION: LEGOBATMAN 0x00656470
extern "C" void DrawRipple(RIPPLE_NODE *node) {
  NURND_VERTEX3D vertices[4];
  NUMTX matrix;
  NUVEC extent;
  NUVEC corners[4];
  extent.y = node->size;
  corners[0].x = 0;
  corners[0].y = extent.y;
  corners[0].z = 0;
  extent.x = -extent.y;
  corners[1].x = extent.x;
  corners[1].y = 0;
  corners[1].z = 0;
  corners[2].x = -corners[0].x;
  corners[2].y = extent.x;
  corners[2].z = 0;
  corners[3].x = -extent.x;
  corners[3].y = -corners[1].y;
  corners[3].z = 0;
  vertices[0].position = corners[0];
  vertices[1].position = corners[1];
  vertices[2].position = corners[3];
  vertices[3].position = corners[2];
  vertices[0].u = 1;
  vertices[0].v = 0;
  vertices[1].u = 0;
  vertices[1].v = 0;
  vertices[2].u = 1;
  vertices[2].v = 1;
  vertices[3].u = 1;
  vertices[3].v = 0;
  u32 colour = node->color.value;
  vertices[0].colour = colour;
  vertices[1].colour = colour;
  vertices[2].colour = colour;
  vertices[3].colour = colour;
  matrix = node->matrix;
  NuRndrTriStrip3dClip(vertices, 4, &matrix, node->material);
}

// FUNCTION: LEGOBATMAN 0x00656610
void DestroyRippleMtls(WORLDINFO_s *world) {
  for (i32 i = 0; i < world->ripple_effect_count; i++) {
    numtl_s *material = world->ripple_effects[i].material;
    if (material != NULL) {
      NuTexDestroy(material->tex_id);
      NuMtlDestroy(world->ripple_effects[i].material);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00656660
void RE_effect_type(NUFPAR *parser) {
  if (NuFParGetWord(parser)) {
    i32 index = LookupRippleEffectIndex(parser->word_buf);
    if (index != -1)
      RE_worldinfo->ripple_effect_indices[index] =
          RE_worldinfo->ripple_effect_count;
  }
}


// Takes the oldest node back when the pool is full.
static __forceinline RIPPLE_NODE *RippleTakeNode(RIPPLE_SET *set) {
  RIPPLE_NODE *node = RippleAllocNode(set);
  if (node == NULL) {
    node = set->newest = set->oldest;
    set->oldest = set->oldest->next;
  } else if (set->oldest == NULL) {
    set->oldest = node;
  }
  return node;
}

// FUNCTION: LEGOBATMAN 0x00656130
void AddRipple(RIPPLE_SET *set, NUMTX *matrix, f32 size, f32 growth,
               f32 lifetime, f32 delay, RGBA start_color, RGBA end_color,
               i32 flags, numtl_s *material, NUVEC *velocity) {
  if (material == NULL) {
    return;
  }
  if (set == NULL) {
    return;
  }
  RIPPLE_NODE *node = RippleTakeNode(set);
  if (node == NULL) {
    return;
  }
  node->matrix = *matrix;
  node->initial_size = size;
  node->end_size = growth;
  node->size = size;
  node->material = material;
  node->age = 0.0f;
  node->lifetime = lifetime;
  node->delay = delay;
  node->flags = flags;
  node->start_color = start_color;
  node->color = start_color;
  node->end_color = end_color;
  if (velocity != NULL) {
    node->velocity = *velocity;
  } else {
    node->velocity = (*(NUVEC *)&g_unk00ab056c);
  }
}

// FUNCTION: LEGOBATMAN 0x00655c40
void RE_life(NUFPAR *parser) {
  RE_rippleeffect->lifetime = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00655c60
void RE_start_radius(NUFPAR *parser) {
  RE_rippleeffect->initial_size = NuFParGetFloat(parser);
}

// FUNCTION: LEGOBATMAN 0x00655c80
void RE_end_radius(NUFPAR *parser) {
  RE_rippleeffect->end_size = NuFParGetFloat(parser);
}

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00655b30
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x006566a0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00656740
static f32 NuCosApprox(i32 angle);

int NuAToI(const char *s);

// WORLDINFO +0x53b4
class LightningManager {
public:
  i32 Add(void *frame, struct Special00656990 *special);
  LightningManager();
  void FUN_006567d0();
  static void Lightning_Configure(WORLDINFO_s *world, char *buffer);

  u8 pad0[3];
  i8 strike_count; // 0x03
  u8 pad4[0xcc - 4];
  struct {
    i32 frame;
    u8 pad4[0x18 - 4];
  } strikes[32]; // 0xcc
};

#define LM_OF(w) (*(LightningManager **)((u8 *)(w) + 0x53b4))

// FUNCTION: LEGOBATMAN 0x00657160
void LMC_AddCutSceneStrike(NUFPAR *parser) {
  nuhspecial_s special;
  WORLDINFO_s *world = WorldInfo_CurrentlyLoading();
  i32 frame = -1;
  char *special_name = NULL;
  while (NuFParGetWord(parser)) {
    if (NuStrIStr(parser->word_buf, "frame") != NULL)
      frame = NuAToI(parser->word_buf + NuStrLen("frame "));
    else if (NuStrIStr(parser->word_buf, "special") != NULL)
      special_name = parser->word_buf + NuStrLen("special ");
  }
  if (frame != -1) {
    if (special_name != NULL) {
      NuSpecialFind(world->scn140, &special, special_name, 0);
      LM_OF(world)->Add((void *)frame, (Special00656990 *)&special);
      return;
    }
    LightningManager *lm = LM_OF(world);
    if (lm->strike_count < 32) {
      lm->strikes[lm->strike_count].frame = frame;
      lm->strike_count++;
    }
  }
}

void Unk_00657110(void);
struct ParserView;
void ParseHiddenSpecial(ParserView *parser);
// GLOBAL: LEGOBATMAN 0x00967218
nufpcomjmp_s Lightning_ConfigKeywords[4] = {{"set_automate", (void (*)(NUFPAR *))Unk_00657110}, {"add_special", (void (*)(NUFPAR *))ParseHiddenSpecial}, {"add_cutscene_strike", (void (*)(NUFPAR *))LMC_AddCutSceneStrike}};

struct LightningMtlView {
  char pad0[0x3dc];
  void *mtl_a;
  void *mtl_b;
  void DestroyMtls();
};

// FUNCTION: LEGOBATMAN 0x00657260
LightningManager::LightningManager() { FUN_006567d0(); }

// FUNCTION: LEGOBATMAN 0x00657270
void LightningMtlView::DestroyMtls() {
  if (mtl_b != NULL) {
    NuMtlDestroy((numtl_s *)mtl_b);
  }
  if (mtl_a != NULL) {
    NuMtlDestroy((numtl_s *)mtl_a);
  }
}

// FUNCTION: LEGOBATMAN 0x006572a0
void LightningManager::Lightning_Configure(WORLDINFO_s *world, char *buffer) {
  if (LM_OF(world) == NULL) {
    NUFPAR *parser = NuFParCreateMem("lightning", buffer, 0xffff);
    if (parser != NULL) {
      NuFParPushCom(parser, Lightning_ConfigKeywords);
      while (NuFParGetLine(parser)) {
        if (NuFParGetWord(parser)) {
          if (NuStrICmp(parser->word_buf, "lightning_start") == 0) {
            LightningManager *lm = (LightningManager *)GameBufferAlloc(
                &world->buf104, &world->bufEnd108, 0x3e4);
            LM_OF(world) = lm != NULL ? (lm->FUN_006567d0(), lm) : NULL;
          } else if (NuStrICmp(parser->word_buf, "lightning_end") == 0) {
            break;
          } else if (LM_OF(world) != NULL) {
            NuFParInterpretWord(parser);
          }
        }
      }
      NuFParDestroy((NuPadUnk006dd5b0 *)parser);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_ripples_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}
