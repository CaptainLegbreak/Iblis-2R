#include "D2Assert.h"
// Complete SKILLS_CheckUsedSkillTarget, supplied Skills.cpp2024..2070.
// Role independently corroborated by StartUsedSkill2090 and its current three-input call.
struct D2UnitStrc;
struct D2DynamicPathStrc{char gap[0x70];D2UnitStrc*target;};
struct D2UnitStrc{unsigned type,classId,id;int mode;char gap10[0x28];D2DynamicPathStrc*path;char gap40[0xE4];unsigned flags;};
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct Record_1401B7560{short id;char gap[0x22];unsigned char flags[4];};
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
void sub_000000014032D070(D2GameStrc*,D2UnitStrc*); // 0x000000014032D070
int sub_000000014032E420(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,bool); // 0x000000014032E420
int SUNIT_CanPetBeTargetedBySkill(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int); // 0x000000014032E560
int sub_000000014032E600(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int); // 0x000000014032E600
__forceinline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc*g,D2UnitStrc*u){sub_000000014032D070(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return nullptr;auto target=path->target;return target!=u?target:nullptr;}
__forceinline void UNITS_SetTargetUnitForDynamicUnit(D2UnitStrc*u,D2UnitStrc*target){D2_ASSERT(u);D2_ASSERT(u->type==0||u->type==1||u->type==3);u->path->target=target;}
// 0x0000000140366730
bool SKILLS_CheckUsedSkillTarget(D2GameStrc*g,D2UnitStrc*u,int skillId){
 auto target=SUNIT_GetTargetUnit(g,u);
 if(!target)return true;
 auto record=sub_0000000140067390(g->version,skillId);
 if(!record)return false;
 if(record->flags[2]&0x10){
  if(!sub_000000014032E420(g,u,target,true)&&!SUNIT_CanPetBeTargetedBySkill(g,u,target,skillId)&&!sub_000000014032E600(g,u,target,skillId))return false;
 }
 if(!(target->flags&2)){UNITS_SetTargetUnitForDynamicUnit(u,nullptr);}
 else{
  if(target->type==1&&target->mode==12){if(!(record->flags[3]&1))UNITS_SetTargetUnitForDynamicUnit(u,nullptr);}
  else{if(record->flags[3]&1)UNITS_SetTargetUnitForDynamicUnit(u,nullptr);}
 }
 return true;
}
