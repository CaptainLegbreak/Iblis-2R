// Source by chat 2r-lanes0406-esk (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
#include "D2Assert.h"
struct Unit; struct Game;
struct Path { char pad[0x70]; Unit* target; int targetType,targetId; };
struct Unit { int type,id,guid,mode; char pad[0x28]; Path* path; };
Unit* sub_00000001403772D0(Game*,int,int); // 0x00000001403772D0
// Actual SUNIT_ValidateTargetUnit primary SUnit.cpp718; retail additionally rejects tile paths.
// iblis: differs old empty-image declaration lacked both real arguments.
// 0x0000000140378760
void sub_0000000140378760(Game* game,Unit* unit) {
 D2_ASSERT(unit); D2_ASSERT(game); D2_ASSERT(unit->type!=5);
 Path* path=unit->path; D2_ASSERT(path);
 if(!path->target)return;
 Unit* target=sub_00000001403772D0(game,path->targetType,path->targetId);
 if(target!=path->target)path->target=nullptr;
 if(!target||target->type!=4)return;
 if(target->mode==1||target->mode==2)path->target=nullptr;
}
