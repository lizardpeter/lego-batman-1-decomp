#pragma once
// What other files use of gameapi/ai/aisys/AIBugPit.cpp.

#include "../../../nu2api/nucore/common.h"

struct GameObject_s;
struct AIANTINODE;
struct AIAREA_s;
struct AICONDITION_s;
struct AICREATURE;
struct AIGROUP;
struct AILOCATORSET_s;
struct AIPACKET;
struct AIPACKET_s;
struct AIPATH;
struct AIPATHCNX;
struct AIPATHNODE;
struct AIPATHNODE_s;
struct AIPATH_s;
struct AIROW;
struct AISCRIPTPROCESS_s;
struct AISCRIPT_s;
struct AISTATE_s;
struct AISYS;
struct AISYSV;
struct AISYS_s;
struct APIOBJECT_s;
struct BugPitCyl;
struct BugPitPos;
struct Unk6a63a0Obj;
struct Unk6af250Arg;
struct Unk6af2e0Ent;
struct Unk6af2e0Obj;
struct nuvec_s;

extern "C" AISTATE_s *AIStateFind(char *name, AISCRIPT_s *script);
extern "C" AISCRIPT_s *AIScriptFind(AISYS_s *sys, char *name,
                                    i32 can_use_default,
                                    i32 check_level_scripts,
                                    i32 check_global_scripts);
extern "C" i32 AIScriptBuildDerivedScript(AISCRIPT_s *script_,
                                          variptr_u *buffer,
                                          variptr_u *end_buffer, AISYS_s *sys);
extern "C" i32 AISysSetLevelPath(Unk6a63a0Obj *obj, const char *name);
extern "C" AIANTINODE *AIAntinodeCreateSingleFrame(nuvec_s *position,
                                                   f32 radius);
void FUN_006a85a0(AISYSV *system, i32 object_count, APIOBJECT_s **objects,
                  i32 *unused);
extern "C" AILOCATORSET_s *AIPathFindLocatorSet(AISYS_s *system, char *name);
extern "C" AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
extern "C" AIPATHNODE_s *AIPathFindNode(AISYS_s *system, AIPATH_s *path,
                                        char *name);
extern "C" void *AIPAthFindPathCnx(AISYS_s *system, AIPATH_s *path,
                                   char *from_name, char *to_name,
                                   i32 *direction);
extern "C" void AIPathNodeBeenMoved(AISYS_s *context, AIPATH *path,
                                    AIPATHNODE *node);
extern "C" void AIPathNodeUpdatePos(void *context, AIPATH *path,
                                    AIPATHNODE *node);
extern "C" void AISysCharacterSetPathCnx(AIPACKET *packet, nuvec_s *position,
                                         AIPATHCNX *connection, i32 direction);
extern "C" i32 RowMoveWander(AIGROUP *group, AIROW *row, AIROW *previous,
                             APIOBJECT_s *leader);
extern "C" i32 RowMoveTowards(AIGROUP *group, AIROW *row, AIROW *previous,
                              APIOBJECT_s *leader);
void FUN_006ae860(AISYS *system, AIPACKET *packet, APIOBJECT_s *object,
                  i32 checks);
extern "C" void AILocatorSet_AssignNearestLocator(AISYS_s *obj,
                                                  AILOCATORSET_s *arg,
                                                  GameObject_s *ent, f32 r,
                                                  nuvec_s *pos, nuvec_s *pos2,
                                                  f32 radius, int flag);
extern "C" void AILocatorSet_AssignFurthestLocator(AISYS_s *obj,
                                                   AILOCATORSET_s *arg,
                                                   GameObject_s *ent, f32 r,
                                                   nuvec_s *pos, nuvec_s *pos2,
                                                   f32 radius, int flag);
extern "C" void AILocatorSet_AssignRandomLocator(AISYS_s *obj,
                                                 AILOCATORSET_s *arg,
                                                 GameObject_s *ent, f32 r,
                                                 nuvec_s *pos, f32 radius,
                                                 int flag);
i32 BugPitPosInCylinder(BugPitPos *pos, BugPitCyl *cyl);
i32 FUN_006b2650(AISYS_s *system, AISCRIPTPROCESS_s *processor,
                 AIPACKET_s *packet, AICONDITION_s *condition, i32 stack_index);
void FUN_006b8b40(AISYS *system, AIPACKET *packet, APIOBJECT_s *object,
                  i32 checks);
extern "C" void AIScriptProcessorInit(AISYS_s *system, AIPACKET_s *packet,
                                      AISCRIPTPROCESS_s *processor,
                                      AICREATURE *creature, char *script_name,
                                      char *start_state_name,
                                      i32 can_use_default, AISCRIPT_s *script,
                                      AISTATE_s *start_state);
extern "C" void AIScriptProcess(AISYS *system_, APIOBJECT_s *object,
                                AIPACKET *packet_, AISCRIPTPROCESS_s *processor,
                                f32 elapsed);
extern "C" i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor,
                                                char *name);
extern "C" void AISysGetCharacterPathPos(AISYS *system, APIOBJECT_s *object,
                                         AIPACKET *packet, i32 checks,
                                         i32 ground);
extern "C" void AISysCharacterSetPath(AIPACKET *packet, AIPATH *path);
