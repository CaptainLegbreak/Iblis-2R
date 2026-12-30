#include "D2Assert.h"

struct D2UnitStrc;

struct D2LevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct D2DrlgRoomStrc
{
    char p000[0x90];
    D2LevelStrc* pLevel;                    // 0x090
};

struct D2ActiveRoomStrc
{
    char p000[0x18];
    D2DrlgRoomStrc* data;                   // 0x018
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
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

struct D2GameStrc
{
    char p000[0x101];
    unsigned char b101;                     // 0x101
    char p102[0x2];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    int dwGameType;                         // 0x108
};
struct GameInfoBase_1403DE390
{
    unsigned char nDifficulty;              // 0x00
    unsigned char nVersion;                 // 0x01
    int n04;                                // 0x04
};

struct GameInfo_1403DE390 : GameInfoBase_1403DE390
{
    unsigned char b08;                      // 0x08
};

struct MonsterInfo_1403DE390
{
    GameInfo_1403DE390 tGame;               // 0x00
    int n0C, n10, n14, n18, n1C, n20, n24, n28, n2C, n30, n34;
};

struct D2MonsterDataStrc
{
    char p000[0x1A];
    unsigned short nTypeFlags;              // 0x01A
    char p01C[0x54];
    unsigned short wMonsterFlags;           // 0x070
    char p072[0x6];
    MonsterInfo_1403DE390 tInfo;            // 0x078
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x10];
    D2SeedStrc tSeed;                       // 0x028
};

struct D2DataTablesStrc
{
    char p000[0x108];
    int actCount;                              // 0x108
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Record_1401B7560
{
    char p000[0x1C0];
    int nParam1;                            // 0x1C0
    int nPeriodicDelay;                            // 0x1C4
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned char DATATBLS_GetActFromLevel(unsigned char nVersion, int nLevelId);   // 0x0000000140212520
struct PotionCodes_1415746B0
{
    int aCodes[3];                          // 0x00
};
extern const PotionCodes_1415746B0 g_00000001415746B0[16];   // 0x00000001415746B0

inline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}

inline bool IsPowerOf2(unsigned int n) { return (n & (n - 1)) == 0; }
inline int SEED_RollLimited(D2SeedStrc* pSeed, unsigned int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_Roll(pSeed) % (unsigned int)nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}
inline D2MonsterDataStrc* MONSTERS_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return nullptr;
    return pUnit->pMonsterData;
}
inline int MONSTERS_CheckMonsterFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return 0;
    return (pData->wMonsterFlags & nFlag) ? 1 : 0;
}
inline bool MONSTERS_GetInfo(D2UnitStrc* pUnit, MonsterInfo_1403DE390* pInfo)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return false;
    *pInfo = pData->tInfo;
    return true;
}
inline GameInfo_1403DE390 SUNIT_GetGameInfo(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameInfo_1403DE390 tInfo;
    tInfo.nDifficulty = pGame->nSlot;
    tInfo.b08 = pGame->b101;
    tInfo.nVersion = pGame->nItemsTxtVersion;
    tInfo.n04 = pGame->dwGameType;
    if (UNITS_GetUnitType(pUnit) == 1 && MONSTERS_CheckMonsterFlag(pUnit, 4))
    {
        MonsterInfo_1403DE390 tOwn;
        if (MONSTERS_GetInfo(pUnit, &tOwn))
            tInfo = tOwn.tGame;
    }
    return tInfo;
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

__forceinline int DATATBLS_GetNumActs(unsigned char nVersion)
{
    return GetTables(nVersion)->actCount;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}

inline int SKILLS_GetParam1(unsigned char nVersion, int nSkill)
{
    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(nVersion, nSkill);
    if (!pSkillsTxtRecord)
        return 0;
    return pSkillsTxtRecord->nParam1;
}

inline int SKILLS_GetParam2(unsigned char nVersion, int nSkill)
{
    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(nVersion, nSkill);
    if (!pSkillsTxtRecord)
        return 0;
    return pSkillsTxtRecord->nPeriodicDelay;
}

// Picks the potion that a skill turns up at the unit's place: healing, mana or rejuvenation, by the act and the difficulty.
// 0x0000000140423860
int sub_0000000140423860(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nSkillLevel)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    const int nAct = DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, nLevelId);
    if (nAct < 0 || nAct >= DATATBLS_GetNumActs(pGame->nItemsTxtVersion))
        return 0;
    const unsigned char nDifficulty = SUNIT_GetGameInfo(pGame, pUnit).nDifficulty;
    const int nIndex = nAct + nDifficulty * DATATBLS_GetNumActs(pGame->nItemsTxtVersion);
    int nKind = 0;
    const int nRoll = SEED_RollLimited(UNITS_GetSeed(pUnit), 100);
    const int nChance = SKILLS_GetParam1(pGame->nItemsTxtVersion, nSkill);
    if (nRoll < nChance)
        nKind = 1;
    else if (nRoll < nChance + SKILLS_GetParam2(pGame->nItemsTxtVersion, nSkill))
        nKind = 2;
    if (nIndex > 15)
        return 0;
    return g_00000001415746B0[nIndex].aCodes[nKind];
}
