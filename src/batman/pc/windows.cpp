// batman/pc/windows.cpp (leaked __FILE__ ".\windows.cpp", anchor 0x00527d60).

#include "windows_api.h"

#include "../../nu2api/nucore/common.h"
#include "../cd3dinput.h"
#include <objbase.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include <dbt.h>

#include "../../nu2api/nu3d/numtl.h"
#include "../../nu2api/nu3d/numtl_unk_api.h"
#include "../../nu2api/nu3d/unk_006f3b70_api.h"
#include "../../nu2api/nucore/numem_unk_api.h"
#include "../../nu2api/nucore/nupad_gen_api.h"
#include "../../nu2api/nuvp_unk_api.h"
#include "../unk_004aed90_api.h"
#include "../unk_005262c0_api.h"
#include "d3dCore.h"

struct CURSORTEX_s {
  u8 pad0[0x74];
  void *bits; // 0x74
  i32 size;   // 0x78
  u8 pad7c[0x80 - 0x7c];
};

// GLOBAL: LEGOBATMAN 0x0094d3c8
i32 g_mouseCursorTid = -1; // -1 until created
// GLOBAL: LEGOBATMAN 0x0094c320
u8 g_mouseCursorBits[0x1080] = {
    68,  68,  83,  32,  124, 0,   0,   0,   7,   16,  8, 0, 64, 0,  0, 0,
    64,  0,   0,   0,   0,   16,  0,   0,   0,   0,   0, 0, 0,  0,  0, 0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,  0, 0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,  0, 0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 32, 0,  0, 0,
    4,   0,   0,   0,   68,  88,  84,  53,  0,   0,   0, 0, 0,  0,  0, 0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  16, 0, 0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,  0, 0,
    10,  185, 182, 109, 219, 54,  100, 47,  255, 255, 0, 0, 0,  0,  0, 0,
    6,   121, 182, 109, 219, 128, 221, 1,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   73,  146, 36,  64,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    18,  203, 182, 98,  171, 54,  104, 99,  255, 255, 0, 0, 0,  0,  0, 0,
    236, 63,  163, 35,  137, 19,  80,  1,   255, 255, 0, 0, 0,  0,  0, 0,
    243, 3,   79,  66,  255, 26,  11,  104, 255, 255, 0, 0, 0,  0,  0, 0,
    151, 0,   73,  242, 36,  245, 131, 213, 255, 255, 0, 0, 0,  0,  0, 0,
    8,   15,  182, 109, 219, 176, 157, 217, 255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    8,   74,  182, 98,  131, 54,  104, 99,  255, 255, 0, 0, 0,  0,  0, 0,
    244, 64,  166, 240, 14,  49,  149, 119, 255, 255, 0, 0, 0,  0,  0, 0,
    254, 221, 146, 40,  73,  20,  16,  2,   255, 255, 0, 0, 0,  0,  0, 0,
    254, 109, 163, 3,   109, 0,   4,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    250, 24,  126, 178, 250, 218, 8,   64,  255, 255, 0, 0, 0,  0,  0, 0,
    5,   183, 128, 45,  0,   156, 144, 114, 255, 255, 0, 0, 0,  0,  0, 0,
    45,  0,   73,  146, 36,  127, 130, 254, 255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    23,  0,   201, 145, 24,  201, 151, 156, 255, 255, 0, 0, 0,  0,  0, 0,
    162, 24,  239, 112, 83,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    250, 150, 20,  96,  10,  239, 16,  83,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 248, 144, 52,  1,   28,  16,  1,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 251, 120, 131, 118, 0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    254, 137, 90,  15,  104, 0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    249, 44,  125, 50,  214, 144, 6,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    213, 7,   73,  226, 39,  171, 15,  173, 255, 255, 0, 0, 0,  0,  0, 0,
    76,  1,   73,  146, 36,  78,  2,   250, 255, 255, 0, 0, 0,  0,  0, 0,
    4,   0,   73,  242, 39,  127, 178, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   11,  192, 2,   136, 128, 6,   64,  255, 255, 0, 0, 0,  0,  0, 0,
    83,  7,   247, 16,  87,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    221, 83,  166, 240, 78,  49,  149, 119, 255, 255, 0, 0, 0,  0,  0, 0,
    254, 215, 20,  80,  1,   159, 144, 10,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 248, 156, 2,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    189, 252, 237, 240, 164, 255, 255, 255, 255, 255, 0, 0, 0,  0,  0, 0,
    250, 50,  236, 163, 177, 128, 4,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    223, 3,   79,  82,  63,  98,  13,  104, 255, 255, 0, 0, 0,  0,  0, 0,
    112, 0,   73,  146, 36,  125, 130, 213, 255, 255, 0, 0, 0,  0,  0, 0,
    10,  0,   73,  226, 39,  78,  130, 252, 255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   73,  144, 4,   73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    36,  0,   55,  113, 87,  185, 153, 187, 255, 255, 0, 0, 0,  0,  0, 0,
    162, 35,  239, 112, 83,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    255, 151, 157, 96,  74,  239, 20,  83,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 251, 3,   112, 0,   31,  144, 1,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 246, 128, 2,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 218, 18,  3,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    252, 95,  172, 3,   173, 0,   4,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    253, 6,   127, 66,  255, 26,  11,  105, 255, 255, 0, 0, 0,  0,  0, 0,
    150, 3,   73,  242, 36,  244, 3,   209, 255, 255, 0, 0, 0,  0,  0, 0,
    1,   25,  176, 13,  219, 182, 157, 9,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    12,  0,   57,  145, 123, 185, 153, 252, 255, 255, 0, 0, 0,  0,  0, 0,
    84,  8,   239, 112, 83,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    222, 87,  166, 240, 14,  49,  149, 119, 255, 255, 0, 0, 0,  0,  0, 0,
    213, 252, 205, 207, 252, 107, 14,  230, 255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    240, 254, 47,  241, 228, 79,  242, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    123, 251, 229, 144, 148, 73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    236, 24,  126, 50,  250, 208, 8,   64,  255, 255, 0, 0, 0,  0,  0, 0,
    182, 2,   73,  242, 39,  172, 15,  209, 255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   73,  144, 4,   73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    37,  1,   55,  241, 123, 185, 153, 188, 255, 255, 0, 0, 0,  0,  0, 0,
    165, 34,  239, 112, 83,  113, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    255, 153, 157, 96,  10,  239, 20,  115, 255, 255, 0, 0, 0,  0,  0, 0,
    255, 247, 0,   0,   0,   4,   16,  0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 254, 0,   0,   0,   0,   130, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 221, 0,   0,   0,   128, 6,   54,  255, 255, 0, 0, 0,  0,  0, 0,
    245, 120, 0,   0,   64,  208, 56,  250, 255, 255, 0, 0, 0,  0,  0, 0,
    212, 32,  144, 12,  201, 35,  95,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    10,  0,   185, 145, 123, 137, 157, 216, 255, 255, 0, 0, 0,  0,  0, 0,
    86,  6,   239, 112, 83,  113, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    221, 68,  165, 96,  14,  47,  21,  115, 255, 255, 0, 0, 0,  0,  0, 0,
    254, 211, 3,   64,  1,   29,  16,  10,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 253, 0,   0,   0,   128, 13,  196, 255, 255, 0, 0, 0,  0,  0, 0,
    255, 212, 0,   0,   0,   128, 6,   49,  255, 255, 0, 0, 0,  0,  0, 0,
    254, 138, 128, 4,   105, 26,  93,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    236, 60,  144, 166, 177, 172, 239, 63,  255, 255, 0, 0, 0,  0,  0, 0,
    24,  161, 41,  199, 77,  147, 32,  0,   255, 255, 0, 0, 0,  0,  0, 0,
    59,  2,   24,  79,  59,  254, 243, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   73,  144, 4,   73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    40,  1,   119, 241, 119, 185, 153, 188, 255, 255, 0, 0, 0,  0,  0, 0,
    169, 29,  238, 240, 82,  119, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    252, 154, 157, 96,  10,  239, 20,  83,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 247, 2,   48,  1,   21,  16,  1,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 254, 0,   0,   0,   0,   2,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    184, 251, 127, 242, 164, 79,  151, 14,  255, 255, 0, 0, 0,  0,  0, 0,
    242, 56,  208, 166, 177, 172, 95,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    145, 22,  208, 56,  214, 245, 255, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    73,  11,  16,  187, 250, 254, 243, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    28,  1,   32,  205, 250, 254, 243, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    5,   0,   232, 211, 38,  79,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    12,  0,   57,  145, 155, 249, 153, 164, 255, 255, 0, 0, 0,  0,  0, 0,
    87,  6,   239, 112, 83,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    214, 70,  157, 96,  10,  239, 20,  83,  255, 255, 0, 0, 0,  0,  0, 0,
    254, 214, 19,  64,  1,   30,  16,  2,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    237, 255, 73,  146, 164, 73,  152, 84,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 91,  16,  171, 213, 162, 191, 58,  255, 255, 0, 0, 0,  0,  0, 0,
    109, 17,  88,  189, 250, 244, 83,  39,  255, 255, 0, 0, 0,  0,  0, 0,
    28,  1,   24,  59,  214, 245, 239, 63,  255, 255, 0, 0, 0,  0,  0, 0,
    13,  0,   24,  221, 250, 254, 255, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    2,   0,   112, 130, 36,  73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   73,  144, 36,  73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    37,  0,   55,  145, 87,  185, 153, 188, 255, 255, 0, 0, 0,  0,  0, 0,
    170, 34,  238, 112, 83,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    245, 137, 20,  208, 9,   166, 240, 78,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 250, 3,   48,  0,   4,   150, 141, 255, 255, 0, 0, 0,  0,  0, 0,
    255, 178, 128, 8,   172, 16,  173, 53,  255, 255, 0, 0, 0,  0,  0, 0,
    194, 51,  88,  47,  250, 235, 67,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    47,  4,   160, 15,  250, 171, 83,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    6,   0,   152, 211, 39,  125, 226, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    2,   8,   198, 98,  139, 54,  100, 67,  255, 255, 0, 0, 0,  0,  0, 0,
    11,  97,  26,  3,   173, 144, 8,   104, 255, 255, 0, 0, 0,  0,  0, 0,
    227, 91,  166, 240, 78,  49,  149, 119, 255, 255, 0, 0, 0,  0,  0, 0,
    253, 215, 3,   64,  65,  222, 150, 214, 255, 255, 0, 0, 0,  0,  0, 0,
    232, 105, 192, 10,  209, 88,  47,  58,  255, 255, 0, 0, 0,  0,  0, 0,
    112, 19,  88,  47,  250, 235, 67,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    22,  0,   160, 175, 250, 244, 211, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   72,  146, 36,  73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   73,  144, 36,  73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    34,  1,   49,  145, 87,  185, 153, 188, 255, 255, 0, 0, 0,  0,  0, 0,
    171, 37,  239, 112, 83,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    217, 144, 3,   64,  105, 230, 26,  251, 255, 255, 0, 0, 0,  0,  0, 0,
    198, 43,  24,  45,  246, 171, 79,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    58,  6,   160, 191, 62,  252, 211, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    7,   0,   224, 67,  39,  125, 242, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   8,   214, 98,  168, 182, 104, 91,  255, 255, 0, 0, 0,  0,  0, 0,
    90,  4,   239, 112, 83,  49,  149, 187, 255, 255, 0, 0, 0,  0,  0, 0,
    153, 49,  19,  196, 109, 220, 152, 63,  255, 255, 0, 0, 0,  0,  0, 0,
    102, 5,   88,  45,  246, 162, 95,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    17,  1,   232, 67,  63,  124, 226, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255};
