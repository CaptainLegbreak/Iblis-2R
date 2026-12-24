#include "D2Assert.h"
// Complete SKILLS_CheckUsedSkillTarget, supplied Skills.cpp2024..2070.
// Role independently corroborated by StartUsedSkill2090 and its current three-input call.
struct D2UnitStrc;
struct D2DynamicPathStrc{char gap[0x70];D2UnitStrc*target;};
struct D2UnitStrc{unsigned type,classId,id;int mode;char gap10[0x28];D2DynamicPathStrc*path;char gap40[0xE4];unsigned flags;};
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct Record_1401B7560{short id;char gap[0x22];unsigned char flags[4];};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
void sub_0000000140378760(D2GameStrc*,D2UnitStrc*); // 0x0000000140378760
int sub_0000000140379B10(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,bool); // 0x0000000140379B10
int SUNIT_CanPetBeTargetedBySkill(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int); // 0x0000000140379C50
int sub_0000000140379CF0(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int); // 0x0000000140379CF0
__forceinline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc*g,D2UnitStrc*u){sub_0000000140378760(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return nullptr;auto target=path->target;return target!=u?target:nullptr;}
__forceinline void UNITS_SetTargetUnitForDynamicUnit(D2UnitStrc*u,D2UnitStrc*target){D2_ASSERT(u);D2_ASSERT(u->type==0||u->type==1||u->type==3);u->path->target=target;}
// 0x00000001403B2460
bool SKILLS_CheckUsedSkillTarget(D2GameStrc*g,D2UnitStrc*u,int skillId){
 auto target=SUNIT_GetTargetUnit(g,u);
 if(!target)return true;
 auto record=sub_000000014006CD90(g->version,skillId);
 if(!record)return false;
 if(record->flags[2]&0x10){
  if(!sub_0000000140379B10(g,u,target,true)&&!SUNIT_CanPetBeTargetedBySkill(g,u,target,skillId)&&!sub_0000000140379CF0(g,u,target,skillId))return false;
 }
 if(!(target->flags&2)){UNITS_SetTargetUnitForDynamicUnit(u,nullptr);}
 else{
  if(target->type==1&&target->mode==12){if(!(record->flags[3]&1))UNITS_SetTargetUnitForDynamicUnit(u,nullptr);}
  else{if(record->flags[3]&1)UNITS_SetTargetUnitForDynamicUnit(u,nullptr);}
 }
 return true;
}
