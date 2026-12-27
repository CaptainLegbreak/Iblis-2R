#include "D2Assert.h"

struct D2UnitStrc;
struct D2MonUModTxt;
struct D2DifficultyLevelsTxt;
struct UnitEvent;
struct D2SkillListStrc;
struct D2StatListStrc;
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
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x000
    unsigned short nX;                      // 0x002
    unsigned short nOffsetY;                // 0x004
    unsigned short nY;                      // 0x006
    char p008[0x68];
    D2UnitStrc* pTargetUnit;                // 0x070
};
struct D2StaticPathStrc
{
    char p000[0x10];
    int nX;                                 // 0x010
    int nPosY;                              // 0x014
};
struct D2AiControlStrc
{
    char p000[0x60];
    D2GameStrc* pGame;                      // 0x060
    int dwOwnerGUIDEx;                      // 0x068
    int nOwnerType;                         // 0x06C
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
struct D2MissileDataStrc
{
    char p000[0x30];
    int nTargetX;                           // 0x030
    int nTargetY;                           // 0x034
};
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    union { D2MonsterDataStrc* pMonsterData; D2MissileDataStrc* pMissileData; D2PlayerDataStrc* pPlayerData; };// 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0x48];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x48];
    D2GameStrc* pUnkD8;                      // 0x0D8
    char p0E0[0x20];
    D2SkillListStrc* pSkills;               // 0x100
    char p108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x14];
    UnitEvent* pEvents;                     // 0x148
    char p150[0x6D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
    char p000[0xF60];
    int nMonStatsTxtRecordCount;            // 0xF60
    char pF64[0x1E4];
    int nMonLvls;                           // 0x1148
    char p114C[0x2FC];
    D2MonUModTxt* pMonUModTxt;              // 0x1448
    unsigned long long nMonUModTxtRecordCount;// 0x1450
    char p1458[0xA0];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt;// 0x14F8
    int nDifficultyLevelsTxtRecordCount;    // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct StatRecord;
struct StatList;
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int GetTotal(StatList* pStats, int nLayerStat, StatRecord* pRecord);   // 0x000000014020BB70
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
void MONSTERUNIQUE_ApplyMonsterPenalty(D2UnitStrc* pUnit, int nMode, int bApply);   // 0x00000001403D8960
struct D2MonUModTxt
{
    char p00[0x1C];
    int nConstant;                          // 0x1C
};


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
inline int STATLIST_GetUnitStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = reinterpret_cast<StatList*>(pUnit->stats);
    if (!pStats)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, (nStat << 16) + nLayer, reinterpret_cast<StatRecord*>(pRecord));
}
inline void MONSTERS_SetTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag, bool bSet)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return;
    if (bSet)
        pData->nTypeFlags |= nFlag;
    else
        pData->nTypeFlags &= ~nFlag;
}
struct Record_140265E50
{
    char p00[0x48];
    int aDamage[2][3];                      // 0x48
    char p60[0x18];
};
Record_140265E50* sub_0000000140265E50(unsigned char nVersion, int nIndex);   // 0x0000000140265E50

void sub_000000014020E6B0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014020E6B0

