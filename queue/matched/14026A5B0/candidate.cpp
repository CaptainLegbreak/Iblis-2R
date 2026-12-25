#include "D2Assert.h"
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}
inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
struct List_14026A5B0
{
    const short* pItems;                    // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct D2DataTablesStrc
{
    char pad000[0x1950];
    List_14026A5B0 aLists[1];                    // 0x1950
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct D2UnitStrc
{
    char pad000[0x28];
    D2SeedStrc tSeed;                       // 0x28
};

// A random entry of the version's list, or 0 without one.
// 0x000000014026A5B0
unsigned short sub_000000014026A5B0(unsigned char nVersion, D2UnitStrc* pUnit, int nList)
{
    if (!pUnit)
        return 0;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTablesStrc* pTables = g_aDataTables[nVersion].pDataTables;
    if (!pTables->aLists[nList].nCount)
        return 0;
    unsigned short nItem = pTables->aLists[nList].pItems[SEED_RollLimitedRandomNumber(&pUnit->tSeed, static_cast<int>(pTables->aLists[nList].nCount))];
    if (!nItem)
        return 0;
    return nItem;
}
