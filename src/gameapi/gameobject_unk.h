#pragma once
// GameObject_s: only fields with evidence; size 0x1648 from the stride of the
// object array walked in Condition_CharacterTypeExists.

#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"
#include "utilities_unk_vars.h"
#include "../nu2api/nucore/nulist.h"
#include "anim_unk.h"
#include "splinepos.h"
#include "unk_005d77c0_api.h"

struct CABLE_s;
struct nupad_s;

struct Unk_GameObject50_08_204 {
  u8 pad0[4];
  u32 flags4; // 0x04
};

struct Unk_GameObject50_08 {
  u8 pad0[0x204];
  Unk_GameObject50_08_204 *p204; // 0x204
};

struct Unk_GameObject50_0c {
  u8 pad0[0x104]; // 0x0
  void *p104;     // 0x104
  u8 pad_108[0x174 - 0x108];
  void *f_174; // 0x174
  u8 pad_178[0x204 - 0x178];
  void *p204; // 0x204
  u8 pad_208[0x2c8 - 0x208];
  i32 i2c8; // 0x2c8
};

struct Unk_GameObject50 {
  u8 pad0[8];               // 0x0
  Unk_GameObject50_08 *p08; // 0x8
  union {
    Unk_GameObject50_0c *p0c; // 0xc
    void **anims;             // 0xc
  };
  u8 pad10[4];              // 0x10
  void *locator_present[1]; // 0x14, indexed by locator
};

struct Unk_GameObject54_24 {
  u8 pad0[0xa8];    // 0x0
  f32 tiptoe_speed; // 0xa8
  f32 walk_speed;   // 0xac
  f32 run_speed;    // 0xb0
  u8 pad_b4[0xbc - 0xb4];
  f32 fbc;  // 0xbc, GameShadow: 0 = ignore hover layer
  f32 f_c0; // 0xc0
  u8 pad_c4[0xdc - 0xc4];
  f32 f_dc;             // 0xdc
  f32 collision_radius; // 0xe0, GameObjectDimensions (times f152c)
  u8 pad_e4[0x108 - 0xe4];
  f32 f_108; // 0x108
  f32 f_10c; // 0x10c
  u8 pad_110[0x124 - 0x110];
  f32 f_124; // 0x124
  u8 pad_128[0x13c - 0x128];
  u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
  u8 pad_140[0x144 - 0x140];
  u32 flags144; // 0x144
  u32 flags148; // 0x148
  union {
    u32 flags14c; // 0x14c, 0x10000000 = Condition_GotGun override
    struct {
      u32 pad_bits : 17; // 0x14c:0
      u32 any_side : 1;  // 0x14c:17
    };
  };
  u8 b150; // 0x150, bit 1: Player_HasFastBuild
  u8 pad_151[0x178 - 0x151];
  u32 f_178; // 0x178
  u8 pad_17c[0x1d6 - 0x17c];
  i16 s1d6;  // 0x1d6
  u16 coins; // 0x1d8
  u8 pad_1da[0x1dc - 0x1da];
  u8 b1dc[1]; // 0x1dc
  u8 pad_1dd[0x1f0 - 0x1dd];
  char f_1f0; // 0x1f0
  u8 pad_1f1[0x208 - 0x1f1];
  i8 f_208; // 0x208
  i8 f_209; // 0x209
  u8 pad_20a[0x213 - 0x20a];
  i8 collision_locator;    // 0x213, GameObjectDimensions: -1 = none
  i8 f_214;                // 0x214
  i8 model_origin_locator; // 0x215, GameObjectOrigin: -1 = none (saga
                           // model_origin_joint)
  u8 pad_216[0x217 - 0x216];
  i8 hat_locator2; // 0x217, LoseHat fallback locator
  i8 hat_locator;  // 0x218
  i8 locator;      // 0x219
  u8 pad_21a[0x222 - 0x21a];
  i8 f_222; // 0x222
  u8 pad_223[0x226 - 0x223];
  u8 b226;             // 0x226, Action_SetHitPoints default hit points
  u8 shield_hitpoints; // 0x227
};

struct GameObject_s;
struct Unk_GameObject54 {
  i32 name_id;     // 0x0, GameObj_GetName (saga character_data->name_id)
  u32 model_flags; // 0x4
  union {
    u8 pad8[0xc - 8]; // 0x8
    char *f_8;        // 0x8
  };
  char *file; // 0xc
  union {
    u8 pad10[0x24 - 0x10]; // 0x10
    struct {
      u8 pad_10[0x18 - 0x10];
      void (*move_fn)(GameObject_s *); // 0x18
    };
  };
  Unk_GameObject54_24 *p24; // 0x24
  u8 pad28[0x2c - 0x28];    // 0x28
  f32 radius2c;             // 0x2c, ScaleGameObject: radius before scaling
  u8 pad_30[0x34 - 0x30];
  f32 bottom34; // 0x34, GetTopBot
  f32 top38;    // 0x38, GetTopBot
};

struct Unk_GameObject112c {
  nupad_s *pad0; // 0x0
  union {
    i32 held;         // 0x4
    u32 buttons_held; // 0x4
  };
  u32 buttons8; // 0x8, EngageBlowup ORs the fire button in
  u8 pad_c[0x26 - 0xc];
  u16 input_angle; // 0x26
  f32 f28;         // 0x28, input magnitude
  u8 pad_2c[0x54 - 0x2c];
  void *operator_data; // 0x54
  u8 pad_58[0x5a - 0x58];
  u16 flags5a; // 0x5a
};

// FaceOpponent: aim point at +0x58.
struct BlowupTarget_s {
  u8 pad0[0x58];
  nuvec_s mid_position; // 0x58
};

struct NuDynamicLight;

// FreeGameObjectLights: two 0x2c-byte entries at +0x129c, light first.
struct GameObjectLight_s {
  NuDynamicLight *light;
  u8 pad4[0x2c - 4];
};