struct numtl_s;
// GLOBAL: LEGOBATMAN 0x009d1368
numtl_s *g_mouseCursorMtl;
struct nunativetex_s;

// FUNCTION: LEGOBATMAN 0x00527d60
void PCCreateMouseCursorMaterial() {
  if (g_mouseCursorTid == -1) {
    CURSORTEX_s *tex = (CURSORTEX_s *)NuMemAllocFn(0x80, __FILE__, 0x679);
    memset(tex, 0, 0x80);
    tex->bits = g_mouseCursorBits;
    tex->size = 0x1080;
    g_mouseCursorTid = NuTexCreateNative((nunativetex_s *)tex);
  }
  g_mouseCursorMtl = NuMtlCreate(1);
  g_mouseCursorMtl->diffuse_r = 1.0f;
  g_mouseCursorMtl->diffuse_g = 1.0f;
  g_mouseCursorMtl->diffuse_b = 1.0f;
  g_mouseCursorMtl->attribs.cull_mode = 2;
  g_mouseCursorMtl->attribs.z_mode = 3;
  g_mouseCursorMtl->opacity = 1.0f;
  g_mouseCursorMtl->attribs.alpha_mode = 1;
  g_mouseCursorMtl->attribs.vertex_colour = 1;
  g_mouseCursorMtl->tex_id = g_mouseCursorTid;
  NuMtlUpdate(g_mouseCursorMtl);
}

