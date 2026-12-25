#pragma once
// An operator or operand of a preprocessor expression.

#include "../nucore/common.h"

struct OpNode {
  OpNode *left;      // 0x0
  OpNode *right;     // 0x4
  const char *token; // 0x8

  OpNode(const char *token, OpNode *left, OpNode *right);
  OpNode *AppendOperand(OpNode *operand);
};
