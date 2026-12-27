#pragma once

// Variables of menu_unk.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

// GLOBAL: LEGOBATMAN 0x0099e3a8
extern void (*drawslotinfofn)(f32, f32, i32, i32);

struct MENU_s;
// GLOBAL: LEGOBATMAN 0x0099e3ac
extern void (*drawslotsfn)(struct MENU_s *, f32);

// GLOBAL: LEGOBATMAN 0x0099e3b0
extern void (*headerdrawfn)(void);
