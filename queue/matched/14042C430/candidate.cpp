#include "D2Assert.h"
// Full ordinary SkillMonst and SUnit.cpp754 target getter. The latter calls real ValidateTargetUnit first, then PATH_GetTargetUnit and excludes self.
struct D2GameStrc{char p[0x106];unsigned char version;};struct D2UnitStrc;struct Path{char p[0x70];D2UnitStrc*target;};
struct D2UnitStrc{int type;char p4[0x38-4];Path*path;char p40[0x12C-0x40];unsigned context;};
void Validate(D2GameStrc*,D2UnitStrc*); // 0x14032D070
// iblis: differs full positively identified SUnit.cpp718/754 validation call has both game and unit; weak one-formal matched caller declaration discarded the second physical slot.
void Drain(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,unsigned char); // 0x14034FC30
// iblis: differs the same object under the type this unit uses
void FreeCombat(D2GameStrc*,D2UnitStrc*,D2UnitStrc*); // 0x14034D9E0
int StartSkill(D2GameStrc*,D2UnitStrc*,int,int,int); // 0x140365D70
inline D2UnitStrc* Target(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto target=p->target;return target!=u?target:nullptr;}
struct SkillRecord{char p[0x68];short missile;};struct Tables{char p[0x1128];int missileCount;};struct D2DataTablesSlotStrc{Tables*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141D259C0
void* sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs the same object under the type this unit uses
int ModeMissile(D2UnitStrc*,int); // 0x140250150
D2UnitStrc* sub_0000000140363A40(D2GameStrc*,int,D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140363A40
inline int MissileCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables->missileCount;}
// 0x14042C430
int QuickStrike(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto rec=reinterpret_cast<SkillRecord*>(sub_0000000140067390(g->version,skill));if(!rec)return 0;auto target=Target(g,u);if(!target)return 0;Drain(g,u,target,0,1);FreeCombat(g,u,target);int id=rec->missile;if(id<0){if(u&&u->type==1)id=ModeMissile(u,1);if(id<0)return 0;}if(id<MissileCount(g->version)){sub_0000000140363A40(g,id,u,skill,level,u->context,0,0,0,0,1);return 1;}return 0;}
