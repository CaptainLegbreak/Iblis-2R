// Spawns one of eight random objects (ids 725 to 730) at the target, or at the unit when there is no target, then
// marks the new unit and turns state 184 on for it.
#include "D2Assert.h"

struct D2GameStrc;
struct D2StatListStrc
{
    char p0[0x1C];
    int nFlags;                             // 0x1C
};
struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};
struct D2UnitStrc
{
    char p0[0x28];
    D2SeedStrc tSeed;                       // 0x28
    char p30[0x88 - 0x30];
    D2StatListStrc* pStatList;              // 0x88
    char p90[0x124 - 0x90];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagsEx;                 // 0x128
    char p12C[0x1BD - 0x12C];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_1401B75D0
{
    char p0[0x12];
    unsigned char nFlags;                   // 0x12
};
struct Tables_1404A2CA0
{
    char p0[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_1404A2CA0* pTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

void* sub_0000000140430680(D2GameStrc* pGame, D2UnitStrc* pUnit, int n18, int n1C, int n2C, short n30);   // 0x0000000140430680
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

namespace
{
__forceinline Tables_1404A2CA0* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pList)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pList) + 0xB30);
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
}

// 0x00000001404A2CA0
void sub_00000001404A2CA0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    D2UnitStrc* pSpawner = pTarget;
    if (!pTarget)
        pSpawner = pUnit;
    short aIds[8] = { 725, 725, 726, 726, 727, 728, 729, 730 };
    int aFlags[8] = { 8, 8, 8, 8, 8, 8, 8, 8 };
    int nRoll = SEED_RollLimitedRandomNumber(&pUnit->tSeed, 8);
    D2UnitStrc* pObject = (D2UnitStrc*)sub_0000000140430680(pGame, pSpawner, aIds[nRoll], aFlags[nRoll], 4, 0);
    if (!pObject)
        return;
    pObject->dwFlags |= 0x4000000;
    const int nState = 184;
    if (nState >= GetTables(pObject->nVersion)->nStates)
        return;
    D2StatListStrc* pList = pObject->pStatList;
    if (pList && pList->nFlags < 0)
    {
        unsigned int nOld = StateBits(pList)[nState >> 5];
        StateBits(pList)[nState >> 5] = nOld | (1u << (nState & 31));
        if (!(nOld & (1u << (nState & 31))))
        {
            unsigned char nVersion = pObject->nVersion;
            unsigned long long nOffset = (GetTables(nVersion)->nStates + 31) / 32;
            StateBits(pList)[(nState >> 5) + nOffset] |= 1u << (nState & 31);
            Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
            if (pRecord && (pRecord->nFlags & 2))
                pObject->dwFlagsEx |= 8;
        }
    }
    sub_00000001402AA2B0(pObject);
}