extern "C" f32 PcInputMouseX(void);
extern "C" f32 PcInputMouseY(void);
f32 PcInputAspectRatio(void);
extern f32 NuTimeBarSlotWidth;
extern i32 NuPrimCSPos;
extern i32 NuPrimCoordSystemStack[];

// FUNCTION: LEGOBATMAN 0x00527e40
extern "C" void PCRenderMouseCursor(f32 size) {
  f32 x = PcInputMouseX();
  f32 y = PcInputMouseY();
  f32 width;
  size = (f32)(size * (f64)0.025f);
  width = size / PcInputAspectRatio();
  ++NuPrimCSPos;
  FUN_006ef3d0(2);
  NuRndrRectUV2dNoScale(x, y, 0.0f, width, size, 0.0f, 0.0f, 1.0f, 1.0f, -1,
                        g_mouseCursorMtl);
  FUN_006ef3d0(NuPrimCoordSystemStack[--NuPrimCSPos]);
}

// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x00527ef0
extern "C" const char *GetPCStartupMessage(void) { return NULL; }

struct PcSettings {
  void FUN_00524330();
};
// GLOBAL: LEGOBATMAN 0x0094bc40
extern PcSettings g_PCSettings;
// GLOBAL: LEGOBATMAN 0x00ad31c4
extern HWND g_hwnd_0ad31c4;
// GLOBAL: LEGOBATMAN 0x009d1380
extern u32 g_pcScreenSaverEnabled;
struct PC_STICKYKEYS {
  u32 cbSize;
  u32 dwFlags;
};
struct PC_FILTERKEYS {
  u32 cbSize;
  u32 dwFlags;
  u32 iWaitMSec;
  u32 iDelayMSec;
  u32 iRepeatMSec;
  u32 iBounceMSec;
};
struct tagSTICKYKEYS;
extern tagSTICKYKEYS PcStickyKeys;
struct tagTOGGLEKEYS;
extern tagTOGGLEKEYS PcToggleKeys;
struct tagFILTERKEYS;
extern tagFILTERKEYS PcFilterKeys;
void NudxFw_ReleaseThumbnailScreenshotData();
void NuRndrShutdown_00528ea0(void);
void PcDestroyPlatform(void);
void RelaunchMediaCenterIfNecessary();

