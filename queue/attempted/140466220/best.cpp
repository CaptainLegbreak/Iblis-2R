#include "D2Assert.h"

struct Game;
struct Unit;
struct Unit_14027EC60;
struct Link_14027EC60;
struct D2UnitStrc;
void sub_000000014027EC60(Unit_14027EC60* pUnit, Link_14027EC60* pLink);   // 0x000000014027EC60
void sub_0000000140378760(Game* game, Unit* unit);   // 0x0000000140378760
int sub_0000000140294290(D2UnitStrc* pUnit, int includeDead);   // 0x0000000140294290
void sub_000000014045DB10(Game* pGame, Unit* pUnit, Unit* pOwner, int nSkill, int nLevel, bool bFlag);   // 0x000000014045DB10

struct UnitData_140466220
{
    char pad00[0x70];
    Unit* pOwner;                           // 0x70
};
struct Unit
{
    int dwUnitType;                         // 0x00
    char pad04[0x34];
    UnitData_140466220* pData;              // 0x38
};

// Area callback for skill 0x11D: links the target, updates it, then applies the skill from the target's live owner
// (when the owner is another unit) at the given level.
// 0x0000000140466220
void AreaCallback(Game* pGame, Unit* pUnit, Unit* pLink, int nLevel, int)
// iblis: differs declared returning int as an area callback; this body never sets a result
{
    sub_000000014027EC60(reinterpret_cast<Unit_14027EC60*>(pUnit), reinterpret_cast<Link_14027EC60*>(pLink));
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    if (pUnit->pData)
    {
        Unit* pOwner = pUnit->pData->pOwner;
        pOwner = pOwner != pUnit ? pOwner : nullptr;
        if (pOwner && sub_0000000140294290(reinterpret_cast<D2UnitStrc*>(pOwner), 0))
            sub_000000014045DB10(pGame, pUnit, pOwner, 0x11D, nLevel, false);
    }
}
