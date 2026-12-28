#pragma once

// The character customiser of the Batcave (Mac: Customiser, CustomiserInternal;
// their methods' names are the Mac symbols'). The fields' names are made up,
// and those not understood are named after their offsets.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nuvuvectype.h"
#include "anim_unk.h"

struct nuvec_s;
struct Unk672870Al;

enum MenuItemType {
  MENUITEM_HAT,
  MENUITEM_HAIR,
  MENUITEM_HEAD,
  MENUITEM_WEAPON,
  MENUITEM_SPECIAL,
  MENUITEM_ARMS,
  MENUITEM_HANDS,
  MENUITEM_CAPE,
  MENUITEM_BODY,
  MENUITEM_UNDERPANTS,
  MENUITEM_LEGS,
  MENUITEM_RANDOM,
  MENUITEM_NAME,
  MENUITEM_SWAP,
  MENUITEM_TEST,
  MENUITEM_EXIT,
  MENUITEM_NONE
};

struct CustomPiece00610360;
struct CustomPiece00610360;
struct CustomPiece00610360;
struct Cat006111a0;
struct CustomPiece00610360;
struct CustomPiece00610360;
struct Special006118e0;
struct Cat006111a0;
struct CustomPiece00610360;
struct CustomPiece00610360;
struct CustomPiece00610360;
struct Cat006111a0;
struct Cat006111a0;
struct CustomPiece00610360;
struct Special006118e0;
struct CustomPiece00610360;
struct CustomSet00963510;
// What Configure reads; only what the methods of CustomiserInternal use.
struct CustomiserData {
  union {
    Cat006111a0 *cats[11]; // 0x0
    Cat006111a0 *categories[11]; // 0x0
    Cat006111a0 *cats_0[11]; // 0x0
    Cat006111a0 *slots[11]; // 0x0
    CustomSet00963510 *categories_0[11]; // 0x0
  };
  union {
    void *pieces[11]; // 0x2c, by set
    CustomPiece00610360 *t2c; // 0x2c
    struct {
      CustomPiece00610360 *t[1]; // 0x2c
      CustomPiece00610360 *t30; // 0x30
      CustomPiece00610360 *t34; // 0x34
      Special006118e0 *items; // 0x38
    };
    CustomPiece00610360 *tab[11]; // 0x2c
    CustomPiece00610360 *sets[11]; // 0x2c
    CustomPiece00610360 *sets_2c[11]; // 0x2c
    char *tbl[11]; // 0x2c
    CustomPiece00610360 *sets_2c_[11]; // 0x2c
    CustomPiece00610360 *sets_2c__[11]; // 0x2c
    CustomPiece00610360 *piece_sets[11]; // 0x2c
    CustomPiece00610360 *sets_2c___[11]; // 0x2c
    struct {
      u8 pad_2c[0x38 - 0x2c];
      Special006118e0 *specials; // 0x38
    };
    CustomPiece00610360 *piece_sets_2c[11]; // 0x2c
  };
  i32 counts[11]; // 0x58
  union {
    i16 ids[2]; // 0x84, the two characters
    i16 a; // 0x84
    struct {
      u16 f84; // 0x84
      i16 b; // 0x86
    };
  };
  union {
    ANIMPACKET_s animation_packets[2]; // 0x88
    char anim[2][0x48]; // 0x88
  };
  i32 texture_ids[2][11]; // 0x118
  i8 locator_indices[12]; // 0x170
  union {
    u8 ids_17c[11]; // 0x17c
    i8 layer_indices[12]; // 0x17c
  };
  f32 mtx[40][16]; // 0x188
  u8 animation_state[2]; // 0xb88
  u8 pad_b8a[0xb8c - 0xb8a];
  f32 f_b8c[2]; // 0xb8c
  u8 pad_b94[0xda4 - 0xb94];
  i16 default_pieces[2][12]; // 0xda4
  f32 vx[11]; // 0xdd4
  f32 vy[11]; // 0xe00
  f32 vz[11]; // 0xe2c
};

struct CustomPieceAnim;

