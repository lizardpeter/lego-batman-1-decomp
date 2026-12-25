#pragma once
// What other files use of gameapi/gizflow_unk.cpp.

#include "../nu2api/nucore/common.h"

struct FLOWBOX;
struct GIZFLOW;

void ResetGizFlowPointers(GIZFLOW *system);
FLOWBOX *FlowBoxFindByName(GIZFLOW *system, char *name);
