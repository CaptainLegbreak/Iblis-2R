// Rolls how many times a missile pierces (up to four) from its owner's pierce chance and stores it as stat 328.
// After Iblis-Codex MISSILE_RollPierce (client 0x1401BCED0); the game side seeds from the owner's stat 328 and 666.
struct D2StatListStrc;
struct StatRecord_1400F94C0;
struct D2SkillStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x88 - 0x08];
    D2StatListStrc* stats;                  // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2MissilesTxt
{
    char _unk0x00[0x24];
    unsigned char nMissileFlags[4];         // 0x24
};

// iblis: differs the same object, seen through the types this unit names
D2MissilesTxt* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
StatRecord_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140250EA0(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400F94C0* pRecord);   // 0x0000000140250EA0
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140250F10(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400F94C0* pRecord);   // 0x0000000140250F10
// iblis: differs the same object, seen through the types this unit names
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
D2UnitStrc* sub_00000001402826C0(D2UnitStrc* pUnit);   // 0x00000001402826C0
// iblis: differs the same object, seen through the types this unit names
int D2Common_11024(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType, int* pHasThrowBonus);   // 0x0000000140294340

// The helpers defined inline have no call here: the link inlined them.
union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};
__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % (unsigned int)nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

__forceinline void SEED_InitSeed(D2SeedStrc* pSeed, int nSeed)
{
    pSeed->nLowSeed = nSeed;
    pSeed->nHighSeed = 666;
}

inline int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }

    StatRecord_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }

    return sub_0000000140250EA0(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }

    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }

    StatRecord_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

// 0x00000001404075C0
void sub_00000001404075C0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pOwner)
{
    if (!pOwner || !pMissile || pMissile->dwUnitType != 3)
    {
        return;
    }

    switch (pOwner->dwUnitType)
    {
    case 0:
    case 1:
        break;
    default:
        return;
    }

    const D2MissilesTxt* pMissilesTxtRecord = sub_00000001400DD730(pGame->nDataSet, pMissile->dwClassId);
    if (!(pMissilesTxtRecord->nMissileFlags[0] & 4))
    {
        return;
    }

    int nChance = STATLIST_UnitGetStatValue(pOwner, 166, 0) + STATLIST_UnitGetStatValue(pOwner, 156, 0);
    if (pOwner->dwUnitType == 0)
    {
        D2UnitStrc* pItem = sub_00000001402826C0(pOwner);
        if (pItem)
        {
            nChance += D2Common_11024(pOwner, pItem, nullptr, 3, nullptr);
        }
    }

    if (!nChance)
    {
        return;
    }

    D2SeedStrc tSeed;
    SEED_InitSeed(&tSeed, STATLIST_GetUnitBaseStat(pOwner, 328, 0));
    int nPierce = 0;
    int bContinue = 1;
    do
    {
        if (nPierce >= 4)
        {
            break;
        }

        if ((int)(SEED_RollLimitedRandomNumber(&tSeed, 100)) < nChance)
        {
            ++nPierce;
        }
        else
        {
            bContinue = 0;
        }
    }
    while (bContinue);

    STATLIST_SetUnitStat(pMissile, 328, nPierce, 0);
}