struct CHARACTERDATA_s;
struct PART_s;
struct CHARACTERMODEL_s;
struct GAMEPAD_s;
struct MoveThrowForce;
// Local view of the player object: only the fields these functions use.
struct MoveGlow {
  nuvec_s glow_position; // +0xb58
  void *glow_object;     // +0xb64
  void *glow_pending;    // +0xb68
  f32 glow_alpha;        // +0xb6c
  f32 glow_target;       // +0xb70
  f32 glow_recovery;     // +0xb74
  f32 glow_radius;       // +0xb78
  f32 glow_hold;         // +0xb7c
  i16 glow_model;        // +0xb80
  u8 glow_kind;          // +0xb82
  u8 glow_pending_kind;  // +0xb83
};
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct IconDrawName;
struct IconDrawName;
struct PART_s;
struct CHARACTERDATA_s;
struct Unk4b6540Slot {
  nuvec_s pos;
  f32 pad[13];
};
struct COINPACKET_s;
struct IconDrawName;
struct CHARACTERDATA_s;
struct HOSECHARDATA_s;
struct HOSEPARTS_s;
struct CHARACTERDATA_s;
struct SndInst {
  char pad0[1];
  i8 slot;
  char pad2[0x2c - 2];
  f32 f2c;
};
struct AITRIGGERSET_s;
struct CHARACTERDATA_s;
struct IconDrawName;
struct Unk5a78f0Target;
struct CHARACTERDATA_s;
struct GAMEPAD_s;
struct CHARACTERDATA_s;
struct GAMEPAD_s;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct Obj00490af0Inner;
struct CHARACTERDATA_s;
struct TORPEDOPACKET;
struct DigPlayerData;
struct COINPACKET_s;
struct Unk645490Tech;
struct CHARACTERDATA_s;
struct Unk41a080Techno;
struct CHARACTERDATA_s;
struct Unk4199a0Link;
struct IconDrawName;
struct Unk4199a0Flags {
  u32 low : 23;
  u32 grounded : 1;
  u32 settled : 1;
};
struct CHARACTERMODEL_s;
struct COINPACKET_s;
struct WhipperObstacleData;
struct GIZMOBLOWUP_s;
struct COINPACKET_s;
struct CHARACTERDATA_s;
struct Unk432c60Blk {
  u32 w[7];
};
struct CHARACTERDATA_s;
struct Unk510a90W7 {
  u32 w[7];
};
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct PLAYERITEM_s;
struct PLAYERITEM_s;
struct PLAYERITEM_s;
struct AIStateView;
struct CHARACTERDATA_s;
struct GameObject_s;
struct IsAliveAIUnk_s;
struct Ai445Entry;
struct IsAliveAIUnk_s;
struct GameObject_s;
struct CHARACTERMODEL_s;
struct Unk4c52d0Sub;
struct GameObject_s;
struct CHARACTERDATA_s;
struct GAMEPAD_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct GAMEPAD_s;
struct Tf590Anim;
struct Tf590Char;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct GAMEPAD_s;
struct CHARACTERDATA_s;
struct GAMEPAD_s;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct CHARACTER_SHADOW_RESET_SLOT { // size 0x14
  NUVEC position;                            // 0x00
  u16 x_rotation;                            // 0x0c
  u16 z_rotation;                            // 0x0e
  f32 opacity;                               // 0x10
} CHARACTER_SHADOW_RESET_SLOT;
// TCS layout, from saga-pc legoapi/characters/motion/charshadows.h
typedef struct CHARACTER_SHADOW_PACKET {  // size 0x64
  CHARACTER_SHADOW_RESET_SLOT shadows[5]; // 0x00
} CHARACTER_SHADOW_PACKET;
struct Unk0062d160Matrix {
  u8 pad0[0x30];
  nuvec_s translation; // 0x30
  u8 pad3c[4];
};
struct COINPACKET_s;
struct TORPEDOPACKET;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct GAMEPAD_s;
struct TechnoTarget_s;
struct IconDrawName;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct SPINNER_s;
struct GIZOBSTACLE_s;
struct CHARACTERDATA_s;
struct Unk659fb0Inner;
struct CHARACTERDATA_s;
struct Unk659c10Inner;
struct Unk5e3850Flags;
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct GAMEPAD_s;
struct MGO_Group_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct nuvec_s;
struct HeadJoint {
  f32 rx, ry, rz;
  u32 pad0c[6];
  i16 rot_max[3]; // 0x24
  i16 rot_min[3]; // 0x2a
  u8 joint;       // 0x30
  u8 flags;       // 0x31
  u16 pad32;
};
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct RotationTechno;
struct RotationSuspension {
  f32 height;
  f32 velocity;
};
struct CHARACTERDATA_s;
struct GAMEPAD_s;
struct DigUserView_s;
struct COINPACKET_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct Unk5fead0Locator {
  char pad0[0x30];
  nuvec_s translation;
  f32 pad3c;
};
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct DETONATOR_s;
struct GAMEPAD_s;
struct CHARACTERDATA_s;
struct GameObject_s;
struct CHARACTERMODEL_s;
struct CHARACTERMODEL_s;
struct COINPACKET_s;
struct CHARACTERDATA_s;
struct TORPEDOPACKET_s;
struct CHARACTERDATA_s;
struct GAMEPAD_s;
struct CHARACTERDATA_s;
struct Unk4b5ed0Slot {
  nuvec_s pos;
  char pad[0x40 - 12];
};
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct FzChar;
struct Unk0062c070Target;
struct Unk0062c240Target;
struct IconDrawName;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct Unk5fd7a0Ent;
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct WHIPPER_s;
struct CHARACTERDATA_s;
struct GAMEPAD_s;
struct CHARACTERDATA_s;
struct GAMEPAD_s;
struct GAMEPAD_s;
struct GAMEPAD_s;
struct GAMEANIMOBJ_s;
struct CHARACTERDATA_s;
struct Unk489c60Los;
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct GAMEPAD_s;
struct GrappleMoveTarget;
struct CHARACTERDATA_s;
struct Unk5abbd0Target;
struct CHARACTERDATA_s;
struct Unk5aba20Inner;
struct GrappleSelA;
struct GAMEPAD_s;
struct GAMEPAD_s;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct Unk440fd0Target;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct bolt_s;
struct CHARACTERDATA_s;
struct IsAliveAIUnk_s;
struct IconDrawName;
struct JModel;
struct GameObject_s;
struct JPull;
struct JTube;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct IsAliveAIUnk_s;
struct bolt_s;
struct CHARACTERDATA_s;
struct IconDrawName;
struct Unk4c6fa0Tgt;
struct Unk4d1100Push;
union Unk4d1100Attached;
struct CHARACTERDATA_s;
struct COINPACKET_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct GAMEPAD_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct PLAYERITEM_s;
struct Unk005f1fa0Ref;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct PLAYERITEM_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct GAMEPAD_s;
struct PIPlug;
struct PITargets {
  GameObject_s *opponent;
  GIZMOBLOWUP_s *blowup;
  void *p8;
  void *part;
};
struct WHIPPER_s;
struct IconDrawName;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct GameAIConnection;
struct GameAIPacket;
struct GAMEPAD_s;
struct GameAIPacket {
  u8 pad0[0xd4];
  GameObject_s *nearest_opponent;         // 0xd4
  f32 nearest_opponent_metric;            // 0xd8
  GameObject_s *pending_nearest_opponent; // 0xdc
  f32 pending_nearest_metric;             // 0xe0
  GameObject_s *opponent;                 // 0xe4
  f32 opponent_metric;                    // 0xe8
  GameObject_s *pending_opponent;         // 0xec
  f32 pending_opponent_metric;            // 0xf0
  u8 padf4[0x108 - 0xf4];
  f32 movement_destination_y; // 0x108
  u8 pad10c[0x120 - 0x10c];
  f32 mover_height; // 0x120
  u8 pad124[0x139 - 0x124];
  u8 path_update_flag; // 0x139
  u8 pad13a[0x13c - 0x13a];
  u8 current_route; // 0x13c
  u8 next_route;    // 0x13d
  u8 pad13e[0x15c - 0x13e];
  GameAIConnection *connection; // 0x15c
  u8 direction;                 // 0x160
  u8 pad161[0x166 - 0x161];
  u8 path_flags; // 0x166
  u8 pad167[0x1b8 - 0x167];
  nuvec_s fallback_destination; // 0x1b8
  u8 pad1c4[0x1c8 - 0x1c4];
  f32 movement_parameter; // 0x1c8
  u8 pad1cc[0x1f0 - 0x1cc];
  u32 flags;            // 0x1f0
  u32 navigation_flags; // 0x1f4
  u8 pad1f8[0x1fc - 0x1f8];
  u32 capabilities; // 0x1fc
  u32 frame_state;  // 0x200
};
struct GameObject_s;
struct CHARACTERDATA_s;
struct APIOBJECT_s;
struct Unk0062bf60Target;
struct Unk0062bff0Target;
struct Unk0062c0f0Target;
struct Unk43d6a0Data;
struct AIPATHCNX_s;
struct WallShufflePath;
struct CHARACTERDATA_s;
struct StreakModel;
struct GAMEPAD_s;
struct StreakMatrix {
  f32 rotation[12];
  nuvec_s translation; // 0x30
  f32 w;
};
struct CHARACTERDATA_s;
struct PunchMove {
  char pad0[0x40 - 0x0];
  f32 timer; // 0x40
  char pad44[0x4c - 0x44];
  f32 duration; // 0x4c
  char pad50[0x5c - 0x50];
  iptr target;  // 0x5c
  iptr blowup;  // 0x60
  i32 target_c; // 0x64
  i32 target_d; // 0x68
  char pad6c[0x70 - 0x6c];
  i32 target_b; // 0x70
  char pad74[0x84 - 0x74];
  i16 animation; // 0x84
  i16 queued;    // 0x86
  u8 branch;     // 0x88
  char pad89[0x8a - 0x89];
  u8 input_latched; // 0x8a
  char pad8b[0x8c - 0x8b];
  u8 stage; // 0x8c
  u8 b8d;   // 0x8d
  u8 b8e;   // 0x8e
  char pad8f[0x92 - 0x8f];
  u8 b92;  // 0x92
  u8 kind; // 0x93
  char pad94[0x98 - 0x94];
  union {
    u32 flags;
    struct {
      u32 combo : 1;
      u32 : 5;
      u32 event_done : 1;
      u32 behind : 1;
      u32 : 22;
      u32 hit_done : 1;
    };
  };
};
struct Unk4c6fa0Tgt;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct Unk4c0de0Slot {
  nuvec_s pos;
  u32 pad[13];
};
struct Unk4c5300Fx;
struct Unk4c5300Joint {
  u32 m[12];
  nuvec_s pos;
  u32 pad3c;
};
struct Unk4c5300Slot {
  Unk4c5300Fx *fx; // 0x00
  nuvec_s v;       // 0x04
  f32 f10;         // 0x10, asin argument
  f32 a;           // 0x14
  f32 b;           // 0x18
  u16 ang;         // 0x1c
  u16 pad1e;
  i32 spin; // 0x20
  u16 rotx; // 0x24
  i8 idx;   // 0x26
  u8 pad27;
  nuvec_s *target; // 0x28
};
struct CHARACTERDATA_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARACTERMODEL_s;
struct CHARACTERMODEL_s;
struct CHARACTERDATA_s;
struct Unk4c6e90Pos {
  f32 x, y, z, w;
};
struct TORPEDOPACKET_s;
struct GameObject_s {
  union {
    GameObject_s *objptr; // 0x0, AddGameObject: itself
    u32 f0;               // 0x0
  };
  union {
    u32 f4;                     // 0x4
    IsAliveAIUnk_s *creature_4; // 0x4
    GameAIPacket *ai;           // 0x4
  };
  union {
    struct {
      union {
        struct {
          u8 pad08[0x42 - 8]; // 0x8
          i16 requested_anim; // 0x42, anim packet: animation to play
        };
        f32 anim_frame;           // 0x8, first field of the animation packet
        ANIMPACKET_s anim_packet; // 0x8
        struct {
          u8 pad_8[0x38 - 0x8];
          u8 anim_flags; // 0x38
          u8 blending;   // 0x39
          u8 pad_3a[0x3e - 0x3a];
          u16 animation_index; // 0x3e
        };
        char packet[0x50 - 8]; // 0x8
      };
      union {
        Unk_GameObject50 *p50;   // 0x50
        CHARACTERMODEL_s *model; // 0x50
        void *model_50;          // 0x50
        struct {
          u8 pad0[4];
          HOSEPARTS_s *parts; // 0x04
        } *p50_50;            // 0x50
      };
      union {
        Unk_GameObject54 *p54;           // 0x54
        CHARACTERDATA_s *character_data; // 0x54
        struct {
          u8 pad0[0x24];
          HOSECHARDATA_s *data; // 0x24
        } *p54_54;              // 0x54
        void *f54;              // 0x54
      };
    };
    char anim[0x58 - 8]; // 0x8
    struct {
      u32 packet_8[1]; // 0x8
      u8 pad_c[0x10 - 0xc];
      nuvec_s pos_10; // 0x10
      u8 pad_1c[0x20 - 0x1c];
      f32 x20; // 0x20
      u8 pad_24[0x30 - 0x24];
      f32 x30; // 0x30
      u8 pad_34[0x38 - 0x34];
      f32 z38; // 0x38
      u8 pad_3c[0x50 - 0x3c];
      JModel *character_model; // 0x50
      Unk43d6a0Data *data;     // 0x54
    };
    struct {
      u8 anim_packet_8[0x50 - 8]; // 0x8
      i16 *model_50__;            // 0x50
    };
    struct {
      u8 packet_8_[0x40 - 8]; // 0x8
      u8 pad_40[0x50 - 0x40];
      i32 *slots_50; // 0x50
    };
    struct {
      char packet_start[4]; // 0x8, the animation packet
      u8 pad_c_[0x50 - 0xc];
      StreakModel *character_model_50; // 0x50
    };
    struct {
      u8 anim_packet_8_[0x39 - 8]; // 0x8
      u8 pad_39[0x50 - 0x39];
      struct {
        char pad0[8];
        Tf590Anim **anims;
        void **table;
      } *model_50_; // 0x50
      struct {
        char pad0[0x24];
        char *chr;
      } *cfg; // 0x54
    };
    struct {
      u8 pad_8_[0x54 - 0x8];
      struct {
        char pad0[0x24];
        Tf590Char *ch;
      } *f54_54_; // 0x54
    };
    struct {
      u8 pad_8__[0x50 - 0x8];
      char *f50; // 0x50
    };
    struct {
      u8 pad_8___[0x54 - 0x8];
      char *character_data_54_; // 0x54
    };
    struct {
      u8 pad_8____[0x50 - 0x8];
      struct {
        char pad0[0x14];
        u32 f14[1];
      } *f50_50;   // 0x50
      u8 *p54_54_; // 0x54
    };
    struct {
      u8 pad_8_____[0x50 - 0x8];
      u8 *p50_50_; // 0x50
      struct {
        char pad0[0x24];
        Unk5e3850Flags *flags; // 0x24
      } *p54_54__;             // 0x54
    };
    struct {
      u8 pad_8______[0x54 - 0x8];
      struct {
        char pad0[0x24];
        struct {
          char pad0[0x128];
          f32 f128;
        } *p24;
      } *p54_54___; // 0x54
    };
    struct {
      u8 pad_8_______[0x50 - 0x8];
      u32 *p50_50___; // 0x50
      struct {
        char pad0[0x24];
        struct {
          char pad0[0x13c];
          u32 flags;
        } *p24;
      } *p54_54_____; // 0x54
    };
    struct {
      u8 pad_8________[0x54 - 0x8];
      u32 *data_54___; // 0x54
    };
    struct {
      u8 pad_8_________[0x54 - 0x8];
      struct {
        u8 pad0[0x24];
        struct {
          u8 pad0[0x236];
          i8 detonator_type; // 0x236
        } *p24;
      } *p54_54_______; // 0x54
    };
    struct {
      u8 pad_8__________[0x54 - 0x8];
      struct {
        char pad0[0x24];
        FzChar *ch;
      } *f54_54______; // 0x54
    };
    struct {
      u8 pad_8___________[0x50 - 0x8];
      char **p50_50_____; // 0x50
      struct {
        u8 pad0[4];
        u32 model_flags; // 0x04
        u8 pad8[0x24 - 8];
        struct {
          u8 pad0[0xc4];
          f32 jump_duration; // 0xc4
          u8 padc8[0x144 - 0xc8];
          u32 flags144;
          u32 flags148;
        } *game_character;      // 0x24
      } *character_data_54____; // 0x54
    };
    struct {
      u8 pad_8____________[0x54 - 0x8];
      struct {
        char pad0[0x3c];
        f32 model_scale;
      } *character_data_54______; // 0x54
    };
    struct {
      u8 pad_8_____________[0x54 - 0x8];
      struct {
        char pad0[0x24];
        struct {
          char pad0[0xb0];
          f32 run_speed;
        } *game_character;
      } *character_data_54_______; // 0x54
    };
  };
  union {
    struct {
      union {
        struct {
          union {
            u16 yaw58; // 0x58, Action_SetCurrentSpeed rotates velocity by it
            i16 s58;   // 0x58
          };
          union {
            i16 facing_angle; // 0x5a
            u16 move_angle;   // 0x5a
          };
        };
        f32 x58; // 0x58
      };
      union {
        nuvec_s position; // 0x5c
        f32 pos[1];       // 0x5c
      };
    };
    u32 pos_58[3]; // 0x58
  };
  union {
    nuvec_s velocity; // 0x68
    f32 vel[3];       // 0x68
    struct {
      u8 pad_68[0x6f - 0x68];
      u8 flags6f; // 0x6f
    };
  };
  nuvec_s previous_velocity; // 0x74, GameObjectOrigin: times FRAMETIME
  union {
    struct {
      union {
        struct {
          union {
            nuvec_s v80;   // 0x80
            f32 pos_80[3]; // 0x80
          };
          nuvec_s v8c; // 0x8c, SnapToOrigin: copy of v80
          union {
            nuvec_s v98;   // 0x98, SnapToOrigin: copy of position
            f32 v98_98[3]; // 0x98
          };
          f32 scaled_radius;    // 0xa4, ScaleGameObject
          f32 scale;            // 0xa8
          f32 collision_radius; // 0xac, ScaleGameObject
          f32 collision_height; // 0xb0, ScaleGameObject
          f32 scaled_height;    // 0xb4, ScaleGameObject
          f32 mtx_b8[16];       // 0xb8
          u8 pad_f8[0x148 - 0xf8];
          u8 flags148; // 0x148
          u8 pad_149[0x178 - 0x149];
          // GameObjectOrigin: v80 -/+ radius and height, then the three points
          // below (saga names).
          nuvec_s collision_min;  // 0x178
          nuvec_s collision_max;  // 0x184
          nuvec_s upper_position; // 0x190
          union {
            nuvec_s lower_position;    // 0x19c
            f32 pos2[1];               // 0x19c
            f32 lower_position_19c[3]; // 0x19c
          };
          nuvec_s collision_origin;   // 0x1a8
          nuvec_s last_safe_position; // 0x1b4, SetToLastSafePos
          nuvec_s v1c0; // 0x1c0, UpdateLastSafePosition: copy of position
          nuvec_s respawn_position; // 0x1cc, SnapCreaturePos (saga
                                    // respawn_position)
          f32 respawn_timer;        // 0x1d8
          f32 radius; // 0x1dc, PartyMemberInWay: sphere radius - 0.125
          f32 height; // 0x1e0, GameObjectDimensions
          u8 pad_1e4[0x1e8 - 0x1e4];
          unsigned __int64
              collide_mask; // 0x1e8, CollidingWithObject: what I am
          unsigned __int64
              collide_with; // 0x1f0, CollidingWithObject: what I touch
          union {
            u32 flags1f8; // 0x1f8
            u8 flags_1f8; // 0x1f8
            struct {
              u32 flags_1f8_lo : 10; // 0x1f8:0
              u32 creature : 1;      // 0x1f8:10
              u32 flags_1f8_hi : 21; // 0x1f8:11
            };
          };
          union {
            u32 flags1fc; // 0x1fc
            struct {
              u32 : 1;
              u32 dont_push : 1; // 0x1fc:1, bit 1
            };
            struct {
              u32 : 8;
              u32 ai_override_control : 1; // 0x1fc:8, bit 8
            };
            u8 b1fc; // 0x1fc, low byte; bit 7 = active player
                     // (PlayerIdToGameObj)
            struct {
              u32 in_use : 1;
              u32 low : 6;
              u32 player : 1; // 0x80
              u32 mid : 4;
              u32 character : 1; // 0x1000
            } b1fc_1fc;          // 0x1fc
            struct {
              u32 b0 : 7; // 0x1fc:0
              u32 : 1;
              u32 b8 : 24; // 0x1fc:8
            };
          };
          union {
            f32 movement_direction_x; // 0x200
            struct {
              u8 pad_200[0x208 - 0x200];
              f32 movement_direction_z; // 0x208
            };
            nuvec_s velocity_200; // 0x200
          };
          u8 pad_20c[0x21a - 0x20c];
          u8 flags21a; // 0x21a
          u8 pad_21b[0x21c - 0x21b];
          f32 f21c;                          // 0x21c, AddGameObject: 2000000
          f32 f220;                          // 0x220, AddGameObject: 2000000
          f32 f224;                          // 0x224, AddGameObject: 2000000
          f32 velocity_magnitude;            // 0x228, APIObjectVelocities
          f32 horizontal_velocity_magnitude; // 0x22c, APIObjectVelocities
          f32 view_distance;                 // 0x230
          f32 hear_distance;                 // 0x234
          f32 max_view_height;               // 0x238
          f32 min_view_height;               // 0x23c
          f32 ai_visibility_extension;       // 0x240
          u16 pitch_angle;                   // 0x244
          u16 u246; // 0x246, MovingBackwards: facing compared with pad input
          u16 roll_angle; // 0x248
          union {
            i16 supporting_platform_id; // 0x24a, UpdateLastSafePosition (saga
                                        // name)
            u16 id;                     // 0x24a
          };
          union {
            char b24c;       // 0x24c
            i8 player_index; // 0x24c
            u8 b24c_24c;     // 0x24c
          };
          union {
            i8 b24d;         // 0x24d, AISysGetCharacterPathPos last argument
            u8 ground_flags; // 0x24d
          };
          u8 previous_ground_flags; // 0x24e
          i8 b24f;                  // 0x24f, 9 = in swamp (Condition_InSwamp)
          i8 b250;                  // 0x250, AddGameObject: -1
          union {
            i8 surface; // 0x251, TerSurface index (Hub_CanStartMenu)
            u8 f251;    // 0x251
          };
          u8 pad_252[0x254 - 0x252];
          u8 b254; // 0x254, Action_FollowDirection: drawn (fire only if set)
          u8 pad_255[0x257 - 0x255];
          union {
            char b257; // 0x257
            u8 dead;   // 0x257
          };
          u8 b258; // 0x258, GameObjectDimensions
          u8 b259; // 0x259, object index (bit in collide_mask)
          u8 pad_25a[0x25e - 0x25a];
          u16 collision_priority;          // 0x25e
          u16 resolved_collision_priority; // 0x260
          u8 pad_262[0x268 - 0x262];
          unsigned __int64 collision_exclusion_bits; // 0x268
          unsigned __int64 mask270; // 0x270, bit per object (RemoveGameObject)
          union {
            unsigned __int64 area_mask; // 0x278, bit per AI trigger area
            i64 mask;                   // 0x278
          };
          u8 pad_280[0x290 - 0x280];
          union {
            u8 process290[0x3c8 - 0x290]; // 0x290, AISCRIPTPROCESS_s
            struct {
              u32 f290; // 0x290
              u8 pad_294[0x298 - 0x294];
              AIStateView *state; // 0x298
              u8 pad_29c[0x2f4 - 0x29c];
              u32 f2f4; // 0x2f4
              u8 pad_2f8[0x334 - 0x2f8];
              i32 area334;    // 0x334
              i32 locator338; // 0x338
              u8 pad_33c[0x344 - 0x33c];
              u8 area; // 0x344
              u8 pad_345[0x360 - 0x345];
              GameObject_s *ai_owner;          // 0x360, AddGameObject
              GameObject_s *nearest_opponent;  // 0x364
              f32 nearest_opponent_metric;     // 0x368
              void *nearest_opponent_36c;      // 0x36c
              f32 nearest_opponent_metric_370; // 0x370
              GameObject_s *opponent_374;      // 0x374
              f32 pending_nearest_metric;      // 0x378
              void *pending_opponent;          // 0x37c
              f32 pending_opponent_metric;     // 0x380
              u8 pad_384[0x3a4 - 0x384];
              f32 x3a4; // 0x3a4
              f32 y3a8; // 0x3a8
              f32 z3ac; // 0x3ac
              u8 pad_3b0[0x3b4 - 0x3b0];
              i16 s3b4; // 0x3b4, ResetPlayerAI: -1
              i16 s3b6; // 0x3b6, ResetPlayerAI: -1
              i16 s3b8; // 0x3b8, ResetPlayerAI: -1
              u8 pad_3ba[0x3c0 - 0x3ba];
              u64 route_mask; // 0x3c0
            };
            char ai_packet[8]; // 0x290
            struct {
              u8 pad_290[0x364 - 0x290];
              void *opponent_364; // 0x364
              u8 pad_368[0x374 - 0x368];
              void *pending_nearest; // 0x374
            };
          };
          u8 b3c8;                // 0x3c8
          u8 pad6[0x3cc - 0x3c9]; // 0x3c9
          u8 b3cc; // 0x3cc, Action_UpdatePathInfo reset_route: 0xff
          union {
            u8 b3cd;       // 0x3cd, Action_UpdatePathInfo reset_route: 0
            char b3cd_3cd; // 0x3cd
          };
          u8 b3ce;               // 0x3ce
          u8 goal_speed_mode;    // 0x3cf, its packet's goal_speed_mode
          u8 control_rotational; // 0x3d0, Action_SetControlSystem
          u8 pad_3d1[0x3d4 - 0x3d1];
          MGO_Group_s *group;    // 0x3d4
          u8 group_member_index; // 0x3d8
          u8 pad_3d9[0x3da - 0x3d9];
          u8 group_row; // 0x3da
          u8 pad_3db[0x3dc - 0x3db];
          nuvec_s terrain_origin; // 0x3dc
          union {
            struct {
              u8 pad_3e8[0x3ec - 0x3e8];
              i32 f3ec; // 0x3ec
              u8 f3f0;  // 0x3f0
              u8 pad_3f1[0x3f6 - 0x3f1];
              u16 path_flags3f6; // 0x3f6, bit 0: on path (SnapToOrigin clears)
            };
            Unk432c60Blk blk; // 0x3e8
            Unk510a90W7 w3e8; // 0x3e8
          };
          u8 pad_404[0x418 - 0x404];
          union {
            uptr u418;  // 0x418, ResetPlayerAI: 0
            char *node; // 0x418
          };
          u8 pad_41c[0x420 - 0x41c];
          f32 antinode_timer; // 0x420
          void *p424;         // 0x424, ResetPlayerAI: NULL
          void *p428;         // 0x428, ResetPlayerAI: NULL
          u8 pad_42c[0x444 - 0x42c];
          i32 creature_set; // 0x444
          u8 pad_448[0x47c - 0x448];
          nuvec_s *look_target; // 0x47c, AI look target (process290 + 0x1ec)
          union {
            u32 flags480; // 0x480
            struct {
              u32 flags480_lo : 26;    // 0x480:0
              u32 move_range_type : 2; // 0x480:26, bits 26-27
              u32 flags480_hi : 4;     // 0x480:28
            };
            struct {
              u32 : 18;
              u32 zero_acceleration : 1; // 0x480:18, bit 18
            };
            struct {
              u32 : 5;
              u32 b480_5 : 1; // 0x480:5, bits 5, 6, 9: ResetPlayerAI clears
                              // them
              u32 b480_6 : 1; // 0x480:6
              u32 : 2;
              u32 b480_9 : 1; // 0x480:9
              u32 : 1;
              u32 b480_11 : 1; // 0x480:11, Action_SetSide clears it on a side
                               // change
            };
          };
          u8 pad_484[0x488 - 0x484];
          f32 move_range;    // 0x488
          u32 capabilities;  // 0x48c, Action_SetCapability
          u32 u490;          // 0x490, ResetPlayerAI: 0
          u32 respawn_count; // 0x494
          f32 spawn_delay;   // 0x498
          u8 pad_49c[0x530 - 0x49c];
          char packet_530[0xb0];   // 0x530
          nuvec_s pk_intensity[3]; // 0x5e0
          nuvec_s pk_direction[3]; // 0x604
          nuvec_s pk_ambient;      // 0x628
          u8 pad_634[0x81c - 0x634];
          nuvec_s st_ambient;      // 0x81c
          nuvec_s st_intensity[3]; // 0x828
          nuvec_s st_direction[3]; // 0x84c
          union {
            struct {
              u8 sock_pos870;   // 0x870, ComplexSockPosition out
              char sock_id;     // 0x871, -1 = none
              i16 sock_segment; // 0x872
              u8 pad_874[0x878 - 0x874];
              nuvec_s sock_mid; // 0x878, ComplexSockPosition midpoint
              u8 pad_884[0x896 - 0x884];
              u16 sock_mid_rot_y; // 0x896
              u8 pad_898[0x89c - 0x898];
              f32 sock_distance; // 0x89c, distance along the current sock
            };
            SndInst sock_position; // 0x870
          };
          union {
            struct {
              u8 pad8a0[0x950 - 0x8a0]; // 0x8a0
              f32 f950; // 0x950, GameObjectOrigin: terrain origin y for one
                        // context
              u8 pad954[0x958 - 0x954]; // 0x954
            };
            struct {
              u8 pad_8a0[0x8b4 - 0x8a0];
              f32 f8b4;             // 0x8b4
              f32 contact_normal_y; // 0x8b8
              f32 f8bc;             // 0x8bc
              char b8c0;            // 0x8c0
              u8 pad_8c1[0x94c - 0x8c1];
              nuvec_s ledge_attach; // 0x94c, Ledge_SetPlayerAttach
            };
            struct {
              u8 pad_8a0_[0x94c - 0x8a0];
              u32 v94c[3]; // 0x94c
            };
          };
          nuvec_s
              v958; // 0x958, GameObjectOrigin: terrain origin for one context
          nuvec_s ledge_body_offset;   // 0x964, relative to the ledge
          nuvec_s ledge_attach_offset; // 0x970, relative to the ledge
        };
        char pos_80_[0x908]; // 0x80
        struct {
          char v80_80[0xc]; // 0x80
          u8 pad_8c[0xa8 - 0x8c];
          u16 kind_flags; // 0xa8, 1 = throw, 4 = pull
          u8 pad_aa[0xb0 - 0xaa];
          char *special; // 0xb0
          u8 pad_b4[0x194 - 0xb4];
          nuvec_s upper_position_194; // 0x194
          nuvec_s lower_position_1a0; // 0x1a0
          u8 pad_1ac[0x1fc - 0x1ac];
          u32 : 13;
          u32 b1fc_13 : 1; // 0x1fc:13
          u8 pad_200_[0x244 - 0x200];
          u8 f_244; // 0x244
          u8 pad_245[0x246 - 0x245];
          i16 s246;     // 0x246
          u32 f_248[1]; // 0x248
          u8 pad_24c[0x24f - 0x24c];
          char f24f; // 0x24f
          u8 pad_250[0x252 - 0x250];
          u8 in_water;         // 0x252
          u8 water_intersects; // 0x253
          u8 pad_254[0x258 - 0x254];
          char enabled; // 0x258
          u8 pad_259[0x270 - 0x259];
          i32 awareness;      // 0x270
          i32 seen_opponents; // 0x274
          u8 pad_278[0x338 - 0x278];
          void *locator; // 0x338
          u8 pad_33c_[0x364 - 0x33c];
          u32 u364; // 0x364
          u8 pad_368_[0x36c - 0x368];
          u32 u36c; // 0x36c
          u8 pad_370[0x374 - 0x370];
          u32 alert_target_374; // 0x374
          u8 pad_378[0x37c - 0x378];
          u32 u37c; // 0x37c
          u8 pad_380[0x3a4 - 0x380];
          nuvec_s pos3a4; // 0x3a4
          u8 pad_3b0_[0x3e8 - 0x3b0];
          WallShufflePath *path; // 0x3e8
          AIPATHCNX_s *conn;     // 0x3ec
          u8 pad_3f0[0x444 - 0x3f0];
          void *respawn_locator; // 0x444
          u8 pad_448_[0x894 - 0x448];
          u16 sock_pitch; // 0x894
          u8 pad_896[0x89a - 0x896];
          u8 candidate_count; // 0x89a
          u8 pad_89b[0x8a8 - 0x89b];
          nuvec_s v8a8; // 0x8a8
          nuvec_s v8b4; // 0x8b4
          i8 b8c0_8c0;  // 0x8c0
          u8 pad_8c1_[0x8c8 - 0x8c1];
          CHARACTER_SHADOW_PACKET shadows;  // 0x8c8
          RotationSuspension suspension[4]; // 0x92c
          nuvec_s rows[4];                  // 0x94c
        };
        struct {
          char base[0x258 - 0x80]; // 0x80
          u8 pad_258[0x290 - 0x258];
          char name[0x94c - 0x290]; // 0x290
        };
        struct {
          u8 pad_80[0x1fc - 0x80];
          u8 pad1fc : 7;            // 0x1fc:0
          u8 player_controlled : 1; // 0x1fc:7
          u8 pad_1fd[0x24f - 0x1fd];
          u8 f24f_24f; // 0x24f
          u8 pad_250_[0x8c0 - 0x250];
          u8 contact_material; // 0x8c0
        };
        struct {
          u8 pad_80_[0x1fc - 0x80];
          u32 : 2;
          u32 flag_bits_2 : 5; // 0x1fc:2
          u32 : 6;
          u32 flag_bits_13 : 19; // 0x1fc:13
          u8 pad_200__[0x290 - 0x200];
          GameAIPacket ai_packet_290; // 0x290
        };
        struct {
          u8 pad_80__[0x374 - 0x80];
          APIOBJECT_s *opponent_374__; // 0x374
        };
      };
      f32 f988;                  // 0x988
      f32 f98c;                  // 0x98c
      f32 f990;                  // 0x990
      f32 f_994;                 // 0x994
      f32 f998;                  // 0x998
      f32 f_99c;                 // 0x99c
      f32 airborne_action_timer; // 0x9a0
      f32 jump_start_height;     // 0x9a4
      union {
        struct {
          union {
            GameObject_s *force_target; // 0x9a8
            void *p9a8;                 // 0x9a8
          };
          union {
            BlowupTarget_s *blowup_target; // 0x9ac
            uptr blowup_target_9ac;        // 0x9ac
            GIZMOBLOWUP_s *blowup;         // 0x9ac
          };
          union {
            void *p9b0; // 0x9b0, Action_ThrowDetonator clears
            u32 b9b0;   // 0x9b0
          };
          void *p9b4; // 0x9b4
        };
        PITargets targets; // 0x9a8
        struct {
          u8 pad_9a8[0x9ac - 0x9a8];
          void *blowup_target_9ac_; // 0x9ac
        };
      };
      union {
        TechnoTarget_s *build; // 0x9b8
        void *p9b8;            // 0x9b8
        PIPlug *plug;          // 0x9b8
      };
      union {
        struct TECHNO_s *techno;        // 0x9bc
        struct LEDGE_s *ledge;          // 0x9bc, Ledge_AttachTo
        PART_s *force_throw_part;       // 0x9bc
        void *grapple;                  // 0x9bc
        Unk5a78f0Target *target;        // 0x9bc
        Obj00490af0Inner *f9bc;         // 0x9bc
        DigPlayerData *player;          // 0x9bc
        Unk645490Tech *tech;            // 0x9bc
        Unk41a080Techno *p9bc;          // 0x9bc
        Unk4199a0Link *link;            // 0x9bc
        WhipperObstacleData *data_9bc;  // 0x9bc
        iptr f9bc_9bc;                  // 0x9bc
        GIZMOBLOWUP_s *gizmo;           // 0x9bc
        TechnoTarget_s *techno_9bc;     // 0x9bc
        Unk659fb0Inner *f9bc_9bc_;      // 0x9bc
        GIZOBSTACLE_s *obstacle;        // 0x9bc
        SPINNER_s *spinner;             // 0x9bc
        Unk659c10Inner *f9bc_9bc__;     // 0x9bc
        RotationTechno *techno_9bc_;    // 0x9bc
        DigUserView_s *target_9bc;      // 0x9bc
        DETONATOR_s *det;               // 0x9bc
        GameObject_s *p9bc_9bc;         // 0x9bc
        Unk0062c240Target *p9bc_9bc_;   // 0x9bc
        Unk5fd7a0Ent *zipup;            // 0x9bc
        GrappleMoveTarget *target_9bc_; // 0x9bc
        Unk5abbd0Target *p9bc_9bc__;    // 0x9bc
        Unk5aba20Inner *p9bc_9bc___;    // 0x9bc
        struct GrappleSelA *a_9bc;      // 0x9bc
        struct {
          char pad[0x20];
          u16 target;
        } *p9bc_9bc____; // 0x9bc
        struct {
          char pad[0x1e];
          union {
            u8 flags1e;
            struct {
              u16 : 2;
              u16 b16 : 1;
            };
          };
          u16 target;
          char pad2[0x4c - 0x22];
          f32 f4c;
        } *p9bc_9bc_____;                // 0x9bc
        Unk440fd0Target *context_target; // 0x9bc
        JTube *attached_tube;            // 0x9bc
        Unk4d1100Attached *attached;     // 0x9bc
        Unk005f1fa0Ref *ref;             // 0x9bc
        PLAYERITEM_s *p9bc_9bc______;    // 0x9bc
      };
      i32 f_9c0; // 0x9c0
      i32 d9c4;  // 0x9c4
      union {
        u16 a9c8;        // 0x9c8
        i16 saved_pitch; // 0x9c8
      };
      u16 start_angle; // 0x9ca
      u16 h9cc;        // 0x9cc
      u16 f_9ce;       // 0x9ce
      union {
        i16 s9d0; // 0x9d0
        u16 h9d0; // 0x9d0
      };
      i16 s9d2; // 0x9d2
      union {
        u8 pad10[0x9d8 - 0x9d4]; // 0x9d4
        struct {
          u8 pad_9d4[0x9d5 - 0x9d4];
          u8 turn_direction;   // 0x9d5
          u8 f_9d6;            // 0x9d6
          u8 landing_followup; // 0x9d7
        };
      };
      u8 b9d8; // 0x9d8
      union {
        u8 b9d9;       // 0x9d9
        char b9d9_9d9; // 0x9d9
      };
      u8 b9da; // 0x9da
      union {
        char b9db;            // 0x9db
        u8 character_context; // 0x9db
        i8 context_id;        // 0x9db
      };
      u8 f_9dc; // 0x9dc
      union {
        u8 b9dd; // 0x9dd, GameObjectOrigin: 5 with context 0x960494 = use v958
        i8 context_variant; // 0x9dd
      };
      union {
        char special_move; // 0x9de, -1 = none
        i8 b9de;           // 0x9de
      };
      u8 b9df; // 0x9df
      u8 b9e0; // 0x9e0
      union {
        u8 b9e1;     // 0x9e1
        i8 b9e1_9e1; // 0x9e1
      };
      union {
        u8 pad9e2[0x9e4 - 0x9e2]; // 0x9e2
        i8 hit_variant;           // 0x9e2
      };
      union {
        u32 flags9e4; // 0x9e4
        struct {
          u32 : 7;
          u32 facing_reversed : 1; // 0x9e4:7, bit 7, ObjOpponentStillThere
        };
        struct {
          u32 low : 9;
          u32 b9 : 1; // 0x200
        } v9e4;       // 0x9e4
        u8 b9e4;      // 0x9e4
        struct {
          u32 b0_9e4_0 : 3; // 0x9e4:0
          u32 smashed : 1;  // 0x9e4:3
          u32 b4 : 2;       // 0x9e4:4
          u32 hit_done : 1; // 0x9e4:6
          u32 : 1;
          u32 whole : 1; // 0x9e4:8
          u32 : 1;
          u32 b10 : 10;   // 0x9e4:10
          u32 placed : 1; // 0x9e4:20
          u32 b21 : 11;   // 0x9e4:21
        };
        struct {
          u32 b9e4_0 : 5;   // 0x9e4:0
          u32 on_zipup : 1; // 0x9e4:5
          u32 : 1;
          u32 b9e4_7 : 2; // 0x9e4:7
          u32 : 1;
          u32 b9e4_10 : 22; // 0x9e4:10
        };
        struct {
          u32 pad_bits : 23;     // 0x9e4:0
          u32 swing_forward : 1; // 0x9e4:23
        };
      };
    };
    struct {
      char f80[0x1dc - 0x80]; // 0x80
      u8 pad_1dc[0x94c - 0x1dc];
      PunchMove move; // 0x94c
    };
    Unk4c6e90Pos v80_80_; // 0x80
  };
  f32 f9e8;  // 0x9e8
  char b9ec; // 0x9ec
  union {
    struct {
      u8 b9ed_lo : 1;      // 0x9ed:0
      u8 tag_disabled : 1; // 0x9ed:1, bit 1, Action_SetTaggable
      u8 b9ed_hi : 6;      // 0x9ed:2
    };
    u8 b9ed; // 0x9ed
  };
  u8 pad_9ee[0x9ef - 0x9ee];
  i8 b9ef;            // 0x9ef
  GameObject_s *p9f0; // 0x9f0
  u8 sock_angles[4];  // 0x9f4, ComplexSockAngles out
  u8 pad_9f8[0xa16 - 0x9f8];
  u16 f_a16; // 0xa16
  u16 f_a18; // 0xa18
  i16 f_a1a; // 0xa1a
  u8 pad_a1c[0xb10 - 0xa1c];
  NULISTHDR freeItems;    // 0xb10
  NULISTHDR list;         // 0xb18
  PLAYERITEM_s *item_b20; // 0xb20
  void *aim_target_b24;   // 0xb24
  u8 aim_type;            // 0xb28
  u8 pad_b29[0xb38 - 0xb29];
  unsigned __int64
      carried_item_flags; // 0xb38, PlayerItems_GetAllCarriedItemFlags
  u8 pad_b40[0xb48 - 0xb40];
  union {
    unsigned __int64 ub48; // 0xb48, Condition_GotGun
    u32 fb48;              // 0xb48
    struct {
      u8 pad_b48[0xb4c - 0xb48];
      u32 fb4c; // 0xb4c
    };
  };
  u16 s50;  // 0xb50
  u16 s52;  // 0xb52
  i16 sb54; // 0xb54
  u8 pad_b56[0xb57 - 0xb56];
  u8 bb57; // 0xb57
  union {
    MoveGlow glow; // 0xb58
    struct {
      u8 pad_b58[0xb64 - 0xb58];
      i32 b64;  // 0xb64
      iptr b68; // 0xb68
    };
    struct {
      u8 pad_b58_[0xb64 - 0xb58];
      Unk0062c070Target *target_b64; // 0xb64
      f32 glow_radius_unused;        // 0xb68
    };
    struct {
      u8 pad_b58__[0xb64 - 0xb58];
      DigUserView_s *target_b64_; // 0xb64
      uptr glow_pending;          // 0xb68
    };
    struct {
      u8 pad_b58___[0xb64 - 0xb58];
      WHIPPER_s *target_b64__; // 0xb64
    };
    struct {
      u8 pad_b58____[0xb64 - 0xb58];
      Unk0062bf60Target *target_b64___; // 0xb64
    };
    struct {
      u8 pad_b58_____[0xb64 - 0xb58];
      Unk0062c0f0Target *target_b64_b64; // 0xb64
    };
    struct {
      u8 pad_b58______[0xb64 - 0xb58];
      Unk0062bff0Target *target_b64__b64; // 0xb64
    };
  };
  f32 fb84; // 0xb84
  union {
    struct SCOREMULTIPLIER_s *score_multiplier; // 0xb88
    struct COINPACKET_s *coin_packet;           // 0xb88
    u32 *pb88;                                  // 0xb88
  };
  union {
    i32 fb8c;          // 0xb8c
    void *fb8c_b8c;    // 0xb8c
    Unk489c60Los *los; // 0xb8c
  };
  u8 pad_b90[0xb94 - 0xb90];
  void *fb94; // 0xb94
  union {
    struct {
      union {
        struct {
          union {
            struct {
              f32 m[16];
            } locator_mtx[21]; // 0xb98
            struct {
              u8 pad_b98[0xbc8 - 0xb98];
              Unk4b6540Slot slots[1]; // 0xbc8
            };
          };
          u8 pad_10d8[0x10f0 - 0x10d8];
          f32 screen_x;                      // 0x10f0
          f32 screen_y;                      // 0x10f4
          f32 screen_z;                      // 0x10f8
          nuvec_s last_safe_camera_position; // 0x10fc, UpdateLastSafePosition
          nuvec_s attack_target_position;    // 0x1108
          u32 attack_target_velocity[3];     // 0x1114
          u8 pad_1120[0x112c - 0x1120];
          Unk_GameObject112c *p112c; // 0x112c
          void *batarang;            // 0x1130
          u8 pad_1134[0x1144 - 0x1134];
          union {
            struct Unk_GameObject1144
                *p1144; // 0x1144, byte 0x14 bit 2: Player_HasDeflectBolts
            IconDrawName *icon_name; // 0x1144
          };
          void *sock_pos;                  // 0x1148
          struct TORPEDOPACKET_s *torpedo; // 0x114c
          GameObject_s
              *target1150; // 0x1150, TargetGameObject: kept only as fallback
          u8 pad_1154[0x1158 - 0x1154];
          GameObject_s *p1158;           // 0x1158
          GameObject_s *last_takeover;   // 0x115c, Action_TakeOver "last"
          GameObject_s *coupled_trailer; // 0x1160, Action_UncoupleVehicles
          i32 i1164; // 0x1164, TargetGameObject: 1 or 2 = skip coupled vehicles
          u8 pad_1168[0x11b0 - 0x1168];
          i32 i11b0;                           // 0x11b0
          GameObject_s *force_throw_target;    // 0x11b4
          GameObject_s *collision_target_11b8; // 0x11b8
          union {
            iptr i11bc;                        // 0x11bc
            GameObject_s *force_action_target; // 0x11bc
          };
          f32 f11c0;                // 0x11c0
          f32 f11c4;                // 0x11c4
          f32 airborne_input_timer; // 0x11c8
          f32 f11cc;                // 0x11cc
          f32 f11d0;                // 0x11d0
        };
        u8 locator_mtx_b98[0x11d4 - 0xb98]; // 0xb98
        struct {
          numtx_s mtx[1]; // 0xb98
          u8 pad_bd8[0xc08 - 0xbd8];
          nuvec_s vc08; // 0xc08
          u8 pad_c14[0x1098 - 0xc14];
          f32 f1098[3][4]; // 0x1098, camera axes
          nuvec_s p10c8;   // 0x10c8
          u8 pad_10d4[0x1108 - 0x10d4];
          u32 pos_1108[3];                     // 0x1108
          nuvec_s attack_target_velocity_1114; // 0x1114
          u8 pad_1120_[0x114c - 0x1120];
          char *f114c; // 0x114c
          u8 pad_1150[0x1158 - 0x1150];
          void *takeover; // 0x1158
        };
        struct {
          Unk0062d160Matrix locator_matrices[20]; // 0xb98
          char mtx1098[0x30];                     // 0x1098
          u8 pad_10c8[0x1144 - 0x10c8];
          char *item; // 0x1144
          u8 pad_1148[0x114c - 0x1148];
          TORPEDOPACKET *packet_114c; // 0x114c
          void *collision_target;     // 0x1150
          u8 pad_1154_[0x1158 - 0x1154];
          i32 f1158; // 0x1158
        };
        struct {
          u8 pad_b98_[0xbc8 - 0xb98];
          char locators[0x112c - 0xbc8]; // 0xbc8
        };
        struct {
          u8 pad_b98__[0xbc8 - 0xb98];
          f32 pos_bc8[20][16]; // 0xbc8
          u8 pad_10c8_[0x112c - 0x10c8];
          nupad_s **f_112c__; // 0x112c
          u8 pad_1130[0x1144 - 0x1130];
          i32 f1144; // 0x1144
        };
        struct {
          u8 pad_b98___[0x112c - 0xb98];
          f32 *f112c_112c_; // 0x112c
        };
      };
      f32 f11d4;             // 0x11d4
      f32 weapon_scale;      // 0x11d8
      f32 weapon_scale_rate; // 0x11dc
      u8 pad_11e0[0x11e4 - 0x11e0];
      f32 f11e4; // 0x11e4
      u8 pad_11e8[0x11f0 - 0x11e8];
      f32 f11f0; // 0x11f0
      u8 pad_11f4[0x1204 - 0x11f4];
      f32 f1204; // 0x1204
      f32 f1208; // 0x1208
      f32 f120c; // 0x120c, PauseGame clears
      u8 pad_1210[0x1218 - 0x1210];
      f32 f1218; // 0x1218
      f32 f121c; // 0x121c
      u8 pad_1220[0x1224 - 0x1220];
      f32 terrain_origin_floor_offset; // 0x1224, GameObjectOrigin (saga name)
      f32 f1228;                       // 0x1228
      f32 fall_recovery_timer;   // 0x122c, UpdateLastSafePosition (saga name)
      f32 nearby_floor_distance; // 0x1230
      f32 f1234;                 // 0x1234, PauseGame sets the toggle hold time
      f32 f1238; // 0x1238, UpdateLastSafePosition: camera copy needs <= 0
      f32 f123c; // 0x123c
      u8 pad_1240[0x1244 - 0x1240];
      f32 fall_hover_height; // 0x1244, UpdateLastSafePosition (saga name)
      u8 pad_1248[0x1250 - 0x1248];
      f32 f1250; // 0x1250
      f32 f1254; // 0x1254, Action_SetCurrentSpeed sets 1 for RUN
      u8 pad_1258[0x1264 - 0x1258];
      f32 f1264; // 0x1264
      f32 f1268; // 0x1268
      f32 f126c; // 0x126c
      f32 f1270; // 0x1270
      f32 f1274; // 0x1274
      f32 f1278; // 0x1278, > 0 grants every Player_Has* power
      f32 f127c; // 0x127c
      u8 pad_1280[0x128c - 0x1280];
      nuvec_s reset_velocity; // 0x128c, SnapCreaturePos: g_unk00ab056c.v000,
                              // then velocity
      i32 dynamic_light_id;   // 0x1298
      union {
        GameObjectLight_s lights[2]; // 0x129c
        Unk4c52d0Sub *a_129c;        // 0x129c
        struct {
          u8 pad_129c[0x12c8 - 0x129c];
          Unk4c52d0Sub *b; // 0x12c8
        };
      };
      u16 delayed_turn_target_angle; // 0x12f4
      u16 force_heading;             // 0x12f6
      u16 current_input_angle;       // 0x12f8
      u16 previous_boundary_angle;   // 0x12fa
      i16 s12fc;                     // 0x12fc
      u16 alternate_animation;       // 0x12fe
      i16 s1300;                     // 0x1300
      i16 s1302;                     // 0x1302
      union {
        i16 f1304;      // 0x1304
        u16 f1304_1304; // 0x1304
      };
      i16 f1306; // 0x1306
      union {
        i16 f1308;      // 0x1308
        u16 f1308_1308; // 0x1308
      };
      u16 looping_sfx; // 0x130a
      union {
        u32 flags130c; // 0x130c
        struct {
          u32 low : 7;
          u32 choke : 1;          // 0x80
          u32 lightning : 1;      // 0x100
          u32 take_over : 1;      // 0x200
          u32 highlight_only : 1; // 0x400
          u32 mid : 9;
          u32 glowing : 1; // 0x100000
        } e20;             // 0x130c
        u8 flags_130c;     // 0x130c
        struct {
          u32 : 19;
          u32 weapon_out : 1; // 0x130c:19
        };
      };
      union {
        u32 flags1310; // 0x1310
        struct {
          u32 bits1310_low : 19;  // 0x1310:0
          u32 hit_side : 3;       // 0x1310:19
          u32 bits1310_high : 10; // 0x1310:22
        };
        u8 flags1310_1310; // 0x1310
      };
      u8 noise[4];             // 0x1314
      u8 blocked_attack_stage; // 0x1318
      u8 block_latch;          // 0x1319
      u8 b131a;                // 0x131a
      char rocket_shot_fired;  // 0x131b
      u8 b131c;                // 0x131c
      u8 weapon_scale_state;   // 0x131d
      u8 b131e;                // 0x131e
      u8 b131f;                // 0x131f
      u8 pad_1320[0x1321 - 0x1320];
      u8 shield_hitpoints; // 0x1321
      u8 shield_state;     // 0x1322, ResetAIOverrideCharacter: 4
      u8 bolt_fire_phase;  // 0x1323
      u8 pad_1324[0x1325 - 0x1324];
      u8 f1325; // 0x1325
      u8 pad_1326[0x1327 - 0x1326];
      u8 attack_locator; // 0x1327
      u8 b1328;          // 0x1328
      u8 b1329;          // 0x1329
      u8 pad_132a[0x132b - 0x132a];
      u8 b132b;          // 0x132b
      u8 raw_surface_id; // 0x132c
      u8 pad_132d[0x132e - 0x132d];
      u16 f132e;          // 0x132e
      i8 blade_states[4]; // 0x1330
      i8 blade;           // 0x1334
      u8 pad_1335[0x134c - 0x1335];
      char *items; // 0x134c
      void *p1350; // 0x1350
      u8 pad_1354[0x135c - 0x1354];
      f32 f135c; // 0x135c
      u8 pad_1360[0x1364 - 0x1360];
      nuvec_s aim_target;                      // 0x1364, EngageBlowup
      nuvec_s previous_script_target_position; // 0x1370
      union {
        struct {
          void *movement_spline; // 0x137c
          u8 pad_1380[0x1383 - 0x1380];
          u8 movement_spline_finished; // 0x1383
        };
        SPLINEPOS_s movement_spline_position; // 0x137c
      };
    };
    numtx_s loc[32]; // 0xb98
    struct {
      Unk5fead0Locator locators_b98[1]; // 0xb98
      u8 pad_bd8_[0x1098 - 0xbd8];
      u8 vehicle_orientation[0x40]; // 0x1098
      u8 pad_10d8_[0x10f0 - 0x10d8];
      nuvec_s camera_screen_position; // 0x10f0
      u8 pad_10fc[0x1120 - 0x10fc];
      nuvec_s suspension_normal; // 0x1120
      u8 pad_112c[0x1138 - 0x112c];
      void *incoming_part;      // 0x1138
      void *blocked_part;       // 0x113c
      Unk4c6fa0Tgt *force_part; // 0x1140
      u8 pad_1144[0x1148 - 0x1144];
      char *p1148; // 0x1148
      u8 pad_114c[0x1160 - 0x114c];
      void *f1160; // 0x1160
      u8 pad_1164[0x117c - 0x1164];
      struct Unk5d7ee0Node *streaks[4][2]; // 0x117c
      GameObject_s *block_attacker;        // 0x119c
      GameObject_s *incoming_melee;        // 0x11a0
      GameObject_s *incoming_special;      // 0x11a4
      bolt_s *incoming_bolt;               // 0x11a8
      void *blocked_bolt;                  // 0x11ac
      u8 pad_11b0[0x129c - 0x11b0];
      Unk4c5300Slot slots_129c[2]; // 0x129c
      u8 pad_12f4[0x12fc - 0x12f4];
      u16 w12fc; // 0x12fc
      u8 pad_12fe[0x1306 - 0x12fe];
      u16 secondary_lean_angle; // 0x1306
      u8 pad_1308[0x130c - 0x1308];
      u32 pad130c : 19; // 0x130c:0
      u32 : 23;
      u32 bit23 : 1; // 0x1310:23
      u8 pad_1314[0x132b - 0x1314];
      i8 combo_style; // 0x132b
      u8 pad_132c[0x137c - 0x132c];
      i32 i137c; // 0x137c
    };
    struct {
      u8 pad_b98____[0xbc8 - 0xb98];
      Unk4b5ed0Slot slots_bc8[1]; // 0xbc8
      u8 pad_c08[0x112c - 0xc08];
      void *f_112c; // 0x112c
      u8 pad_1130_[0x1138 - 0x1130];
      Unk4c6fa0Tgt *incoming_part_1138; // 0x1138
      Unk4c6fa0Tgt *blocked_part_113c;  // 0x113c
      u8 pad_1140[0x114c - 0x1140];
      void *f114c_114c; // 0x114c
      u8 pad_1150_[0x11ac - 0x1150];
      bolt_s *blocked_bolt_11ac; // 0x11ac
      u8 pad_11b0_[0x1310 - 0x11b0];
      u32 weapon_out_1310_0 : 1; // 0x1310:0
    };
    struct {
      u8 pad_b98_____[0xbc8 - 0xb98];
      char fbc8[1]; // 0xbc8
      u8 pad_bc9[0xbcc - 0xbc9];
      Unk4c6e90Pos tab[1]; // 0xbcc
      u8 pad_bdc[0x112c - 0xbdc];
      void **f_112c__________; // 0x112c
      u8 pad_1130__[0x1312 - 0x1130];
      u8 f1312; // 0x1312
    };
    struct {
      StreakMatrix locator_matrices_b98[0x15]; // 0xb98
      u8 pad_10d8__[0x112c - 0x10d8];
      GAMEPAD_s *aux; // 0x112c
    };
    struct {
      numtx_s joint_matrices[16]; // 0xb98
      u8 pad_f98[0x112c - 0xf98];
      struct {
        char pad[0x28];
        f32 f28;
      } *p112c_112c__; // 0x112c
    };
    struct {
      u8 pad_b98______[0xbc8 - 0xb98];
      Unk4c0de0Slot slot_bc8[1]; // 0xbc8
      u8 pad_c08_[0x112c - 0xc08];
      struct {
        char pad0[0x28];
        f32 input_magnitude;
      } *f_112c_______________; // 0x112c
    };
    struct {
      Unk4c5300Joint joints[1]; // 0xb98
      u8 pad_bd8__[0x112c - 0xbd8];
      u8 *p112c_112c; // 0x112c
    };
  };
  nuvec_s movement_spline_offset; // 0x139c
  u8 pad_13a8[0x13b8 - 0x13a8];
  GameObject_s *fire_target13b8;        // 0x13b8, Action_FollowDirection
  GameObject_s *takeover_target;        // 0x13bc
  void (*tag_callback)(GameObject_s *); // 0x13c0
  union {
    nuvec_s *context_target_position;   // 0x13c4
    void *context_target_position_13c4; // 0x13c4
  };
  union {
    unsigned __int64 mask13c8; // 0x13c8, bit per object (RemoveGameObject)
    void *ai_opponent;         // 0x13c8
    struct {
      u8 pad_13c8[0x13cc - 0x13c8];
      void *last_attacker_13cc; // 0x13cc
    };
  };
  union {
    unsigned __int64 mask13d0; // 0x13d0, bit per object (RemoveGameObject)
    void *f13d0;               // 0x13d0
    struct {
      u8 pad_13d0[0x13d4 - 0x13d0];
      void *f13d4; // 0x13d4
    };
  };
  union {
    GameObject_s *alert_target; // 0x13d8, Action_SetSide clears
    void *alert_target_13d8;    // 0x13d8
    u32 u13d8;                  // 0x13d8
  };
  f32 alert_target_timer; // 0x13dc
  f32 current_speed_mul;  // 0x13e0
  f32 timer_13e4;         // 0x13e4
  u8 pad_13e8[0x13ec - 0x13e8];
  f32 run_speed_override;  // 0x13ec, Action_SetRunSpeed (1e9 = none)
  f32 walk_speed_override; // 0x13f0
  u8 pad_13f4[0x13fc - 0x13f4];
  f32 f13fc;               // 0x13fc
  f32 f1400;               // 0x1400, PauseGame clears
  f32 max_y_rot_seek;      // 0x1404
  u32 ignore_trigger_sets; // 0x1408, bit per trigger set 1..31
  union {
    u32 flags140c; // 0x140c
    struct {
      u32 : 26;
      u32 portal_enabled : 1;     // 0x140c:26, bit 26, PortalGameObject
      u32 portal_update_room : 1; // 0x140c:27, bit 27, PortalGameObject
    };
    struct {
      u32 flags140c_lo : 24;     // 0x140c:0
      u32 respawnable : 1;       // 0x140c:24, bit 24
      u32 respawn_at_origin : 1; // 0x140c:25, bit 25
    };
    struct {
      u32 : 21;
      u32 predictive_aim : 1; // 0x140c:21, bit 21, EngageBlowup "predictive"
    };
    struct {
      u32 : 29;
      u32 catch_up_forbidden : 1; // 0x140c:29, bit 29
    };
    struct {
      u32 : 30;
      u32 cannot_drop_in : 1; // 0x140c:30, bit 30
    };
    struct {
      u32 : 8;
      u32 keep_weapon_out : 1; // 0x140c:8, bit 8
    };
    struct {
      u32 : 13;
      u32 can_attack : 1; // 0x140c:13, bit 13
    };
  };
  union {
    u32 flags1410; // 0x1410
    struct {
      u32 flags1410_lo : 15;      // 0x1410:0
      u32 doomed_take_damage : 1; // 0x1410:15, bit 15
      u32 flags1410_hi : 16;      // 0x1410:16
    };
    struct {
      u32 : 9;
      u32 dont_set_stopped : 1; // 0x1410:9, bit 9
    };
    struct {
      u32 : 28;
      u32 not_with_party : 1; // 0x1410:28, bit 28
    };
    struct {
      u32 : 25;
      u32 b1410_25 : 1; // 0x1410:25, bit 25, ResetPlayerAI clears it
    };
    struct {
      u32 : 8;
      u32 dont_move : 1; // 0x1410:8, bit 8
    };
    struct {
      u32 : 16;
      u32 still_do_take_hit_anim : 1; // 0x1410:16, bit 16
      u32 : 9;
      u32 invulnerable : 1; // 0x1410:26, bit 26
    };
    Unk4199a0Flags fl; // 0x1410
    struct {
      u32 fpad : 25; // 0x1410:0
    };
    u8 b1410; // 0x1410
  };
  union {
    u32 flags1414; // 0x1414
    struct {
      u32 flags1414_lo : 25;   // 0x1414:0
      u32 item_ignore_los : 1; // 0x1414:25, bit 25
    };
    struct {
      u32 : 15;
      u32 spline_follow_terrain : 1; // 0x1414:15, bit 15
    };
    struct {
      u32 : 13;
      u32 ignore_slide_terrain : 1; // 0x1414:13, bit 13
    };
    struct {
      u32 : 10;
      u32 awkward_shape_override : 1; // 0x1414:10, bit 10
    };
    struct {
      u32 : 27;
      u32 no_idle_speed : 1; // 0x1414:27, bit 27
    };
    struct {
      u32 : 8;
      u32 no_time_based_update : 1; // 0x1414:8, bit 8
    };
    struct {
      u32 : 4;
      u32 can_be_carried : 1; // 0x1414:4, bit 4
    };
    struct {
      u32 : 26;
      u32 ignore_last_safe_path_pos : 1; // 0x1414:26, bit 26
    };
    struct {
      u32 : 16;
      u32 use_one_at_once : 1; // 0x1414:16, bit 16
    };
    struct {
      u8 pad_1414[0x1416 - 0x1414];
      u8 flags1416; // 0x1416
    };
  };
  union {
    u32 flags1418; // 0x1418
    struct {
      u32 flags1418_lo : 13;          // 0x1418:0
      u32 can_be_mind_controlled : 1; // 0x1418:13, bit 13
    };
    struct {
      u32 : 22;
      u32 whip_disabled : 1; // 0x1418:22, bit 22
    };
    struct {
      u32 : 8;
      u32 ignore_phobia : 1; // 0x1418:8, bit 8
    };
    struct {
      u32 : 7;
      u32 dont_target_others_opponent : 1; // 0x1418:7, bit 7
    };
    struct {
      u32 : 10;
      u32 deflect_bolts : 1; // 0x1418:10, bit 10
    };
    struct {
      u32 : 3;
      u32 process_when_deactivated : 1; // 0x1418:3, bit 3
    };
    struct {
      u32 : 17;
      u32 woozy : 1; // 0x1418:17, bit 17
    };
    struct {
      u32 : 9;
      u32 can_be_targetted_by_cable : 1; // 0x1418:9, bit 9
    };
    struct {
      u32 flags1418_0 : 28;  // 0x1418:0
      u32 flag_surface6 : 1; // 0x1418:28
      u32 flags1418_29 : 3;  // 0x1418:29
    };
    struct {
      u32 bits1418 : 21;   // 0x1418:0
      u32 near_techno : 1; // 0x1418:21
      u32 bits1418b : 10;  // 0x1418:22
    };
    struct {
      u32 b1418_0 : 22; // 0x1418:0
      u32 : 1;
      u32 b1418_23 : 9; // 0x1418:23
    };
    struct {
      u32 pad1418 : 24;            // 0x1418:0
      u32 no_object_collision : 1; // 0x1418:24
    };
  };
  union {
    u32 u141c;                    // 0x141c, ResetPlayerAI: 0
    void *can_use_object;         // 0x141c, GameObjectSetCanUse
    GrappleMoveTarget *ai_target; // 0x141c
  };
  union {
    u32 u1420; // 0x1420, ResetPlayerAI: 0
    struct {
      u8 use_action;  // 0x1420, GameObjectSetCanUse
      u8 use_action2; // 0x1421, GameObjectSetCanUse 4th argument
    };
  };
  union {
    u32 u1424;                // 0x1424, ResetPlayerAI: 0
    f32 use_action_parameter; // 0x1424, GameObjectSetCanUse
  };
  u32 u1428;               // 0x1428
  u32 invulnerable_except; // 0x142c, Action_SetInvulnerable hit-type mask
  u32 flags1430;           // 0x1430
  u8 pad_1434[0x1438 - 0x1434];
  f32 f_1438; // 0x1438
  union {
    struct AILOCATOR_s *doomed_escape_locator; // 0x143c
    u32 c143c;                                 // 0x143c
  };
  union {
    struct {
      f32 target_velocity_x; // 0x1440
      u8 pad_1444[0x1448 - 0x1444];
      f32 target_velocity_z; // 0x1448
    };
    NUVEC p1440; // 0x1440
  };
  nuvec_s surface_normal; // 0x144c
  nuvec_s water_normal;   // 0x1458
  union {
    struct {
      f32 facing_x; // 0x1464
      u8 pad_1468[0x146c - 0x1468];
      f32 facing_z; // 0x146c
    };
    NUVEC f1464; // 0x1464
  };
  HeadJoint ovr[3];             // 0x1470
  nuvec_s *target_150c;         // 0x150c
  nuvec_s pos_1510;             // 0x1510
  f32 f151c;                    // 0x151c
  f32 f1520;                    // 0x1520
  f32 bottom1524;               // 0x1524, GetTopBot
  f32 top1528;                  // 0x1528, GetTopBot
  f32 f152c;                    // 0x152c, AddGameObject: 1
  f32 f1530;                    // 0x1530
  f32 f1534;                    // 0x1534
  f32 collision_y_scale;        // 0x1538, GetTopBot
  f32 f153c;                    // 0x153c, ResetAIOverrideCharacter: 0
  f32 death_delay;              // 0x1540
  f32 f1544;                    // 0x1544, ResetAIOverrideCharacter: 0
  f32 f1548;                    // 0x1548, AddGameObject: 2000000
  f32 flicker_time;             // 0x154c
  f32 camera_distance;          // 0x1550, GameObjectToCameraDistances
  f32 shadow_opacity;           // 0x1554
  f32 shadow_radius;            // 0x1558
  f32 hover_height_override;    // 0x155c
  f32 collision_scale_override; // 0x1560
  f32 terrain_impact_speed;     // 0x1564
  f32 anim_speed_mul;           // 0x1568
  u8 pad_156c[0x1570 - 0x156c];
  f32 fall_timer; // 0x1570
  union {
    void *hat;              // 0x1574, LoseHat clears it
    uptr f1574;             // 0x1574
    CHARACTERDATA_s *l1574; // 0x1574
    i32 attract_count;      // 0x1574
  };
  union {
    void *p1578;             // 0x1578
    Unk4d1100Push *push1578; // 0x1578
  };
  CABLE_s *cable157c; // 0x157c
  u32 flags1580;      // 0x1580, 4 = can shoot off screen
  u32 u1584;          // 0x1584, AddGameObject: 1
  union {
    u8 pad18[0x15b0 - 0x1588]; // 0x1588
    struct {
      u32 f_1588;           // 0x1588
      u32 hidden_layers;    // 0x158c
      u8 b1590;             // 0x1590
      i8 prio;              // 0x1591
      u8 route_start_index; // 0x1592
      u8 pad_1593[0x1594 - 0x1593];
      i32 shadow_joint_mask; // 0x1594
      u8 pad_1598[0x159c - 0x1598];
      u16 w159c;             // 0x159c
      i16 shadow_pitch;      // 0x159e
      i16 shadow_roll;       // 0x15a0
      i16 surface_pitch;     // 0x15a2
      i16 surface_roll;      // 0x15a4
      i16 tilt_target_pitch; // 0x15a6
      i16 tilt_target_roll;  // 0x15a8
      u16 a15aa;             // 0x15aa
      u16 f15ac;             // 0x15ac
      char f_15ae;           // 0x15ae
    };
    struct {
      u8 pad_1588[0x159e - 0x1588];
      u16 shadow_pitch_159e;      // 0x159e
      u16 shadow_roll_15a0;       // 0x15a0
      u16 floor_x_rotation;       // 0x15a2
      u16 floor_z_rotation;       // 0x15a4
      u16 tilt_target_pitch_15a6; // 0x15a6
      u16 tilt_target_roll_15a8;  // 0x15a8
    };
  };
  union {
    i16 type15b0; // 0x15b0
    u16 s15b0;    // 0x15b0
  };
  i16 route_character_id; // 0x15b2
  i16 route_item_index;   // 0x15b4
  i16 room;               // 0x15b6, PortalGameObject
  union {
    i16 s15b8;   // 0x15b8, platform id compared with LevSafePlatID
    u16 id_15b8; // 0x15b8
  };
  i16 excluded_platform_id; // 0x15ba
  i16 platform_id;          // 0x15bc, -1 = none (PlatOnOff index)
  union {
    u8 f_15be; // 0x15be
    struct {
      u8 unk15be_bit0 : 1; // 0x15be:0
      u8 unk15be_bit1 : 1; // 0x15be:1
    };
  };
  u8 dont_draw_frames;   // 0x15bf
  u8 contact_count;      // 0x15c0
  u8 b15c1;              // 0x15c1, GameObjectDimensions
  u8 b15c2;              // 0x15c2, AddGameObject: 2
  u8 reflection_enabled; // 0x15c3
  u8 reflection_active;  // 0x15c4
  u8 count;              // 0x15c5
  union {
    u8 hitpoints;     // 0x15c6, max
    i8 max_hitpoints; // 0x15c6
  };
  union {
    i8 current_hp; // 0x15c7
    u8 f15c7;      // 0x15c7
    char c15c7;    // 0x15c7
  };
  u8 player_index_15c8;  // 0x15c8
  u8 attack_override;    // 0x15c9, Action_AttackOpponent
  u8 b15ca;              // 0x15ca, ResetPlayerAI: 0
  u8 b15cb;              // 0x15cb
  u8 b15cc;              // 0x15cc
  u8 route_search_index; // 0x15cd
  i16 safe_platform_id;  // 0x15ce, SetToLastSafePos: -1 = none
  union {
    u32 u15d0;         // 0x15d0
    Ai445Entry *p15d0; // 0x15d0
  };
  f32 f15d4;  // 0x15d4
  uptr f15d8; // 0x15d8
  u8 pad_15dc[0x15e8 - 0x15dc];
  union {
    GameObject_s *opponent; // 0x15e8, Action_SetOpponent
    void *f15e8;            // 0x15e8
    u32 u15e8;              // 0x15e8
  };
  union {
    GameObject_s *last_attacker; // 0x15ec, Condition_BeenHitBy
    void *f15ec;                 // 0x15ec
  };
  u8 pad_15f0[0x15f4 - 0x15f0];
  i32 i15f4; // 0x15f4
  u8 pad_15f8[0x15fc - 0x15f8];
  JPull *pull; // 0x15fc
  i16 s1600;   // 0x1600
  u8 pad_1602[0x1604 - 0x1602];
  f32 ai_elapsed_time;    // 0x1604
  nuvec_s saved_position; // 0x1608
  f32 f1614;              // 0x1614
  union {
    struct GIZFORCE_s *gizforce_target;   // 0x1618
    MoveThrowForce *gizforce_target_1618; // 0x1618
  };
  struct DigUserView_s *dig; // 0x161c
  u8 pad_1620[0x1624 - 0x1620];
  union {
    void *gizforce_target_object;               // 0x1624
    GAMEANIMOBJ_s *gizforce_target_object_1624; // 0x1624
  };
  union {
    struct AITRIGGERSET_s *active_trigger_set; // 0x1628, Action_UseTriggerSet
    void *active_trigger_set_1628;             // 0x1628
  };
  union {
    i16 s162c;        // 0x162c
    u16 default_idle; // 0x162c
  };
  union {
    u8 pad20[0x1648 - 0x162e]; // 0x162e
    struct {
      i16 s0;          // 0x162e
      u16 f_1630;      // 0x1630
      i16 f_1632;      // 0x1632
      i16 weapon_anim; // 0x1634
      u8 pad_1636[0x1638 - 0x1636];
      i16 shoot_anim; // 0x1638
      u8 pad_163a[0x1640 - 0x163a];
      i16 anim_1640;      // 0x1640
      i16 land_animation; // 0x1642
      u16 f_1644;         // 0x1644
    };
    struct {
      u8 pad_162e[0x1630 - 0x162e];
      i16 s1;    // 0x1630
      u16 a1632; // 0x1632
      u8 pad_1634[0x1640 - 0x1634];
      u16 jump_anim; // 0x1640
    };
  };

