#include "D2Assert.h"

struct D2UnitStrc;
struct D2MonUModTxt;
struct D2DifficultyLevelsTxt;
struct UnitEvent;
struct D2SkillListStrc;
struct D2StatListStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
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
struct D2MonsterDataStrc
{
    char p000[0x38];
    D2AiControlStrc* pAiControl;            // 0x038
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
    char p000[0xF98];
    int nMonStatsTxtRecordCount;            // 0xF98
    char pF9C[0x4CC];
    D2MonUModTxt* pMonUModTxt;              // 0x1468
    unsigned long long nMonUModTxtRecordCount;// 0x1470
    char p1478[0xA0];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt;// 0x1518
    int nDifficultyLevelsTxtRecordCount;    // 0x1520
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct StatRecord;
struct StatList;
struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};
struct D2MonUModTxt
{
    char p00[0x1C];
    int nConstant;                          // 0x1C
};

Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340
void sub_00000001402544F0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x00000001402544F0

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
D2MonStatsTxt* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
// iblis: differs the same object, seen through the types this unit names
void STATLIST_AddStat(unsigned char nTableIndex, D2StatListStrc* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254130
// iblis: differs the same object, seen through the types this unit names
char* sub_000000014028B4C0();   // 0x000000014028B4C0
// iblis: differs the registry is read here as raw bytes to reach its event list at 0x5C8
void sub_00000001400780C0(char* pTarget, const D2StatChangeEventStrc* pEvent);   // 0x00000001400780C0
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
    if (nIndex >= static_cast<int>(pTables->nMonUModTxtRecordCount))
        return nullptr;
    if (static_cast<unsigned int>(nIndex) >= pTables->nMonUModTxtRecordCount)
        return nullptr;
    return &pTables->pMonUModTxt[static_cast<unsigned int>(nIndex)];
}
__forceinline int GetMonUModConstant(unsigned char nVersion, int nIndex)
{
    if (nIndex >= static_cast<int>(GetTables(nVersion)->nMonUModTxtRecordCount))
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
// 0x1402544F0, inlined here (the two calls before it stay calls)
__forceinline void STATLIST_AddUnitStat(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!nValue)
        return;
    D2_ASSERT(pUnit);
    STATLIST_AddStat(pUnit->tableIndex, pUnit->stats, nStat, nValue, 0);
    if (nValue > 0)
    {
        D2StatChangeEventStrc tEvent = { pUnit, nStat, nValue };
        sub_00000001400780C0(sub_000000014028B4C0() + 0x5C8, &tEvent);
    }
}
inline int ClampDifficulty(unsigned char nDifficulty, D2DataTablesStrc* pTables)
{
    int n = nDifficulty;
    if (nDifficulty <= 0)
        n = 0;
    return n < pTables->nDifficultyLevelsTxtRecordCount - 1 ? n : pTables->nDifficultyLevelsTxtRecordCount - 1;
}
inline D2DifficultyLevelsTxt* GetDifficultyLevelsTxtRecord(unsigned char nVersion, unsigned char nDifficulty)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    return &pTables->pDifficultyLevelsTxt[ClampDifficulty(nDifficulty, pTables)];
}
inline int CUNIT_GetMonsterBaseId(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return -1;
    int nId = pUnit->dwClassId;
    D2MonStatsTxt* pRecord = sub_000000014006CAE0(pUnit->tableIndex, nId);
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

// Makes a champion or possessed monster stronger: damage and to-hit from its mod constants, and its speed by kind.
// 0x00000001403D5290
void MONSTERUNIQUE_ApplyMonsterPenalty(D2UnitStrc* pUnit, unsigned char nMode, int bApply)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    D2GameStrc* pGame = pUnit->pUnkD8;
    if (!pGame)
        return;
    const unsigned char nVersion = pUnit->tableIndex;
    D2MonStatsTxt* pMonStatsTxtRecord = sub_000000014006CAE0(nVersion, pUnit->dwClassId);
    if (!pMonStatsTxtRecord || !bApply)
        return;
    const unsigned char nDifficulty = sub_0000000140377340(pGame, pUnit).nFirst;
    int nDamage = GetMonUModConstant(nVersion, 11);
    int nToHit = GetMonUModConstant(nVersion, 10);
    D2DifficultyLevelsTxt* pDifficulty = GetDifficultyLevelsTxtRecord(nVersion, nDifficulty);
    if (pDifficulty)
    {
        nDamage = nDamage * pDifficulty->nChampionDmgBonus / 100;
        nToHit = nToHit * pDifficulty->nChampionDmgBonus / 100;
        if (CUNIT_ValidateMonsterId(nVersion, CUNIT_GetMonsterBaseId(pUnit)) == 0x76)
            nDamage /= 2;
    }
    sub_00000001402544F0(pUnit, 25, nDamage);
    sub_00000001402544F0(pUnit, 119, nToHit);
    if (pMonStatsTxtRecord->nVelocity <= 0 || nMode == 36)
        return;
    switch (nMode)
    {
    case 36:
        STATLIST_AddUnitStat(pUnit, 67, -33);
        break;
    case 37:
    {
        int nVelocity = 0x800 / pMonStatsTxtRecord->nVelocity - 0x80;
        nVelocity = Clamp(nVelocity, 10, 100);
        STATLIST_AddUnitStat(pUnit, 67, nVelocity);
        break;
    }
    default:
        STATLIST_AddUnitStat(pUnit, 67, 20);
        break;
    }
}
