// After Iblis-Codex's MONSTERS_HirelingInit (1.14d, Source/D2Common/MONSTERS/Monsters.cpp).
// The helpers defined inline have no call here: the link inlined them.
#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))

struct Record_1402B5AA0
{
    short nKey;                             // 0x00
    char unk0x02[0x02];
    int nId;                                // 0x04
    char unk0x08[0x10];
    int nGold;                              // 0x18
    int nLevel;                             // 0x1C
    int nExpPerLevel;                        // 0x20
    int dwHitpoints;                        // 0x24
    int dwHitpointsPerLvl;                  // 0x28
    int dwDefense;                          // 0x2C
    int dwDefensePerLvl;                    // 0x30
    int nStr;                               // 0x34
    int nStrPerLvl;                         // 0x38
    int nDex;                               // 0x3C
    int nDexPerLvl;                         // 0x40
    char unk0x44[0x08];
    int nDmgMin;                            // 0x4C
    int nDmgMax;                            // 0x50
    int nDmgPerLvl;                         // 0x54
    char unk0x58[0x24];
    int nLevelRange;                        // 0x7C
};
struct D2HirelingInitStrc
{
    int nId;                                // 0x00
    int nLevel;                             // 0x04
    int nHitpoints;                         // 0x08
    int nStrength;                          // 0x0C
    int nDexterity;                         // 0x10
    int nGold;                              // 0x14
    int nExperience;                        // 0x18
    int nDefense;                           // 0x1C
    int nMinDamage;                         // 0x20
    int nMaxDamage;                         // 0x24
    int field_34;                           // 0x28
    unsigned short nFlags;                  // 0x2C
};
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    char unk0x000[0x88];
    StatList* stats;                        // 0x88
    char unk0x090[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

Record_1402B5AA0* DATATBLS_GetNextHirelingTxtRecordFromActAndDifficulty(unsigned char nVersion, int bExpansion, int nAct, int nDifficulty, Record_1402B5AA0* pPrevious);   // 0x00000001402B5D20
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10

inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}
inline void SEED_InitSeed(D2SeedStrc* pSeed)
{
    pSeed->nLowSeed = 0;
    pSeed->nHighSeed = 666;
}
inline void SEED_InitLowSeed(D2SeedStrc* pSeed, int nLowSeed)
{
    pSeed->nLowSeed = nLowSeed;
    pSeed->nHighSeed = 666;
}
inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}
inline unsigned int ITEMS_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, (nStat << 16) + nLayer, pRecord);
}

// Rolls a new hireling for an act and difficulty from the hiring monster's seed, with stats for its level.
// 0x00000001402D4EF0
int MONSTERS_HirelingInit(int bExpansion, D2UnitStrc* pMonster, int nLowSeed, int nAct, int nDifficulty, D2HirelingInitStrc* pHirelingInit)
{
    Record_1402B5AA0* pRecords[16];
    D2SeedStrc tSeed;

    SEED_InitSeed(&tSeed);
    SEED_InitLowSeed(&tSeed, nLowSeed);

    int nEntries = 0;
    Record_1402B5AA0* pRecord = 0;
    pRecords[0] = 0;
    while (1)
    {
        pRecord = DATATBLS_GetNextHirelingTxtRecordFromActAndDifficulty(GetVersion(pMonster), bExpansion, nAct, nDifficulty, pRecord);
        if (!pRecord)
            break;
        pRecords[nEntries] = pRecord;
        ++nEntries;
    }

    if (!nEntries)
        return 0;

    Record_1402B5AA0* pHirelingTxtRecord = pRecords[ITEMS_RollLimitedRandomNumber(&tSeed, nEntries)];
    pHirelingInit->nId = pHirelingTxtRecord->nId;

    const int nBaseLevel = STATLIST_UnitGetStatValue(pMonster, 12, 0) - pHirelingTxtRecord->nLevelRange;
    int nLevel = nBaseLevel + ITEMS_RollLimitedRandomNumber(&tSeed, pHirelingTxtRecord->nLevelRange);
    if (nLevel < 2)
        nLevel = 2;

    const int nLevelUps = nLevel - pHirelingTxtRecord->nLevel;
    nLevel = pHirelingTxtRecord->nLevel + nLevelUps;
    pHirelingInit->nLevel = nLevel;

    pHirelingInit->nHitpoints = pHirelingTxtRecord->dwHitpoints + nLevelUps * pHirelingTxtRecord->dwHitpointsPerLvl;
    pHirelingInit->nHitpoints = D2_MAX(pHirelingInit->nHitpoints, 40);

    pHirelingInit->nStrength = pHirelingTxtRecord->nStr + (nLevelUps * pHirelingTxtRecord->nStrPerLvl >> 3);
    pHirelingInit->nStrength = D2_MAX(pHirelingInit->nStrength, 10);

    pHirelingInit->nDexterity = pHirelingTxtRecord->nDex + (nLevelUps * pHirelingTxtRecord->nDexPerLvl >> 3);
    pHirelingInit->nDexterity = D2_MAX(pHirelingInit->nDexterity, 10);

    pHirelingInit->nGold = pHirelingTxtRecord->nGold * (15 * nLevelUps + 100) / 100;
    pHirelingInit->nGold = D2_MAX(pHirelingTxtRecord->nGold, pHirelingInit->nGold);

    pHirelingInit->nExperience = (nLevel + 1) * pHirelingTxtRecord->nExpPerLevel * nLevel * nLevel;
    pHirelingInit->nExperience = D2_MAX(pHirelingInit->nExperience, 0);

    pHirelingInit->nDefense = pHirelingTxtRecord->dwDefense + nLevelUps * pHirelingTxtRecord->dwDefensePerLvl;
    pHirelingInit->nDefense = D2_MAX(pHirelingInit->nDefense, 0);

    pHirelingInit->nMinDamage = pHirelingTxtRecord->nDmgMin + (nLevelUps * pHirelingTxtRecord->nDmgPerLvl >> 3);
    pHirelingInit->nMinDamage = D2_MAX(pHirelingInit->nMinDamage, 0);

    pHirelingInit->nMaxDamage = pHirelingTxtRecord->nDmgMax + (nLevelUps * pHirelingTxtRecord->nDmgPerLvl >> 3);
    pHirelingInit->nMaxDamage = D2_MAX(pHirelingInit->nMaxDamage, 1);

    pHirelingInit->field_34 = 1;
    pHirelingInit->nFlags = 0;
    return 1;
}
