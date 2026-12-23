#include "D2Assert.h"
struct SkillId{short id;};struct Learned{SkillId*row;Learned*next;char gap10[0x28];int level;char gap3c[8];int owner;char gap48[4];int excluded;};struct SkillList{Learned*first;};
struct D2UnitStrc{char gap[0x100];SkillList*skills;char gap108[0x24];int context;};struct Game{char gap[0x106];unsigned char version;};struct Skill{char gap[0x80];unsigned length;char gap84[0x1c];short state;};
struct Level{char gap[0x1f8];int id;};struct Drlg{char gap[0x90];Level*level;};struct RoomEx{char gap[0x18];Drlg*drlg;};
struct Tables{char gap[0x2D0];int count;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs canonical16Bslot actual signed DWORDstatecount2D0.
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
RoomEx* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
// iblis: differs complete verifiedGetRoom physicalpointer result and equivalent knownordinaryunit/roomprefixes.
int Combat(Game*,D2UnitStrc*,int,int); // 0x00000001404510F0
// Complete primarySkillAss3811 and fullsupported56F610 identify full4 ApplyAreaCombat role, opaque unchanged.
inline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
// Full actual primary D2Common/SKILLS/Skills.cpp653..675 highest-level lookup, observedcurrent fields38/44/4C. Retailunitassert retained. Non-original explicit nested selection is logically identical to primary compound predicate and avoids rechecking first-null after result initialization.
inline Learned* Highest(D2UnitStrc*u,int skill){D2_ASSERT(u);if(!u->skills)return nullptr;auto p=u->skills->first;if(!p)return nullptr;Learned*best=nullptr;for(;p;p=p->next){if(p->row->id==skill&&!p->excluded){if(!best)best=p;else if(p->owner==-1)best=p;else if(best->owner!=-1){if(p->level>best->level)best=p;}}}return best;}
inline bool Town(RoomEx*r){if(!r)return false;int level=r->drlg->level->id;switch(level){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
// Complete primaryDungeon1142 + DRLG_IsTownLevel semantics, no extra checks.
struct StatList;struct Curse{D2UnitStrc*caster;D2UnitStrc*target;int skill,level,duration,stat,value,state;void*callback;};
int Progressive(D2UnitStrc*,int); // 0x00000001404495E0
int Evaluate(unsigned char,D2UnitStrc*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs actual ordinary unitprefix/formulabits, fullfiveformals.
int RemoveGroup(D2UnitStrc* pUnit, int nState, int bSelf);   // 0x00000001403B04B0
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) StatList* Apply(Curse*); // 0x00000001403AEF40
// iblis: differs actual ordinary48-byte Curse physicalview; returnStats used as sourceproves.
void AuraStats(D2UnitStrc*,StatList*,const Skill*,int,int); // 0x0000000140466D20
// iblis: differs the same object under the type this unit uses
void STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
// iblis: differs the same object under the type this unit uses
struct Record_1400F94C0;struct StatRecord;
__declspec(noalias) Record_1400F94C0* Row(unsigned char,int); // 0x00000001400F94C0
int BaseStat(StatList*,int,StatRecord*); // 0x0000000140250EA0
void Gfx(D2UnitStrc*,int); // 0x000000014029D440
// iblis: differs the same object under the type this unit uses
// Full current ordinary2-slot Gfx setter canonical; not the legacy flag-taking wrapper.
inline int Cast(StatList*s,unsigned char v,int context){auto r=Row(v,202);if(r){int old=BaseStat(s,202<<16,(StatRecord*)r);if(old)return old;}return context;}
// Full primarySkillAss3671, verified Highest source and ordinary current cast-ID metadata rule established state wrappers; actual Curse48 preserved.
// 0x00000001404509A0
int SKILLS_SrvSt28_BladeShield(Game*g,D2UnitStrc*u,int skill,int level){auto row=(const Skill*)GetSkill(g->version,skill);if(!row||!Highest(u,skill)||Progressive(u,skill)<=0||Evaluate(g->version,u,row->length,skill,level)<=0)return 0;if(row->state<0||row->state>=StateCount(g->version))return 0;RemoveGroup(u, row->state, 0);Curse c={};c.caster=u;c.target=u;c.skill=skill;c.level=level;c.duration=Evaluate(g->version,u,row->length,skill,level);c.stat=-1;c.state=row->state;auto stats=Apply(&c);if(!stats)return 0;AuraStats(u,stats,row,skill,level);STATLIST_SetStatValue(g->version,stats,350,skill,0);STATLIST_SetStatValue(g->version,stats,351,level,0);const int context=u->context;STATLIST_SetStatValue(g->version,stats,202,Cast(stats,g->version,context),0);Gfx(u,row->state);return 1;}
