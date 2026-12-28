#pragma once

// Variables of gamemenuall.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

// GLOBAL: LEGOBATMAN 0x0099e3a8
extern void (*drawslotinfofn)(f32, f32, i32, i32);

struct MENU_s;
// GLOBAL: LEGOBATMAN 0x0099e3ac
extern void (*drawslotsfn)(struct MENU_s *, f32);

// GLOBAL: LEGOBATMAN 0x0099e3b0
extern void (*headerdrawfn)(void);

// Variables of gamemenuall.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

// GLOBAL: LEGOBATMAN 0x0099f030
extern char *TextInputButtonGlyphs[12];

// GLOBAL: LEGOBATMAN 0x0099f060
extern char *TextInputAxisGlyphs[4];

// GLOBAL: LEGOBATMAN 0x0099f120
extern char g_getbutton_buf[80];

struct GAMEMENU_s;
// GLOBAL: LEGOBATMAN 0x00ad69d0
extern GAMEMENU_s GameMenu[10];
