#include "D2Assert.h"

struct Unit_1404247B0;

struct Link_1404247B0
{
    unsigned char aUnknown00[0x70];
    Unit_1404247B0* pUnit;      // 0x70
};

struct Unit_1404247B0
{
    int dwUnitType;                     // 0x00
    unsigned char aUnknown04[0x34];
    Link_1404247B0* pLink;              // 0x38
};

inline Unit_1404247B0* GetOther_1404247B0(Unit_1404247B0* pUnit)
{
    Link_1404247B0* pLink = pUnit->pLink;
    if (!pLink)
        return 0;
    Unit_1404247B0* pOther = pLink->pUnit;
    return pOther != pUnit ? pOther : 0;
}

void sub_000000014032D070(void* pGame);   // 0x000000014032D070
struct D2UnitStrc;
int sub_000000014024D2D0(D2UnitStrc* pUnit,int includeDead);   // 0x000000014024D2D0

// Asserts the unit is present and not of type 5, then reports whether the other unit its link at 0x38 names passes
// 0x14024D2D0.
// 0x00000001404247B0
int sub_00000001404247B0(void* pGame, Unit_1404247B0* pUnit)
{
    sub_000000014032D070(pGame);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    Unit_1404247B0* pOther = GetOther_1404247B0(pUnit);
    if (pOther && sub_000000014024D2D0((D2UnitStrc*)pOther, 0))
        return 1;
    return 0;
}
