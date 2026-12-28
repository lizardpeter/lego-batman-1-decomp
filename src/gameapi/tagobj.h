#pragma once

#include "../nu2api/nucore/common.h"

struct TagObjInner;
struct TagObjList;

struct TagObj {
  char pad0[0x50];
  TagObjList *list;
  TagObjInner *inner;
};