  void Update();
  void JumpAnimCode();
  f32 Calc();
  iptr run();
};

struct GIZMOBLOWUP_s;
struct Unk5f04d0Inner;
struct nuhspecial_s;
struct Unk5f04d0Inner;
struct Unk5f08a0Type;
// PART_s: +0x30 position, +0x80 vector passed to NuVecMag, +0xd4 owner.
struct PART_s {
  union {
    NUMTX transform; // 0x0
    struct {
      u8 pad0[0x30]; // 0x0
      nuvec_s pos;   // 0x30
    };
  };
  f32 f30[3]; // 0x40
  u8 pad_4c[0x70 - 0x4c];
  nuvec_s prev; // 0x70
  u8 pad_7c[0x80 - 0x7c];
  nuvec_s v80;             // 0x80
  NUVEC collision_min;     // 0x8c
  NUVEC collision_max;     // 0x98
  nuvec_s impact_position; // 0xa4
  nuvec_s impact_normal;   // 0xb0
  nuvec_s src;             // 0xbc
  union {
    struct {
      u8 pad_c8[0xcc - 0xc8];
      i32 fcc; // 0xcc
    };
    nuvec_s dst; // 0xc8
  };
  union {
    GameObject_s *objd4; // 0xd4
    i32 fd4;             // 0xd4
  };
  union {
    void *fd8;    // 0xd8
    char *fd8_d8; // 0xd8
  };
  u8 pad_dc[0xe0 - 0xdc];
  f32 radius;    // 0xe0
  f32 radius_e4; // 0xe4
  u8 pad_e8[0xec - 0xe8];
  f32 f_ec; // 0xec
  u8 pad_f0[0xfc - 0xf0];
  f32 scale_time; // 0xfc
  f32 f100;       // 0x100, ThermalDetonator: beep while in (0, 1)
  union {
    i32 f104;     // 0x104
    f32 f104_104; // 0x104
  };
  u8 pad_108[0x10c - 0x108];
  u32 flags10c;     // 0x10c, KillPart: 0x20000 = owns debris
  i32 pickup_data;  // 0x110
  i32 pickup_flags; // 0x114
  u8 pad_118[0x12c - 0x118];
  u32 f12c; // 0x12c
  u8 pad_130[0x13e - 0x130];
  u16 rotation_y; // 0x13e
  u16 ang;        // 0x140
  i16 type;       // 0x142
  u8 pad_144[0x148 - 0x144];
  union {
    u32 flags148; // 0x148
    u8 state;     // 0x148
  };
  union {
    void *source_special; // 0x14c
    u32 f14c;             // 0x14c
  };
  union {
    struct {
      union {
        struct {
          void *scene; // 0x150
          u32 pad[2];
        } special;          // 0x150
        nuhspecial_s *f150; // 0x150
        i32 special_150;    // 0x150
      };
      u8 pad_15c[0x1ac - 0x15c];
      i32 f1ac; // 0x1ac
      u8 pad_1b0[0x1b4 - 0x1b0];
      union {
        uptr f1b4;      // 0x1b4
        void *f1b4_1b4; // 0x1b4
      };
      void (*deflect_callback)(struct PART_s *part);          // 0x1b8
      void *f1bc;                                             // 0x1bc
      i32 f_1c0;                                              // 0x1c0
      void (*kill_callback)(struct PART_s *part, i32 reason); // 0x1c4
      u8 pad_1c8[0x1d0 - 0x1c8];
      void (*stop_callback)(struct PART_s *part); // 0x1d0
      u8 pad_1d4[0x1d8 - 0x1d4];
      u32 f1d8; // 0x1d8
      u8 pad_1dc[0x1e0 - 0x1dc];
      void *debris_key;       // 0x1e0
      i32 *lighting_template; // 0x1e4
      u8 pad_1e8[0x1fc - 0x1e8];
      i32 kill_effect; // 0x1fc
      u8 pad_200[0x20c - 0x200];
      union {
        f32 kill_effect_scale; // 0x20c
        u16 f20c;              // 0x20c
      };
      i32 f210;   // 0x210
      u16 damage; // 0x214
      union {
        i8 force_player_mask; // 0x216
        u8 b216;              // 0x216
      };
      i8 hostility; // 0x217
      u8 pad_218[0x219 - 0x218];
      u8 surface219; // 0x219, terrain surface hit (0x1c = kill)
      u8 state21a;   // 0x21a
    };
    u8 special_150_[0x21a - 0x150]; // 0x150
  };
  f32 f21c; // 0x21c
  union {
    GIZMOBLOWUP_s *carried_blowup; // 0x220
    void *blowup;                  // 0x220
    i32 f220;                      // 0x220
  };
  f32 f_224; // 0x224
  union {
    i32 force_flags; // 0x228
    uptr f228;       // 0x228
    f32 f228_228;    // 0x228
  };
  f32 reflection_height; // 0x22c
  union {
    struct {
      union {
        f32 f230;     // 0x230
        i32 f230_230; // 0x230
      };
      i32 f234; // 0x234
    };
    u32 f230_230_[2]; // 0x230
  };
  iptr f238; // 0x238
  u8 kind;   // 0x23c
  u8 f23d;   // 0x23d
  u8 pad_23e[0x240 - 0x23e];
  uptr f240; // 0x240
  union {
    Unk5f04d0Inner *type_244; // 0x244
    Unk5f08a0Type *type_244_; // 0x244
    void *type_244__;         // 0x244
  };
  f32 f248; // 0x248
  u8 pad_24c[0x250 - 0x24c];
};

// GLOBAL: LEGOBATMAN 0x00ab364c
extern GameObject_s *Obj;
// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
