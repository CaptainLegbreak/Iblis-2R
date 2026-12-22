#include "D2Assert.h"

struct Seed { unsigned int low; unsigned int high; };

struct D2UnitStrc
{
    int dwUnitType;                               // 0x000
    unsigned int cls;                       // 0x004
    unsigned int id;                        // 0x008
    int mode;                               // 0x00C
    char a10[0x18];
    Seed pSeed;                              // 0x028
};

struct Unit;
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

// Unit-search callback: picks, at random, a dead player or monster 3 to 25 away from the searcher and more
// than 7 away from the local player.
// 0x0000000140134860
int sub_0000000140134860(D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc** ppPick, int* pnDistance)
{
    if (!pTarget || (unsigned int)pTarget->dwUnitType > 1)
        return 0;
    if (pTarget->mode)
    {
        if (pTarget->dwUnitType == 0)
        {
            if (pTarget->mode != 0x11)
                return 0;
        }
        else if (pTarget->mode != 0xC)
            return 0;
    }
    int nDistance = UNITS_GetDistanceToOtherUnit((D2UnitStrc*)((Unit*)pUnit), (D2UnitStrc*)pTarget);
    if ((unsigned int)(nDistance - 3) > 0x16)
        return 0;
    if (UNITS_GetDistanceToOtherUnit((D2UnitStrc*)((Unit*)pTarget), (D2UnitStrc*)(sub_0000000140073B10(g_PlayerIndex))) <= 7)
        return 0;
    D2_ASSERT(pUnit);
    unsigned long long n = 0x6AC690C5ull * pUnit->pSeed.low + pUnit->pSeed.high;
    pUnit->pSeed.low = (unsigned int)n;
    pUnit->pSeed.high = (unsigned int)(n >> 32);
    if (n & 1)
    {
        *pnDistance = nDistance;
        *ppPick = pTarget;
    }
    return 0;
}
