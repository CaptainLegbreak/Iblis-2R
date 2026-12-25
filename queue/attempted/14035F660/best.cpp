struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
// The sixteen component choices of a monster, one byte each.
struct Components_14035F660
{
    unsigned char aChoice[16];              // 0x00
};
struct D2MonsterDataStrc
{
    void* p00;                              // 0x00
    Components_14035F660 tComponents;       // 0x08
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char pad008[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char pad018[0x28 - 0x18];
    D2SeedStrc tSeed;                       // 0x28
    char pad030[0x1BD - 0x30];
    unsigned char nDataSet;                 // 0x1BD
};
struct MonsterStats
{
    char pad00[0x15];
    unsigned char aComponentCount[16];      // 0x15
};
struct Presets_14035F660
{
    char pad00[3];
    unsigned char nCount;                   // 0x03
    Components_14035F660 aPresets[1];       // 0x04
};
MonsterStats* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150

__forceinline unsigned int SEED_RollA(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    return static_cast<unsigned int>(nSeed);
}
__forceinline int SEED_RollLimitedA(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    const unsigned int nRoll = SEED_RollA(pSeed);
    if ((nMax - 1) & nMax)
        return nRoll % static_cast<unsigned int>(nMax);
    return nRoll & (nMax - 1);
}
__forceinline unsigned int SEED_RollB(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}
__forceinline int SEED_RollLimitedB(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    const unsigned int nRoll = SEED_RollB(pSeed);
    if ((nMax - 1) & nMax)
        return nRoll % static_cast<unsigned int>(nMax);
    return nRoll & (nMax - 1);
}
inline Components_14035F660* MONSTER_GetComponents(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = pUnit->dwUnitType == 1 ? pUnit->pMonsterData : nullptr;
    return pData ? &pData->tComponents : nullptr;
}
inline int MONSTER_GetComponentCount(D2UnitStrc* pUnit, int nComponent)
{
    if (pUnit->dwUnitType != 1)
        return 0;
    MonsterStats* pRecord = sub_0000000140067150(pUnit->nDataSet, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->aComponentCount[nComponent];
}

// Chooses how a monster looks: one of the presets when it has any, else each of its sixteen components by itself.
// 0x000000014035F660
void sub_000000014035F660(const Presets_14035F660* pPresets, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    if (pPresets && pPresets->nCount != 0)
    {
        const int nPreset = SEED_RollLimitedA(&pUnit->tSeed, pPresets->nCount);
        Components_14035F660* pComponents = MONSTER_GetComponents(pUnit);
        if (pComponents)
            *pComponents = pPresets->aPresets[nPreset];
        return;
    }
    Components_14035F660* pComponents = MONSTER_GetComponents(pUnit);
    for (unsigned char i = 0; i < 16; ++i)
    {
        const int nCount = MONSTER_GetComponentCount(pUnit, i);
        pComponents->aChoice[i] = nCount ? SEED_RollLimitedB(&pUnit->tSeed, nCount) : 0;
    }
}
