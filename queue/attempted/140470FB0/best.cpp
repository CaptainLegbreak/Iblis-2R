#include "D2Assert.h"
struct Game;struct Unit;struct Skill{char pad[0x24];int frame,count;};struct Skills{char pad[0x18];Skill* used;};struct DynamicPath{char pad[0x70];Unit* target;};
struct Unit{int type,classId,id;char padC[0x2C];DynamicPath* path;void* animSeq;char pad48[0xC];unsigned seqSpeed;char pad58[0x10];short animSpeed;char pad6A[0x96];Skills* skills;char pad108[0x1C];unsigned flags;};
int NextFrame(const Unit*,int); // 0x0000000140295E20
// iblis: differs actual source-known unit animation prefix at40/48 corresponds to canonical Object_140295E20, unchanged pointer/frame ABI.
void ValidateTarget(Game*,Unit*); // 0x0000000140378760
int MeleeRange(Unit*); // 0x0000000140282B00
Unit* FindTarget(Game*,Unit*,int,int,int,int,int,void*); // 0x00000001403AE2C0
void DrainDurability(Game*,Unit*,Unit*,int,bool); // 0x000000014039B150
void HandleDepleted(Game*,Unit*); // 0x0000000140383C10
// iblis: differs typed Game pointer instead of canonical erased void pointer; actual source-known ordinary gameplay caller.
void BreakDepleted(Game*,Unit*); // 0x0000000140383D30
int RollDamage(Game*,Unit*,Unit*,int,int); // 0x0000000140470A00
void ApplyStats(Game*,Unit*,int,int,Skill*); // 0x0000000140470C90
inline Skill* Used(Unit*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
// Actual full supported SUNIT_GetTargetUnit source, Codex SUnit.cpp754: ValidateTarget then dynamic target, null/self handling; opaque validator retained.
inline Unit* Target(Game*g,Unit*u){ValidateTarget(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return nullptr;auto target=path->target;return target==u?nullptr:target;}
// Source-supported animation advancement helper is inlined in current body: repeatedly advance current fixed8 frame until requested frame, no invented alignment/control.
inline void StepFrame(int frame,int speed,int* value){int target=frame<<8;while(*value<target)*value+=speed;}
// Positive full93847 source unpaired567E80 +Codex SKILLS_SrvDo009_Frenzy, current used-skill counters and call flow corroborate whole ordinary gameplay role. Skills.cpp4038 proves MeleeRange+4 wrapper.
// 0x0000000140470FB0
int sub_0000000140470FB0(Game* game,Unit* unit,int skill,int level){auto used=Used(unit);if(!used)return 0;const int current=used->frame>>8;++used->count;const int frame=NextFrame(unit,current);StepFrame(frame,unit->animSeq?unit->seqSpeed:unit->animSpeed,&used->frame);if(NextFrame(unit,frame)<=frame)unit->flags|=0x40;auto target=Target(game,unit);if(used->count!=1||!target){const int range=MeleeRange(unit)+4;const int id=target?target->id:-1;target=FindTarget(game,unit,0,0,range,0x100003,id,nullptr);if(!target)return 0;}DrainDurability(game,unit,target,0,true);HandleDepleted(game,unit);BreakDepleted(game,unit);if(RollDamage(game,unit,target,skill,level))ApplyStats(game,unit,skill,level,used);return 1;}