// FUNCTION: LEGOBATMAN 0x00527f00
extern "C" __declspec(noinline) void FUN_00527f00(void) {
  g_PCSettings.FUN_00524330();
  DestroyWindow(g_hwnd_0ad31c4);
  NudxFw_ReleaseThumbnailScreenshotData();
  NuRndrShutdown_00528ea0();
  PcDestroyPlatform();
  CoUninitialize();
  SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, g_pcScreenSaverEnabled, 0,
                        SPIF_SENDCHANGE);
  SystemParametersInfoA(SPI_SETSTICKYKEYS,
                        sizeof((*(PC_STICKYKEYS *)&PcStickyKeys)),
                        (PC_STICKYKEYS *)&PcStickyKeys, 0);
  SystemParametersInfoA(SPI_SETTOGGLEKEYS,
                        sizeof((*(PC_STICKYKEYS *)&PcToggleKeys)),
                        (PC_STICKYKEYS *)&PcToggleKeys, 0);
  SystemParametersInfoA(SPI_SETFILTERKEYS,
                        sizeof((*(PC_FILTERKEYS *)&PcFilterKeys)),
                        (PC_FILTERKEYS *)&PcFilterKeys, 0);
  RelaunchMediaCenterIfNecessary();
  SetThreadExecutionState(ES_CONTINUOUS);
}

