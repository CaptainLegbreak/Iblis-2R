// 0x000000014034B620  D2Common\src\Units\Units.cpp
// D2R-only: caches two per-unit values keyed by unit type and class, recomputing them when either changes.
#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;
    int dwClassId;
    char _unk0x08[0x170];
    int nCachedUnitType;        // +0x178
    int nCachedClassId;         // +0x17C
    int nCachedValueA;          // +0x180
    int nCachedValueB;          // +0x184
};

int sub_00000001403481E0(D2UnitStrc* pUnit);   // 0x00000001403481E0
int sub_00000001403482C0(D2UnitStrc* pUnit);   // 0x00000001403482C0

// 0x000000014034B620
int sub_000000014034B620_GetCachedValue(D2UnitStrc* pUnit)
{
#line 1792 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);

    if (pUnit->nCachedUnitType == pUnit->dwUnitType && pUnit->nCachedClassId == pUnit->dwClassId)
    {
#line 1804 "D2Common\\src\\Units\\Units.cpp"
        D2_ASSERT(pUnit->nCachedValueB == sub_00000001403482C0(pUnit));
    }
    else
    {
        pUnit->nCachedUnitType = pUnit->dwUnitType;
        pUnit->nCachedClassId = pUnit->dwClassId;
        pUnit->nCachedValueA = sub_00000001403481E0(pUnit);
        pUnit->nCachedValueB = sub_00000001403482C0(pUnit);
    }

    return pUnit->nCachedValueB;
}
