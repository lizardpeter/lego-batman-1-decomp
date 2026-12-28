#pragma once
// Lists of fixed-size nodes (gamelib/listman_gen.cpp).

struct nulst_s;

struct nulst_s;
struct Unk727f80Mtl;
struct nulstnode_s {
  union {
    nulst_s *owner;    // 0x0
    Unk727f80Mtl *obj; // 0x0
  };
  union {
    nulstnode_s *next; // 0x4
    void *tag;         // 0x4
  };
  nulstnode_s *prev;       // 0x8
  unsigned short id;       // 0xc
  unsigned short used : 1; // 0xe:0
};
