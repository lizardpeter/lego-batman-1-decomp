#pragma once

// The constants that nuvuvec.h gives each file. Only the files that the
// original built without optimization keep them, so only those include this.

#include "nuvumtx.h"
#include "nuvuvec_inl.h"

static const VuVec VuVec_X(1.0f, 0.0f, 0.0f, 1.0f);
static const VuVec VuVec_Y(0.0f, 1.0f, 0.0f, 1.0f);
static const VuVec VuVec_Z(0.0f, 0.0f, 1.0f, 1.0f);
static const VuVec VuVec_Up(0.0f, 1.0f, 0.0f, 1.0f);
static const VuVec VuVec_Down(0.0f, -1.0f, 0.0f, 1.0f);
static const VuVec VuVec_Zero(0.0f, 0.0f, 0.0f, 1.0f);
static const VuMtx VuMtx_Identity(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
                                  0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                                  0.0f, 1.0f);
