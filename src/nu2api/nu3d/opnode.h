#pragma once

#include "../nucore/common.h"
// An operator or operand of a preprocessor expression.

#include "../nucore/common.h"

struct OpNode {
  OpNode *left;  // 0x0
  OpNode *right; // 0x4
  char *token;   // 0x8

  OpNode(char *token, OpNode *left, OpNode *right);
  OpNode *AppendOperand(OpNode *operand);
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
inline OpNode::OpNode(char *token, OpNode *left, OpNode *right)
    : left(left), right(right), token(token) {}

inline OpNode *OpNode::AppendOperand(OpNode *operand) {
  if (left != NULL) {
    if (right != NULL) {
      return NULL;
    }
    right = operand;
    return operand;
  }
  left = operand;
  return operand;
}
