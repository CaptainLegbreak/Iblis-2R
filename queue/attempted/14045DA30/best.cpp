#include "D2Assert.h"
struct Unit;struct Path{char pad[0x70];Unit*target;};struct Unit{int type,classId;unsigned id;char padC[0x2C];Path*path;char pad40[0xC];int seq;char pad50[0xD4];unsigned flags;char pad128[4];int context,node;};struct Game{char pad[0x106];unsigned char version;};struct Skill{char pad[0x190];unsigned calc[4];};
void* GetSkill(unsigned char,int); // 0x000000014006CD90
void Validate(Game*,Unit*); // 0x0000000140378760
inline Path* UnitPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline Unit* PathTarget(Path*p){if(p)return p->target;return nullptr;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;if(!path)return nullptr;auto target=path->target;if(target==u)return nullptr;return target;}

int Usable(Unit*,int); // 0x0000000140294290
// iblis: differs complete submitted294290 actual intresult/twoformals; equivalent ordinaryunitprefix.
int Explode(Game*,Unit*,Unit*,int,int,bool); // 0x000000014045DB10
// PrimarySkillNec1751 corpseexplosion ordinary damage body; current split wrapper passes validated target and explicitfalse mode as full6actualformals. Implementation remainsopaque.
// 0x000000014045DA30
int SKILLS_ExplodeCorpse(Game*g,Unit*u,int skill,int level){auto target=Target(g,u);if(!target||!Usable(target,0))return 0;return Explode(g,u,target,skill,level,false);}
