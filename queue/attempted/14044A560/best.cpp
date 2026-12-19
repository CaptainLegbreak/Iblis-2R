#include "D2Assert.h"
struct Unit;struct Path{char pad[0x70];Unit*target;};struct Unit{int type,classId;unsigned id;char padC[0x2C];Path*path;char pad40[0xC];int seq;char pad50[0xD4];unsigned flags;char pad128[4];int context,node;};struct Game{char pad[0x106];unsigned char version;};struct Skill{char pad[0x190];unsigned calc[4];};
void* GetSkill(unsigned char,int); // 0x000000014006CD90
void Validate(Game*,Unit*); // 0x0000000140378760
inline Path* UnitPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline Unit* PathTarget(Path*p){if(p)return p->target;return nullptr;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);auto target=PathTarget(UnitPath(u));if(target!=u)return target;return nullptr;}

int Progressive(Unit*,int); // 0x00000001404495E0
int Velocity(unsigned char,int,int); // 0x00000001402E4EE0
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs source-proven ordinary casterprefix/unsignedformulabits, allfiveactualformals retained.
void Ring(Game*,Unit*,Unit*,int,int,int,int,int); // 0x00000001403B4880
// Complete supported56DF80 andexact siblingsourceSkill22: actualfull8 ring slots inclmoderncastcontext thenvelocity.
// 0x000000014044A560
int SKILLS_SrvDo036_ClawsOfThunder_ProgressiveFn2(Game*g,Unit*u,int skill,int level){auto target=Target(g,u);if(!target)return 0;if(level<=0)return 0;auto row=(const Skill*)GetSkill(g->version,skill);if(!row)return 0;const int missile=Progressive(u,skill);if(missile<=0)return 0;int velocity=Velocity(g->version,missile,level);velocity+=Evaluate(g->version,u,row->calc[0],skill,level);Ring(g,u,target,missile,skill,level,u?u->context:-1,velocity);return 1;}
