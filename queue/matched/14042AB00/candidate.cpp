#include "D2Assert.h"
struct Unit;struct Skill{char pad[0x24];int x,y;};struct Skills{char pad[0x18];Skill*used;};
struct Path{unsigned short unused,x,unused4,y;char pad8[8];int staticX,staticY;char pad18[0x58];Unit*target;};
struct Unit{int type;char pad4[0x34];Path*path;char pad40[0xc0];Skills*skills;};struct Game;
void Validate(Game*,Unit*); // 0x000000014032D070
// iblis: differs full actual SUnit.cpp718 two-slot validation role, return unused.
// non-original: validated Win64 uintptr self-target identity view, no new reads or tag assumptions.
inline Unit* Target(Game*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto word=reinterpret_cast<unsigned long long>(p->target);return reinterpret_cast<Unit*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}
inline Skill* Used(Unit*u){D2_ASSERT(u);auto s=u->skills;if(!s)return nullptr;return s->used;}
__forceinline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline void SetX(Skill*s,int x){D2_ASSERT(s);s->x=x;}inline void SetY(Skill*s,int y){D2_ASSERT(s);s->y=y;}
// Full primary SkillMonst577 SrvSt46_AndrialSpray, source-anchored skill start table.
// 0x000000014042AB00
int sub_000000014042AB00(Game*g,Unit*u,int skillId,int level){auto target=Target(g,u);if(!target)return 0;auto skill=Used(u);if(!skill)return 0;SetX(skill,X(target));SetY(skill,Y(target));return 1;}