struct HINSTANCE__;
HINSTANCE__ *g_unk00ad31c0;
i32 g_unk00ad31c8;
extern void *g_unk0094d3f4;
extern char *g_unk009d11a0[];
extern "C" void SetAccessibility(u8 restore);
extern "C" i32 PcPlatformPolicy(u8 report_error);
extern "C" void CpuDetectFeatures(void);
extern "C" void Hub_ResetPanel(void);
extern void *(__stdcall *g_fn_02a17908)(i32);
extern void(__stdcall *g_fn_02a17904)(void *);
extern void(__stdcall *g_fn_02a17d80)(i32, i32);

// FUNCTION: LEGOBATMAN 0x00527f80
extern "C" i32 __stdcall FUN_00527f80(void *hinst, void *prev, char *cmdline,
                                      i32 ncmdshow) {
  (*(void **)&g_unk00ad31c0) = hinst;
  g_unk00ad31c8 = ncmdshow;
  SystemParametersInfoA(SPI_GETSTICKYKEYS,
                        sizeof((*(PC_STICKYKEYS *)&PcStickyKeys)),
                        (PC_STICKYKEYS *)&PcStickyKeys, 0);
  SystemParametersInfoA(SPI_GETTOGGLEKEYS,
                        sizeof((*(PC_STICKYKEYS *)&PcToggleKeys)),
                        (PC_STICKYKEYS *)&PcToggleKeys, 0);
  SystemParametersInfoA(SPI_GETFILTERKEYS,
                        sizeof((*(PC_FILTERKEYS *)&PcFilterKeys)),
                        (PC_FILTERKEYS *)&PcFilterKeys, 0);
  SetAccessibility(0);
  SystemParametersInfoA(SPI_GETSCREENSAVEACTIVE, 0, &g_pcScreenSaverEnabled,
                        SPIF_SENDCHANGE);
  SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, 0, 0, SPIF_SENDCHANGE);
  SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED |
                          ES_DISPLAY_REQUIRED);
  CpuDetectFeatures();
  g_fn_02a17d80(0, 2);
  NuLanguageSet(2);
  NuPCProcessCommandLineArguments(cmdline);
  if ((u8)PcPlatformPolicy(1)) {
    g_fn_02a17904(g_fn_02a17908(1));
    Batte_main((i32)g_unk0094d3f4, (char **)((char *)&g_unk009d11a0));
  }
  FUN_00527f00();
  return 0;
}

extern "C" void FUN_00527f00(void);
// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x00528050
extern "C" void PcQuitToWindows(void) {
  FUN_00527f00();
  exit(0);
}

typedef i32(__cdecl *PcWindowCallback)(HWND hwnd, u32 msg, u32 wparam,
                                       u32 lparam, i32 *handled);
// GLOBAL: LEGOBATMAN 0x009d10e8
extern PcWindowCallback g_pcWindowCallbacks[];
// GLOBAL: LEGOBATMAN 0x009d137c
extern i32 g_pcWindowCallbackCount;
// GLOBAL: LEGOBATMAN 0x00ad31bc
extern i32 g_unk00ad31bc;
// GLOBAL: LEGOBATMAN 0x0094d3a0
i32 g_unk0094d3a0 = 1;
// GLOBAL: LEGOBATMAN 0x0094d3b0
i32 g_unk0094d3b0 = 1;
// GLOBAL: LEGOBATMAN 0x009d1360
extern i32 g_pcClientX;
// GLOBAL: LEGOBATMAN 0x009d1364
extern i32 g_pcClientY;
// GLOBAL: LEGOBATMAN 0x0094d3c0
u32 g_unk0094d3c0 = 800;
// GLOBAL: LEGOBATMAN 0x0094d3c4
u32 g_unk0094d3c4 = 600;
// GLOBAL: LEGOBATMAN 0x0094c054
extern i32 g_unk0094c054;
// GLOBAL: LEGOBATMAN 0x0094c058
extern i32 g_unk0094c058;
// GLOBAL: LEGOBATMAN 0x009d1358
extern f32 g_pcMouseX;
// GLOBAL: LEGOBATMAN 0x009d135c
extern f32 g_pcMouseY;
// GLOBAL: LEGOBATMAN 0x009d1370
extern i32 g_unk009d1370;
// GLOBAL: LEGOBATMAN 0x009d1170
extern HCURSOR g_unk009d1170;
// GLOBAL: LEGOBATMAN 0x00850fe4
extern f32 g_unk00850fe4;
i32 FUN_0052fee0();
extern "C" i32 PCDeviceShowCursor(i32 show);
extern "C" void PcKeyUp(i32 scan_code);
extern "C" void PcKeyDown(i32 scan_code);

