#include "D2Assert.h"
struct D2GameStrc;
struct D2UnitStrc;
struct Path{char p[0x70];D2UnitStrc*target;};
struct D2UnitStrc{int type;char p4[0x38-4];Path*path;char p40[0x12C-0x40];unsigned context;};
void sub_0000000140237D10(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140237D10
// iblis: differs the same objects under the type names this unit uses
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
int sub_000000014024D2D0(D2UnitStrc* pUnit,int includeDead);   // 0x000000014024D2D0
struct Game;
struct Unit;
int SKILLS_ExplodeCorpse(Game* pGame, Unit* pUnit, Unit* pTarget, int nSkill, int nLevel, bool bFlag); // 0x1404123C0
inline D2UnitStrc* Target(D2GameStrc*g,D2UnitStrc*u){sub_000000014032D070(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto target=p->target;return target!=u?target:nullptr;}

// Sets the unit's target, then runs skill 285's hit on it when the check on it passes.
// 0x000000014041AAC0
void sub_000000014041AAC0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pNewTarget, int nLevel)
{
    sub_0000000140237D10(pUnit, pNewTarget);
    D2UnitStrc* pTarget = Target(pGame, pUnit);
    if (pTarget && sub_000000014024D2D0(pTarget, 0))
        SKILLS_ExplodeCorpse((Game*)pGame, (Unit*)pUnit, (Unit*)pTarget, 0x11D, nLevel, false);
}
