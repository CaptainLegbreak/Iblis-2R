#include "D2Assert.h"

struct Unit_14045A820;

struct Link_14045A820
{
    unsigned char aUnknown00[0x70];
    Unit_14045A820* pUnit;      // 0x70
};

struct Unit_14045A820
{
    int dwUnitType;                     // 0x00
    unsigned char aUnknown04[0x34];
    Link_14045A820* pLink;              // 0x38
};

inline Unit_14045A820* GetOther_14045A820(Unit_14045A820* pUnit)
{
    Link_14045A820* pLink = pUnit->pLink;
    if (!pLink)
        return 0;
    Unit_14045A820* pOther = pLink->pUnit;
    return pOther != pUnit ? pOther : 0;
}

void sub_0000000140378760(void* pGame);   // 0x0000000140378760
// iblis: differs this unit's own view of the types; same registers and sizes
int sub_000000014045A750(void* pGame, Unit_14045A820* pUnit, Unit_14045A820* pOther);   // 0x000000014045A750
// iblis: differs this unit's own view of the types; same registers and sizes

// Asserts the unit is present and not of type 5, then passes on the check of the other unit its link at 0x38 names.
// 0x000000014045A820
int sub_000000014045A820(void* pGame, Unit_14045A820* pUnit)
{
    sub_0000000140378760(pGame);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    Unit_14045A820* pOther = GetOther_14045A820(pUnit);
    if (pOther)
        return sub_000000014045A750(pGame, pUnit, pOther);
    return 0;
}
