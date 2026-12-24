#include "D2Assert.h"
struct SkillId{short id;};struct Learned{SkillId*row;Learned*next;char gap10[0x14];int count;char gap28[0x10];int level;char gap3c[8];int owner;char gap48[4];int excluded;};struct SkillList{Learned*first;};
struct Unit{char gap[0x100];SkillList*skills;};struct Game{char gap[0x106];unsigned char version;char gap107[0x69];int frame;};struct Skill{char gap[0xA0];short state;};
struct Level{char gap[0x1f8];int id;};struct Drlg{char gap[0x90];Level*level;};struct RoomEx{char gap[0x18];Drlg*drlg;};
struct Tables{char gap[0x2D0];int count;};struct Slot{Tables*tables;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs canonical16Bslot actual signed DWORDstatecount2D0.
void* GetSkill(unsigned char,int); // 0x0000000140067390
RoomEx* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs complete verifiedGetRoom physicalpointer result and equivalent knownordinaryunit/roomprefixes.
int Combat(Game*,Unit*,int,int); // 0x0000000140405AE0
// Complete primarySkillAss3811 and fullsupported56F610 identify full4 ApplyAreaCombat role, opaque unchanged.
inline int StateCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
// Full actual primary D2Common/SKILLS/Skills.cpp653..675 highest-level lookup, observedcurrent fields38/44/4C. Retailunitassert retained. Non-original explicit nested selection is logically identical to primary compound predicate and avoids rechecking first-null after result initialization.
inline Learned* Highest(Unit*u,int skill){D2_ASSERT(u);if(!u->skills)return nullptr;auto p=u->skills->first;if(!p)return nullptr;Learned*best=nullptr;for(;p;p=p->next){if(p->row->id==skill&&!p->excluded){if(!best)best=p;else if(p->owner==-1)best=p;else if(best->owner!=-1){if(p->level>best->level)best=p;}}}return best;}
inline bool Town(RoomEx*r){if(!r)return false;int level=r->drlg->level->id;switch(level){case 1:case 40:case 75:case 103:case 109:return true;default:return false;}}
// Complete primaryDungeon1142 + DRLG_IsTownLevel semantics, no extra checks.
int Progressive(Unit*,int); // 0x00000001403FDFD0
int ProgressiveCalc(Game*,Unit*,int,int); // 0x00000001403FE140
int Coords(Game*,Unit*,int*,int*); // 0x0000000140368A20
int Extra(Unit*,int,int); // 0x000000014024BD10
// iblis: differs complete matched292CD0 ordinary level-scaling definition, equivalent actual unit physicalprefix; full3args.
struct Params{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char gap44[0x14];int extra;char gap5C[0x3C];};
static_assert(sizeof(Params)==0x98,"actual parameter extent");
Unit* Create(Game*,Params*); // 0x00000001403AEEA0
// iblis: differs equivalent actual source-known gameplay game/98Bparameterrecord pointer ABI.
inline const int& Max(const int&a,const int&b){return a<b?b:a;}
// Complete primarySkillAss2929 BladeFury; current ordinary modifier292CD0 already matched and identified base/perlevel/formula scaling. Actual current timer catches up by at leastone frame; old93847/classic rewind-state tail no longer occurs. Explicitly non-original physicalparameter prefix exposes actual extra-value58, not an original layout claim.
// Non-original const-reference snapshot of actual progressive missile result; same temporary lifetime/value, no extra operations.
// 0x0000000140402930
int SKILLS_SrvDo048_BladeFury(Game*g,Unit*u,int skill,int level){auto used=Highest(u,skill);if(!used)return 0;const int& missile=Progressive(u,skill);if(missile<0)return 0;const int duration=ProgressiveCalc(g,u,skill,level)-1;if(duration<=0)return 0;int x,y;if(!Coords(g,u,&x,&y))return 0;int created=0;if(used->count<g->frame){Params p={};p.flags=0x20;p.owner=u;p.origin=u;p.missile=missile;p.skill=skill;p.level=level;p.targetX=x;p.targetY=y;int extra=Extra(u,skill,level);if(extra){p.flags|=0x1000;p.extra=extra;}Create(g,&p);created=1;if(!used->count)used->count=duration+g->frame;else used->count=Max(used->count+duration,g->frame+1);}return created;}