struct CustomiserTestDrive { // size 0x60
  i32 model;                 // 0x00, what the player was before
  char pad4[0x10 - 4];
  f32 position[4]; // 0x10
  i32 angle;       // 0x20
  i32 left_spot;   // 0x24
  f32 time;        // 0x28
  f32 leave_time;  // 0x2c, how long the way back has taken
  f32 pos[4];      // 0x30
  f32 from[4];     // 0x40
  i32 yaw;         // 0x50
  i32 from_yaw;    // 0x54
  char pad58[0x60 - 0x58];
};

class CustomiserInternal { // size 0x264
public:
  CustomiserInternal();
  void ResetCustomPieceAnim(CustomPieceAnim *anim);
  void UpdateCustomPieceAnim(CustomPieceAnim *anim, u16 minimum, u16 maximum);
  void PieceConfig(struct Out00672220 *piece, struct Obj00672220 *parser);
  i32 IsPieceCharacterAvailable(struct Entry672270 *piece);
  u32 GetPartsExtraLayerBits(u16 *idx, i32 sel, i32 unused, i32 mode);
  i32 MenuVisibleItemType(i32 n) const;
  i32 MenuVisibleItemCount() const;
  i32 GetCharacterPlayerId(i32 character);
  i32 IsInTestDriveLeaveTransition(i32 character) const;
  void MenuSetCurrentItemType(i32 character, i32 type);
  i32 MenuGetCurrentItemType(i32 character);
  void MenuUpdateTurntable(i32 character);
  char *MenuGetItemName(MenuItemType type);
  void MenuGetCameraToItemAxes(Unk672870Al *pos, Unk672870Al *fwd,
                               Unk672870Al *right, Unk672870Al *up);
  void MenuDrawCurrentItemWidget(Unk672870Al *pos, f32 value, i32 type);
  void GetActiveWeirdoIndex(i32 *index, i32 *count);
  i32 GetNextMode(i32 character);
  i32 IsPieceLoaded(i32 set, i32 piece);
  i32 IsPieceUnlocked(struct Unk672c00View *piece);
  i32 FindSetFromName(char *name);
  i32 IsPieceAvailable(i32 set, i32 piece);
  i32 NextPiece(i32 start, i32 set, i32 step);
  i32 GetCharacterIcon(i32 character);
  void UpdateTestDriveLeaveTransition(f32 dt, i32 character);
  void TestDriveModeLeave(i32 character, i32 transition);
  void MenuInitialise();
  void MenuDrawItem(nuvec_s *pos, f32 scale, i32 type, i32 character);
  void MenuDrawNames();
  void MenuDrawTurntable(i32 character);
  void RandomizeCharacter(i32 character);
  void SignalSelectMenu(i32 character);
  void SignalCycleMenu(i32 character, i32 step);
  void SignalCyclePart(i32 character, i32 step);
  void MenuProcessInput();
  void TestDriveModeEnter(i32 character);

  CustomiserData *GetData() { return data; }
  i32 GetOption(i32 i) const {
    if (f6c[i] == 0.0f) {
      return f4c[i];
    }
    return MENUITEM_NONE;
  }

  u8 *saved;            // 0x000, the settings as last saved
  CustomiserData *data; // 0x004
  i32 mode[2];          // 0x008
  f32 f10;
  f32 f14;
  f32 f18[2];
  f32 f20;
  f32 f24;
  f32 f28;
  i32 f2c[2];
  i32 f34;
  f32 f38[2];
  i32 f40[2];
  i32 menu_active; // 0x048
  i32 f4c[2];      // the item each character's menu is on
  f32 menu_target[2];
  f32 f5c[2];
  f32 menu_position[2];
  f32 f6c[2];
  f32 f74[2];
  i32 swapped;                       // 0x07c
  i32 visible[16];                   // 0x080, by MenuItemType
  i32 fc0[2];                        //
  i32 fc8[2];                        //
  f32 mtx[2][16];                    // 0x0d0
  _vuv_s f150[2];                    //
  i32 angles[2][3];                  // 0x170
  f32 f188[2];                       //
  CustomiserTestDrive test_drive[2]; // 0x190
  struct numtl_s *solid_mtl;         // 0x250
  u32 material_buffer_start;         // 0x254
  u32 material_buffer;               // 0x258
  u32 material_buffer_end;           // 0x25c
  i32 reload_state;                  // 0x260
};

// GLOBAL: LEGOBATMAN 0x00acad30
extern CustomiserInternal g_customiserInternal; // Customiser::m_oInternal
