#pragma once
// Lists of fixed-size nodes (gamelib/listman_gen.cpp).

struct nulst_s;

struct nulsthdr_s;
struct nulstnode_s {
  union {
    nulst_s *owner; // 0x0
    struct nulsthdr_s *owner_0; // 0x0
  };
  nulstnode_s *next; // 0x4
  nulstnode_s *prev; // 0x8
  unsigned short id; // 0xc
  unsigned short used : 1; // 0xe:0
};
