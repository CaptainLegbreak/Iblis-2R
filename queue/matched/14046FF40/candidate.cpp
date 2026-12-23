#include "D2Assert.h"

struct Unit_14046FF40;

struct Link_14046FF40
{
    unsigned char aUnknown00[0x70];
    Unit_14046FF40* pUnit;      // 0x70
};

struct Unit_14046FF40
{
    int dwUnitType;                     // 0x00
    unsigned char aUnknown04[0x34];
    Link_14046FF40* pLink;              // 0x38
};

inline Unit_14046FF40* GetOther_14046FF40(Unit_14046FF40* pUnit)
{
    Link_14046FF40* pLink = pUnit->pLink;
    if (!pLink)
        return 0;
    Unit_14046FF40* pOther = pLink->pUnit;
    return pOther != pUnit ? pOther : 0;
}

void sub_0000000140378760(void* pGame);   // 0x0000000140378760
struct D2UnitStrc;
int sub_0000000140294290(D2UnitStrc* pUnit,int includeDead);   // 0x0000000140294290

// Asserts the unit is present and not of type 5, then reports whether the other unit its link at 0x38 names passes
// 0x140294290.
// 0x000000014046FF40
int sub_000000014046FF40(void* pGame, Unit_14046FF40* pUnit)
{
    sub_0000000140378760(pGame);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    Unit_14046FF40* pOther = GetOther_14046FF40(pUnit);
    if (pOther && sub_0000000140294290((D2UnitStrc*)pOther, 0))
        return 1;
    return 0;
}
