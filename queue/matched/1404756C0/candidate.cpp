#include "D2Assert.h"
// Full ordinary SkillMonst and SUnit.cpp754 target getter. The latter calls real ValidateTargetUnit first, then PATH_GetTargetUnit and excludes self.
struct D2GameStrc{char p[0x106];unsigned char version;};struct D2UnitStrc;struct Path{char p[0x70];D2UnitStrc*target;};
struct D2UnitStrc{int type;char p4[0x38-4];Path*path;char p40[0x12C-0x40];unsigned context;};
void Validate(D2GameStrc*,D2UnitStrc*); // 0x140378760
// iblis: differs full positively identified SUnit.cpp718/754 validation call has both game and unit; weak one-formal matched caller declaration discarded the second physical slot.
void Drain(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,unsigned char); // 0x14039B150
// iblis: differs the same object under the type this unit uses
void FreeCombat(D2GameStrc*,D2UnitStrc*,D2UnitStrc*); // 0x140398F00
int StartSkill(D2GameStrc*,D2UnitStrc*,int,int,int); // 0x1403B1AA0
inline D2UnitStrc* Target(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto target=p->target;return target!=u?target:nullptr;}
// 0x1404756C0
int FireHit(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto target=Target(g,u);if(!target)return 0;Drain(g,u,target,0,1);FreeCombat(g,u,target);return StartSkill(g,u,skill,level,0);}
