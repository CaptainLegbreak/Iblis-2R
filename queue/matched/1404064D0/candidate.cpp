#include "D2Assert.h"
struct Path;
struct Unit
{
    int type;                               // 0x00
    char pad4[0x34];
    Path* pDynamicPath;                     // 0x38
};
struct Path
{
    char pad[0x70];
    Unit* target;                           // 0x70
};
struct Game;
void sub_000000014032D070(Game*, Unit*);   // 0x000000014032D070
// iblis: differs actual complete SUnit.cpp718 validation has game/unit two-slot ABI; result ignored.
int sub_00000001404123C0(Game* pGame, Unit* pUnit, Unit* pTarget, int nParam1, int nParam2, bool bFlag);   // 0x00000001404123C0

// The unit's path target, unless the path targets the unit itself.
inline Unit* Target(Game* g, Unit* u)
{
    sub_000000014032D070(g, u);
    D2_ASSERT(u);
    D2_ASSERT(u->type != 5);
    auto p = u->pDynamicPath;
    if (!p)
        return nullptr;
    auto target = p->target;
    return target != u ? target : nullptr;
}

// When the unit's path targets a monster, passes it on to 0x1404123C0 with the flag set; 0 otherwise.
// 0x00000001404064D0
int sub_00000001404064D0(Game* pGame, Unit* pUnit, int nParam1, int nParam2)
{
    Unit* pTarget = Target(pGame, pUnit);
    if (!pTarget || pTarget->type != 1)
        return 0;
    return sub_00000001404123C0(pGame, pUnit, pTarget, nParam1, nParam2, true);
}
