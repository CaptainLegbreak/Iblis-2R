#include "D2Assert.h"
struct SkillId{short id;};struct Learned{SkillId*row;Learned*next;char gap10[0x28];int level;char gap3c[8];int owner;char gap48[4];int excluded;};struct SkillList{Learned*first;};
struct Unit{char gap[0x100];SkillList*skills;};struct Game{char gap[0x106];unsigned char version;};struct Skill{char gap[0xA0];short state;};
struct Level{char gap[0x1f8];int id;};struct Drlg{char gap[0x90];Level*level;};struct RoomEx{char gap[0x18];Drlg*drlg;};
struct Tables{char gap[0x2D0];int count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs canonical16Bslot actual signed DWORDstatecount2D0.
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
RoomEx* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs complete verifiedGetRoom physicalpointer result and equivalent knownordinaryunit/roomprefixes.
int Combat(Game*,Unit*,int,int); // 0x00000001404510F0
// Complete primarySkillAss3811 and fullsupported56F610 identify full4 ApplyAreaCombat role, opaque unchanged.
inline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
// Full actual primary D2Common/SKILLS/Skills.cpp653..675 highest-level lookup, observedcurrent fields38/44/4C. Retailunitassert retained. Non-original explicit nested selection is logically identical to primary compound predicate and avoids rechecking first-null after result initialization.
inline Learned* Highest(Unit*u,int skill){D2_ASSERT(u);if(!u->skills)return nullptr;auto p=u->skills->first;if(!p)return nullptr;Learned*best=nullptr;for(;p;p=p->next){if(p->row->id==skill&&!p->excluded){if(!best)best=p;else if(p->owner==-1)best=p;else if(best->owner!=-1){if(p->level>best->level)best=p;}}}return best;}
inline bool Town(RoomEx*r){if(!r)return false;int level=r->drlg->level->id;switch(level){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
// Complete primaryDungeon1142 + DRLG_IsTownLevel semantics, no extra checks.
// 0x0000000140451370
int SKILLS_SrvDo054_BladeShield(Game*g,Unit*u,int skill,int level){auto row=(const Skill*)GetSkill(g->version,skill);if(!row||row->state<0||row->state>=StateCount(g->version)||!Highest(u,skill))return 0;if(!Town(UNITS_GetRoom(u)))Combat(g,u,skill,level);return 1;}
