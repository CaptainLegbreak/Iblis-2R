#include "D2Assert.h"
struct Unit;struct Path{char gap[0x70];Unit*target;};struct Unit{int type;char gap[0x34];Path*path;};struct Game;
void Validate(Game*,Unit*); // 0x0000000140378760
// iblis: differs source-proven two actual ordinary inputs.
int Revive(Game*,Unit*,Unit*); // 0x000000014045A750
inline Path* UnitPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);auto p=UnitPath(u);if(!p)return nullptr;return p->target!=u?p->target:nullptr;}
// Labelled Win64 identity view of source equality, no extra access.
// Complete primary SkillNec643 +full modern560470 preserve allthree Revive helper inputs.
// 0x000000014045A820
int SKILLS_SrvSt21_Revive(Game*g,Unit*u,int skill,int level){auto t=Target(g,u);if(!t)return 0;return Revive(g,u,t);}
