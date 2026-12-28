#pragma once

// Types of bolts_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct BTFixUp_s;
struct BoltObj_s;
struct BoltTypeKw_s;
struct bolt_s;
struct nuvec_s;
struct GameObject_s;
struct BTSys_s {
  BoltTypeKw_s *types; // 0x0
  BTFixUp_s *fixups;   // 0x4
  i32 count;           // 0x8
  union {
    void (*stop_targeting)(struct BoltObj_s *, NUVEC *, i32); // 0xc
    void (*stop_targeting_c)(GameObject_s *object, nuvec_s *points,
                             i32 a);                                 // 0xc
    void (*stop_targeting_c_)(void *object, nuvec_s *points, i32 a); // 0xc
  };
  union {
    void (*debris)(struct bolt_s *, NUVEC *, i32, NUVEC *, i32); // 0x10
    void (*debris_10)(bolt_s *bolt, nuvec_s *points, i32 a, void *b,
                      i32 c); // 0x10
  };
  union {
    void (*shoot_origin)(struct BoltObj_s *, NUVEC *);              // 0x14
    void (*shoot_origin_14)(GameObject_s *object, nuvec_s *origin); // 0x14
  };
  union {
    i32 (*shoot_direction)(struct BoltObj_s *, NUVEC *,
                           struct BoltTypeKw_s *); // 0x18
    i32 (*shoot_direction_18)(char *object, nuvec_s *direction,
                              void *bolt); // 0x18
    i32 (*shoot_direction_18_)(GameObject_s *object, nuvec_s *direction,
                               BoltTypeKw_s *bolt); // 0x18
  };
  i32 (*hit_part)(struct bolt_s *, void *);       // 0x1c
  i32 (*alternate_fire)(struct BoltObj_s *, i32); // 0x20
};

// The bolt system's view used by the BoltType lookups.
// One BoltTypeFixUp_* entry: callbacks patched into a named bolt type.
struct BTFixUp_s {
  char *name;                     // 0x00
  i32 *id;                        // 0x04, receives the type id
  void (*fn[5])(struct bolt_s *); // 0x08, copied to the type at 0x40
};
