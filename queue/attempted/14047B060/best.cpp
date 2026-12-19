#include "D2Assert.h"
struct Unit;struct Path{char pad[0x70];Unit*target;};struct Unit{int type,classId;unsigned id;char padC[0x2C];Path*path;char pad40[0xC];int seq;char pad50[0xD4];unsigned flags;char pad128[4];int context,node;};struct Game{char pad[0x106];unsigned char version;};struct Skill{char gap[0x68];short missile;};
void* GetSkill(unsigned char,int); // 0x000000014006CD90
void Validate(Game*,Unit*); // 0x0000000140378760
inline Path* UnitPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline Unit* PathTarget(Path*p){if(p)return p->target;return nullptr;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);Unit* result=nullptr;auto target=PathTarget(UnitPath(u));if(target!=u)result=target;return result;}

int Progressive(Unit*,int); // 0x00000001404495E0
int Velocity(unsigned char,int,int); // 0x00000001402E4EE0
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs source-proven ordinary casterprefix/unsignedformulabits, allfiveactualformals retained.
void Ring(Game*,Unit*,Unit*,int,int,int,int,int); // 0x00000001403B4880
// Complete supported56DF80 andexact siblingsourceSkill22: actualfull8 ring slots inclmoderncastcontext thenvelocity.
struct Tables{char gap[0x1160];int missileCount;};struct Slot{Tables*tables;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs physical canonical16Bslots and actual DWORDcount1160.
inline int MissileCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->missileCount;}
// Actual SkillMonst2166 plus complete supported579130. Current countDWORD/versionassert, no obsolete93847 narrowing/IDassert. Full source target validation/path and eight Ring formals retained.
// 0x000000014047B060
int SKILLS_SrvDo106_ArcaneTower(Game*g,Unit*u,int skill,int level){auto row=(const Skill*)GetSkill(g->version,skill);if(!row)return 0;const int missile=row->missile;if(missile<0||missile>=MissileCount(g->version))return 0;if(u)u->flags|=0x40;if(!Target(g,u))return 0;const int velocity=Velocity(g->version,missile,level);Ring(g,u,u,missile,skill,level,u?u->context:-1,velocity);return 1;}
