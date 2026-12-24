#include "D2Assert.h"

struct Unit_14040F020;

struct Link_14040F020
{
    unsigned char aUnknown00[0x70];
    Unit_14040F020* pUnit;      // 0x70
};

struct Unit_14040F020
{
    int dwUnitType;                     // 0x00
    unsigned char aUnknown04[0x34];
    Link_14040F020* pLink;              // 0x38
};

inline Unit_14040F020* GetOther_14040F020(Unit_14040F020* pUnit)
{
    Link_14040F020* pLink = pUnit->pLink;
    if (!pLink)
        return 0;
    Unit_14040F020* pOther = pLink->pUnit;
    return pOther != pUnit ? pOther : 0;
}

void sub_000000014032D070(void* pGame);   // 0x000000014032D070
// iblis: differs this unit's own view of the types; same registers and sizes
int sub_000000014040EF50(void* pGame, Unit_14040F020* pUnit, Unit_14040F020* pOther);   // 0x000000014040EF50
// iblis: differs this unit's own view of the types; same registers and sizes

// Asserts the unit is present and not of type 5, then passes on the check of the other unit its link at 0x38 names.
// 0x000000014040F020
int sub_000000014040F020(void* pGame, Unit_14040F020* pUnit)
{
    sub_000000014032D070(pGame);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    Unit_14040F020* pOther = GetOther_14040F020(pUnit);
    if (pOther)
        return sub_000000014040EF50(pGame, pUnit, pOther);
    return 0;
}
