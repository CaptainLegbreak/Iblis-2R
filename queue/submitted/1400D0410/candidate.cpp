#include "D2Assert.h"
struct D2SeedStrc
{
    unsigned int nLowSeed;                    // 0x00
    unsigned int nHighSeed;                   // 0x04
};
struct StaticPath_1400D0410 { char pad00[0x10]; int nX; int nY; };   // 0x10
struct DynamicPath_1400D0410 { unsigned short n00; unsigned short nX; unsigned short n04; unsigned short nY; };   // 0x00
struct D2UnitStrc
{
    int type;                               // 0x00
    int classId;                            // 0x04
    int id;                                 // 0x08
    char pad0C[0x28 - 0x0C];
    D2SeedStrc tSeed;                       // 0x28
    char pad30[0x08];
    union
    {
        StaticPath_1400D0410* pStaticPath;  // 0x38
        DynamicPath_1400D0410* pDynamicPath;
    };
};
struct UnitHashTable_140067470;
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern bool g_0000000141DEBB3E;   // 0x0000000141DEBB3E
extern bool g_0000000141DEBB3F;   // 0x0000000141DEBB3F
extern int g_0000000141DEBDF0;   // 0x0000000141DEBDF0
extern UnitHashTable_140067470 g_0000000141DD0F10;   // 0x0000000141DD0F10
D2UnitStrc* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs this unit declares it on its own view of the same types
D2UnitStrc* sub_0000000140069990(int nClassId, int nX, int nY, int nUnitType, int nMode);   // 0x0000000140069990

static __forceinline int UNITS_GetX(const D2UnitStrc* pUnit)
{
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    }
    return pUnit->pDynamicPath ? pUnit->pDynamicPath->nX : 0;
}
static __forceinline int UNITS_GetY(const D2UnitStrc* pUnit)
{
    switch (pUnit->type)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}
static __forceinline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit) { D2_ASSERT(pUnit); return &pUnit->tSeed; }
static __forceinline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}
static __forceinline unsigned int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_Roll(pSeed) % (unsigned int)nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}
static __forceinline int SEED_RollRange(D2SeedStrc* pSeed, int nMin, int nMax) { return nMin < nMax ? nMin + SEED_RollLimited(pSeed, nMax - nMin) : nMin; }
static __forceinline int UNITS_GetId(const D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->id; }

static __forceinline bool PROGRESSION_IsHelperActive() { return g_0000000141DEBB3E; }
static __forceinline bool PROGRESSION_HasHelper()
{
    return g_0000000141DEBB3F && sub_0000000140067470(&g_0000000141DD0F10, g_0000000141DEBDF0 & 0x7F, g_0000000141DEBDF0, 1);
}
static __forceinline void PROGRESSION_SpawnHelpers(int nX, int nY)
{
    if (!g_0000000141DEBB3E)
        return;
    const int nCount = SEED_RollRange(UNITS_GetSeed(sub_000000014006B290(g_PlayerIndex)), 2, 5);
    for (int i = 0; i < nCount; ++i)
    {
        const int nAtX = nX + i % 2;
        const int nAtY = nY + i % 2;
        g_0000000141DEBDF0 = UNITS_GetId(sub_0000000140069990(0x95, nAtX, nAtY, 1, 1));
        g_0000000141DEBB3F = true;
    }
}

// Puts two to four of the helper's monsters beside the object, once, while the quest helper is on.
// 0x00000001400D0410
bool sub_00000001400D0410(D2UnitStrc* pObject)
{
    if (PROGRESSION_IsHelperActive() && !PROGRESSION_HasHelper())
    {
        const int nY = UNITS_GetY(pObject);
        const int nX = UNITS_GetX(pObject);
        PROGRESSION_SpawnHelpers(nX, nY);
    }
    return true;
}