struct D2DifficultyLevelsTxt
{
    char p00[0x28];
    int nChampionDmgBonus;                  // 0x28
    char p2C[0x58];
};
struct D2MonStatsTxt
{
    char p00[0x32];
    short nBaseId;                          // 0x32
    char p34[0x34];
    short nVelocity;                        // 0x68
};
struct D2StatChangeEventStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    int nStat;                              // 0x08
    int nValue;                             // 0x0C
};
D2MonStatsTxt* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
// iblis: differs the same object, seen through the types this unit names
void STATLIST_AddStat(unsigned char nTableIndex, D2StatListStrc* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E2F0
// iblis: differs the same object, seen through the types this unit names
char* sub_0000000140244490();   // 0x0000000140244490
// iblis: differs the registry is read here as raw bytes to reach its event list at 0x5C8
void sub_000000014006E4A0(char* pTarget, const D2StatChangeEventStrc* pEvent);   // 0x000000014006E4A0
// iblis: differs the payload it passes on is the caller's own event value; here a stat-change event

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int Min(int a, int b)
{
    return a < b ? a : b;
}

inline int Max(int a, int b)
{
    return a > b ? a : b;
}

__forceinline D2MonUModTxt* GetMonUModTxtRecord(D2DataTablesStrc* pTables, int nIndex)
{
    
    if (static_cast<unsigned int>(nIndex) >= pTables->nMonUModTxtRecordCount)
        return nullptr;
    return &pTables->pMonUModTxt[static_cast<unsigned int>(nIndex)];
}
__forceinline int GetMonUModConstant(unsigned char nVersion, int nIndex)
{
    if (nIndex < 0 || nIndex >= static_cast<int>(GetTables(nVersion)->nMonUModTxtRecordCount))
        return 0;
    D2MonUModTxt* pRecord = GetMonUModTxtRecord(GetTables(nVersion), nIndex);
    if (!pRecord)
        return 0;
    return pRecord->nConstant;
}
inline int Clamp(int n, int nMin, int nMax)
{
    n = n > nMin ? n : nMin;
    if (n < nMax)
        return n;
    return nMax;
}
// 0x14020E6B0, inlined here (the two calls before it stay calls)
__forceinline void STATLIST_AddUnitStat(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!nValue)
        return;
    D2_ASSERT(pUnit);
    STATLIST_AddStat(pUnit->tableIndex, pUnit->stats, nStat, nValue, 0);
    if (nValue > 0)
    {
        D2StatChangeEventStrc tEvent = { pUnit, nStat, nValue };
        sub_000000014006E4A0(sub_0000000140244490() + 0x5C8, &tEvent);
    }
}
inline int ClampDifficulty(int nDifficulty, D2DataTablesStrc* pTables)
{
    return (nDifficulty > 0 ? nDifficulty : 0) < pTables->nDifficultyLevelsTxtRecordCount - 1 ? (nDifficulty > 0 ? nDifficulty : 0) : pTables->nDifficultyLevelsTxtRecordCount - 1;
}
inline D2DifficultyLevelsTxt* GetDifficultyLevelsTxtRecord(unsigned char nVersion, int nDifficulty)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    return &pTables->pDifficultyLevelsTxt[ClampDifficulty(nDifficulty, pTables)];
}
inline int CUNIT_GetMonsterBaseId(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return -1;
    int nId = pUnit->dwClassId;
    D2MonStatsTxt* pRecord = sub_00000001400670E0(pUnit->tableIndex, nId);
    if (pRecord)
        nId = pRecord->nBaseId;
    return nId;
}
inline short CUNIT_ValidateMonsterId(unsigned char nVersion, int nMonsterId)
{
    if (nMonsterId < 0 || nMonsterId >= GetTables(nVersion)->nMonStatsTxtRecordCount)
        return -1;
    return static_cast<short>(nMonsterId);
}

#define MIN_OF(a, b) ((a) < (b) ? (a) : (b))
#define MAX_OF(a, b) ((a) > (b) ? (a) : (b))

__forceinline int DATATBLS_GetNumMonLvls(unsigned char nVersion)
{
    return GetTables(nVersion)->nMonLvls;
}

// Makes a possessed monster strong for its level: fire damage of its own on top of the champion's changes.
// 0x00000001403D8CA0
void sub_00000001403D8CA0(D2UnitStrc* pUnit, int nUMod, int bUnique)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return;
    D2GameStrc* pGame = pUnit->pUnkD8;
    if (!pGame)
        return;
    if (!bUnique)
        return;
    const GameInfo_1403DE390& tInfo = SUNIT_GetGameInfo(pGame, pUnit);
    MONSTERS_SetTypeFlag(pUnit, 0x40, 1);
    STATLIST_SetUnitStat(pUnit, 0x24, 0x50, 0);
    MONSTERUNIQUE_ApplyMonsterPenalty(pUnit, nUMod, bUnique);
    const int nDifficulty = MIN_OF(MAX_OF(tInfo.nDifficulty, 0), 2);
    const int bExpansion = tInfo.b08 || tInfo.n04 ? 1 : 0;
    int nLevel = STATLIST_GetUnitStat(pUnit, 12, 0);
    nLevel = MIN_OF(MAX_OF(nLevel, 1), DATATBLS_GetNumMonLvls(pGame->nItemsTxtVersion) - 1);
    Record_140265E50* pMonLvl = sub_0000000140265E50(pGame->nItemsTxtVersion, nLevel);
    if (!pMonLvl)
        return;
    int nMin = pMonLvl->aDamage[bExpansion][nDifficulty];
    int nMax = pMonLvl->aDamage[bExpansion][nDifficulty];
    nMin = nMin * GetMonUModConstant(pGame->nItemsTxtVersion, nDifficulty + 0x16) / 100;
    nMax = nMax * GetMonUModConstant(pGame->nItemsTxtVersion, nDifficulty + 0x19) / 100;
    sub_000000014020E6B0(pUnit, 0x36, nMin);
    sub_000000014020E6B0(pUnit, 0x37, nMax);
    STATLIST_AddUnitStat(pUnit, 0x38, 0x96);
}