// FUNCTION: LEGOBATMAN 0x00528060
LRESULT CALLBACK FUN_00528060(HWND hwnd, UINT msg, WPARAM wparam,
                              LPARAM lparam) {
  for (i32 i = 0; i < g_pcWindowCallbackCount; i++) {
    i32 handled = 0;
    i32 r = g_pcWindowCallbacks[i](hwnd, msg, wparam, lparam, &handled);
    if (handled != 0) {
      return r;
    }
  }
  switch (msg) {
  case WM_KILLFOCUS:
    g_unk0094d3a0 = 0;
    return 0;
  case WM_MOVE: {
    u32 w = (u16)lparam;
    u32 h = (u32)lparam >> 16;
    g_pcClientX = w;
    g_pcClientY = h;
  }
    return 0;
  case WM_SIZE: {
    u32 w = (u16)lparam;
    u32 h = (u32)lparam >> 16;
    g_unk0094d3c0 = w;
    g_unk0094d3c4 = h;
    g_unk0094c054 = w;
    g_unk0094c058 = h;
  }
    return 0;
  case WM_DESTROY:
    g_unk00ad31bc = 1;
    PostQuitMessage(0);
    return 0;
  case WM_CLOSE:
    g_unk00ad31bc = 1;
    FUN_00527f00();
    exit(0);
  case WM_ACTIVATEAPP:
    if (wparam == 0) {
      wparam = 0;
    } else {
      wparam = 1;
    }
  case WM_ACTIVATE:
    if ((u16)wparam != 0) {
      g_unk0094d3a0 = 1;
      if (FUN_0052fee0()) {
        return 0;
      }
      if (g_unk009d1370 == 1) {
        SetCursor(g_unk009d1170);
        PCDeviceShowCursor(1);
        return 0;
      }
      SetCursor(0);
      PCDeviceShowCursor(0);
      return 0;
    }
    g_unk0094d3a0 = 0;
    return 0;
  case WM_SETCURSOR:
    if (FUN_0052fee0()) {
      return 0;
    }
    if (g_unk009d1370 == 1) {
      SetCursor(g_unk009d1170);
      PCDeviceShowCursor(1);
      return 0;
    }
    SetCursor(0);
    PCDeviceShowCursor(0);
    return 0;
  case WM_KEYUP:
    PcKeyUp((i32)(((i32)lparam >> 1 & 0xff80ffff) | lparam) >> 16 & 0xff);
    return 0;
  case WM_KEYDOWN:
    PcKeyDown((i32)(((i32)lparam >> 1 & 0xff80ffff) | lparam) >> 16 & 0xff);
    return 0;
  default:
    return DefWindowProcA(hwnd, msg, wparam, lparam);
  case WM_IME_SETCONTEXT:
    return DefWindowProcA(hwnd, WM_IME_SETCONTEXT, wparam, 0);
  case WM_DEVICECHANGE:
    if (wparam == DBT_DEVNODES_CHANGED || wparam == DBT_DEVICEARRIVAL) {
      nu_keyboard_owner.ResetDetectionTimer(2.0f, 3);
    }
  case WM_SYSKEYDOWN:
    return 1;
  case WM_MOUSEMOVE:
    g_pcMouseX = (f32)(u16)lparam / (f32)g_unk0094d3c0;
    g_pcMouseY = (f32)(u16)((u32)lparam >> 16) / (f32)g_unk0094d3c4;
    return 0;
  }
}

