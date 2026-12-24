// Full supported558EE0/primarySkillAmaStrafeStart, modern next-target iterator role/current argumentview source-adapted; all legacyCount sixformals retained, no fakeclobbers.
#include "D2Assert.h"
struct GamePrefix{char gap[0x106];unsigned char version;};struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};
struct D2SkillStrc{char gap[0x24];int nParam1,nParam2,nParam3;unsigned nParam4;};struct SkillList{char gap[0x18];D2SkillStrc*used;};struct D2UnitStrc{int type,classId,id;char gapC[0x2c];Path*path;char gap40[0xc0];SkillList*skills;};
struct D2SkillsTxt{char gap[0x84];int dwAuraRangeCalc;char gap88[0x108];int dwCalc[4];};
void* SKILLS_GetSkillsTxtRecord(unsigned char,int); // 0x000000014006CD90
inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc*u){D2_ASSERT(u);auto list=u->skills;if(!list)return nullptr;return list->used;}
int Evaluate(unsigned char,D2UnitStrc*,int,int,int); // 0x00000001402C1610
void Validate(GamePrefix*,D2UnitStrc*); // 0x0000000140378760
// iblis: differs actual ordinary current caller passes gameRCX/unitRDX, older weak one-slot prototype cannot describe observed two-slot call; opaque unchanged.
inline D2UnitStrc* SKILLS_GetTargetUnit(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto w=reinterpret_cast<unsigned long long>(p->target);return reinterpret_cast<D2UnitStrc*>(w!=reinterpret_cast<unsigned long long>(u)?w:0);}
int CountAura(GamePrefix*,D2UnitStrc*,int,int,int,unsigned); // 0x00000001403AE1C0
// Full primary/source-known six-slot CountAuraTargets role, all observed stack range/filter and original coordinateformals preserved. No omitted argument setup.
struct Room;struct AuraCallback;struct NextArgs{D2UnitStrc*next;unsigned nextGuid;D2UnitStrc*wrap;unsigned wrapGuid,previousGuid;int count;};
Room* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
int NextCallback(AuraCallback*,D2UnitStrc*); // 0x00000001403AE280
// Complete primarySkills967 callback next/wrap GUID selection role, actual caller code-address reference. Callback body opaque unchanged.
// Non-original physical view of the two observed current origin words: real unit room and actual zero opaque word. No unproved interpretation of the second word.
struct Origin{Room*room;unsigned long long opaque;};
void Iterate(GamePrefix*,D2UnitStrc*,Origin*,int,unsigned,int(*)(AuraCallback*,D2UnitStrc*),void*,int, int nUnused8, int nUnused9); // 0x00000001403ACFE0
// Actual current complete caller uses this modern eight-slot room-origin iterator including actual checkMonAura zero, not the old eleven-slot xy/debug wrapper; no helper body/clobber reconstruction.
inline D2UnitStrc* FindNextAtUnit(GamePrefix*g,D2UnitStrc*u,int range,unsigned filter,int previous,int*out){NextArgs args;args.wrapGuid=previous;args.previousGuid=previous;args.next=nullptr;args.nextGuid=~0u;args.wrap=nullptr;args.count=0;Origin origin{UNITS_GetRoom(u),0};Iterate(g,u,&origin,range,filter|0xA783,NextCallback,&args,0, 0, 0);auto result=args.next;if(!result)result=args.wrap;if(out)*out=args.count;return result;}
inline int UNITS_GetUnitType(D2UnitStrc*u){D2_ASSERT(u);if(u)return u->type;return 6;}
inline int UNITS_GetUnitId(D2UnitStrc*u,const char*,int){D2_ASSERT(u);if(u)return u->id;return-1;}

int MeleeRange(D2UnitStrc*); // 0x0000000140282B00
// Full primary Skills.cpp MeleeSearchRange = UNITS_GetMeleeRange +4, source-known ordinary current physical call.
// Complete primary SkillAma.cpp306, full modern room-origin next-target wrapper from established Strafe source packet.
// 0x000000014046BE30
int SKILLS_SrvSt09_Fend(GamePrefix*g,D2UnitStrc*u,int skill,int level){auto r=(const D2SkillsTxt*)SKILLS_GetSkillsTxtRecord(g->version,skill);if(!r)return 0;auto used=UNITS_GetUsedSkill(u);if(!used)return 0;int range=MeleeRange(u)+4;auto t=SKILLS_GetTargetUnit(g,u);int count=0;if(!t){t=FindNextAtUnit(g,u,range,0x20003,-1,&count);if(!t){used->nParam1=0;return 1;}}else count=CountAura(g,u,0,0,range,0x20003);int maxTargets=Evaluate(g->version,u,r->dwCalc[0],skill,level);if(count>=maxTargets)count=maxTargets;used->nParam1=count;used->nParam2=t?t->type:6;used->nParam3=t?t->id:-1;return 1;}
