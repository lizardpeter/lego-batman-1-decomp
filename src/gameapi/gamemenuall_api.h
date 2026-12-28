#pragma once
// What other files use of gameapi/gamemenuall.cpp.

#include "../nu2api/nucore/common.h"

struct MENU_s;

extern "C" void MenuRememberCursor(MENU_s *menu);
extern "C" MENU_s *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);

struct numtx_s;
struct vufnt_s;

extern "C" i32 TriggerAutoSave(void);
extern "C" void Text3DStringEncodeEx(u8 *source, u16 *destination,
                                     vufnt_s *font);
extern "C" void Text3DStringEncode(char *source, u16 *destination);
extern "C" void TextRegisterButtonMapFn(iptr v);
extern "C" void TextDecode(char *text, u8 *destination);
extern "C" void MatrixText(void *font, u8 *text, f32 x, f32 y, f32 z,
                           f32 x_scale, f32 y_scale, u32 alignment, u32 colour,
                           numtx_s *matrix, i32 camera_relative);
extern "C" char *getbutton(i32 ctrl, iptr pad0, iptr pad1);
void _DrawMenuEntryEx(MENU_s *menu, char *text, u8 alpha);
extern "C" void _UCToString(i32 code, char *destination);
void Unk_006c8d20(...);
void Unk_006c8d40(...);
void Unk_006c8d50(...);
extern "C" vufnt_s *LoadButtonFont(char *path, char *name, variptr_u *buf,
                                   variptr_u *buf_end, i32 option);