i32 NuPCCreateWindowFromHWnd(HWND hwnd, i32 show);
// GLOBAL: LEGOBATMAN 0x009d1154
extern WNDCLASSEXA g_pcWindowClass;
// GLOBAL: LEGOBATMAN 0x009d1184
extern MSG g_pcWindowMessage;
// GLOBAL: LEGOBATMAN 0x0094c05c
extern i32 g_unk0094c05c;
// GLOBAL: LEGOBATMAN 0x0094c060
extern i32 g_unk0094c060;
// GLOBAL: LEGOBATMAN 0x0094d3a4
i32 g_unk0094d3a4 = (i32) "TitleNotSet";

// from saga-pc nu2api/pc_window.cpp (CreateGameWindow)
// FUNCTION: LEGOBATMAN 0x00528460
i32 NuPCCreateWindow(HINSTANCE instance, i32 show, i32 icon_resource) {
  HICON icon = LoadIconA(instance, MAKEINTRESOURCEA(icon_resource));
  memset(&g_pcWindowMessage, 0, sizeof(g_pcWindowMessage));
  g_pcWindowClass.cbSize = sizeof(g_pcWindowClass);
  g_pcWindowClass.style = CS_HREDRAW | CS_VREDRAW;
  g_pcWindowClass.lpfnWndProc = FUN_00528060;
  g_pcWindowClass.cbClsExtra = 0;
  g_pcWindowClass.cbWndExtra = 0;
  g_pcWindowClass.hInstance = instance;
  g_pcWindowClass.hIcon = icon;
  g_pcWindowClass.hIconSm = icon;
  g_pcWindowClass.hCursor = LoadCursorA(0, (const char *)IDC_ARROW);
  g_pcWindowClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
  g_pcWindowClass.lpszMenuName = 0;
  g_pcWindowClass.lpszClassName = "TTalesWindow";
  if (!RegisterClassExA(&g_pcWindowClass)) {
    MessageBoxA(0, "Window Registration Failed!", "Error!", MB_ICONWARNING);
    return 0;
  }
  u32 style = g_d3dCoreGrab.pp.Windowed == 1 ? WS_OVERLAPPEDWINDOW
                                             : WS_POPUP | WS_VISIBLE;
  RECT rect;
  rect.left = g_unk0094c05c;
  rect.top = g_unk0094c060;
  i32 width = g_unk0094c054;
  i32 height = g_unk0094c058;
  if (rect.left < 0) {
    rect.left = (u32)(g_d3dCoreGrab.desktop_mode.Width - width) >> 1;
  }
  if (rect.top < 0) {
    rect.top = (u32)(g_d3dCoreGrab.desktop_mode.Height - height) >> 1;
  }
  rect.right = rect.left + width;
  rect.bottom = rect.top + height;
  AdjustWindowRect(&rect, style, 0);
  rect.right -= rect.left;
  rect.bottom -= rect.top;
  HWND window = CreateWindowExA(0, "TTalesWindow", (const char *)g_unk0094d3a4,
                                style, rect.left, rect.top, rect.right,
                                rect.bottom, 0, 0, instance, 0);
  if (!window) {
    MessageBoxA(window, "Window Creation Failed!", "Error!", MB_ICONWARNING);
    return 0;
  }
  i32 result = NuPCCreateWindowFromHWnd(window, show);
  if (result == 1) {
    ShowWindow(window, show);
    UpdateWindow(window);
  }
  SendMessageA(window, WM_SETICON, ICON_BIG, (LPARAM)icon);
  SendMessageA(window, WM_SETICON, ICON_SMALL, (LPARAM)icon);
  return result;
}

// FUNCTION: LEGOBATMAN 0x00528660
void Unk_00528660(void) {}

// FUNCTION: LEGOBATMAN 0x00528670
void Unk_00528670(void) {}

// FUNCTION: LEGOBATMAN 0x00528680
void Unk_00528680(void) {}
