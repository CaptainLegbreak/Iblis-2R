#include "D2Assert.h"
// SUnit.cpp754 target getter. The latter calls real ValidateTargetUnit first, then PATH_GetTargetUnit and excludes self.
struct D2GameStrc{char p[0x106];unsigned char version;};struct D2UnitStrc;struct Path{char p[0x70];D2UnitStrc*target;};
struct D2UnitStrc{int type;char p4[0x38-4];Path*path;char p40[0x12C-0x40];unsigned context;};
void Validate(D2GameStrc*,D2UnitStrc*); // 0x140378760
// iblis: differs full positively identified SUnit.cpp718/754 validation call has both game and unit; weak one-formal matched caller declaration discarded the second physical slot.
int sub_0000000140294290(D2UnitStrc*,int); // 0x140294290
struct Game;
struct Unit;
int sub_000000014045DB10(Game* pGame, Unit* pUnit, Unit* pTarget, int nSkill, int nLevel, bool bFlag); // 0x14045DB10
inline D2UnitStrc* Target(D2GameStrc*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto target=p->target;return target!=u?target:nullptr;}
// Runs the skill's hit on the unit's target when there is one and the check on it passes.
// 0x14045DA30
int sub_000000014045DA30(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    D2UnitStrc* pTarget = Target(pGame, pUnit);
    if (!pTarget || !sub_0000000140294290(pTarget, 0))
        return 0;
    return sub_000000014045DB10((Game*)pGame, (Unit*)pUnit, (Unit*)pTarget, nSkill, nLevel, false);
}
