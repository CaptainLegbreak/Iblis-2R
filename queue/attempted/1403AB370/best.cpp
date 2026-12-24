#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Linked_14006CB50
{
    char aData[0x128];
};

Linked_14006CB50* sub_000000014006CB50(uint8_t nVersion, int nIndex);   // 0x000000014006CB50

// MonStats2 record: the number of variants for each of the 16 components starts at +0x15.
struct MonStats2_1403AB370
{
    char unk0x00[0x15];
    uint8_t nComponents[16];                // 0x15
};

struct Seed_1403AB370
{
    unsigned int nLow;                      // 0x00
    unsigned int nHigh;                     // 0x04
};

struct MonsterData_1403AB370
{
    void* pMonStats;                        // 0x00
    uint8_t nComponent[16];                 // 0x08
};

struct Unit_1403AB370
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x10 - 0x08];
    MonsterData_1403AB370* pMonsterData;    // 0x10
    char unk0x18[0x28 - 0x18];
    Seed_1403AB370 tSeed;                   // 0x28
    char unk0x30[0x1BD - 0x30];
    uint8_t nVersion;                       // 0x1BD
};

// One preset look: a variant index for each of the 16 components.
struct ComponentSet_1403AB370
{
    uint8_t nComponent[16];
};

struct ComponentPresets_1403AB370
{
    char unk0x00[3];
    uint8_t nCount;                         // 0x03
    ComponentSet_1403AB370 aSets[1];        // 0x04
};

union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};

__forceinline unsigned int SEED_RollRandomNumber_1403AB370(Seed_1403AB370* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLow + pSeed->nHigh;
    pSeed->nHigh = (unsigned int)(nSeed >> 32);
    pSeed->nLow = (unsigned int)nSeed;
    return pSeed->nLow;
}

__forceinline unsigned int SEED_RollLimitedRandomNumber_1403AB370(Seed_1403AB370* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber_1403AB370(pSeed) % (unsigned int)nMax;
    return SEED_RollRandomNumber_1403AB370(pSeed) & (nMax - 1);
}

__forceinline unsigned int UNITS_Roll(Seed_1403AB370* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLow + pSeed->nHigh;
    pSeed->nHigh = tSeed.nHighSeed;
    pSeed->nLow = tSeed.nLowSeed;
    return pSeed->nLow;
}

__forceinline unsigned int UNITS_RollLimited(Seed_1403AB370* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return UNITS_Roll(pSeed) % (unsigned int)nMax;
    return UNITS_Roll(pSeed) & (nMax - 1);
}

__forceinline uint8_t* MONSTER_GetComponents_1403AB370(Unit_1403AB370* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->nComponent;
    return nullptr;
}

__forceinline MonStats2_1403AB370* MONSTER_GetMonStats2_1403AB370(Unit_1403AB370* pUnit)
{
    if (pUnit->dwUnitType == 1)
        return (MonStats2_1403AB370*)sub_000000014006CB50(pUnit->nVersion, pUnit->dwClassId);
    return nullptr;
}

// Picks a monster's component variants: a random preset look when presets are given, else a random variant per component.
// 0x00000001403AB370
void sub_00000001403AB370(ComponentPresets_1403AB370* pPresets, Unit_1403AB370* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;

    if (pPresets && pPresets->nCount)
    {
        const ComponentSet_1403AB370* pSet = &pPresets->aSets[(int)UNITS_RollLimited(&pUnit->tSeed, pPresets->nCount)];
        uint8_t* pComponents = MONSTER_GetComponents_1403AB370(pUnit);
        if (pComponents)
            *(ComponentSet_1403AB370*)pComponents = *pSet;
        return;
    }

    uint8_t* pComponents = MONSTER_GetComponents_1403AB370(pUnit);
    for (uint8_t i = 0; i < 16; ++i)
    {
        MonStats2_1403AB370* pMonStats2 = MONSTER_GetMonStats2_1403AB370(pUnit);
        pComponents[i] = pMonStats2 ? SEED_RollLimitedRandomNumber_1403AB370(&pUnit->tSeed, pMonStats2->nComponents[i]) : 0;
    }
}
