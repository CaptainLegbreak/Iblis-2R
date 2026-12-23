#include "D2Assert.h"

struct D2UnitStrc;
struct D2MonUModTxt;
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
struct D2DifficultyLevelsTxt;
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
struct D2SkillsTxt
{
};
struct StatRecord;
struct StatList;
struct Style_140377340
{
    int nValue;                             // 0x00
    unsigned char nFirst;                   // 0x04
    unsigned char nSecond;                  // 0x05
    unsigned char nThird;                   // 0x06
};
struct D2MonLvlTxt
{
    int nValues[30];                        // 0x00
};
struct Record_14006CAE0
{
    char p00[0x32];
    short nBaseId;                          // 0x32
};
struct D2DifficultyLevelsTxt
{
    char p00[0x28];
    int dwChampionDmgBonus;                 // 0x28
    char p2C[0x58];
};
struct D2MonUModTxt
{
    char p00[0x1C];
    int nConstant;                          // 0x1C
};

// iblis: differs the same objects under the type names this unit uses
Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
// iblis: differs the same objects under the type names this unit uses
void sub_00000001402544F0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x00000001402544F0
void sub_00000001402571B0(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique);   // 0x00000001402571B0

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
    return &pTables->pMonUModTxt[nIndex];
}

__forceinline int GetMonUModConstant(unsigned char nVersion, int nIndex)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    if (nIndex >= static_cast<int>(pTables->nMonUModTxtRecordCount))
        return 0;
    D2MonUModTxt* pRecord = GetMonUModTxtRecord(pTables, nIndex);
    return pRecord ? pRecord->nConstant : 0;
}

inline D2DifficultyLevelsTxt* GetDifficultyLevelsTxtRecord(unsigned char nVersion, int nDifficulty)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    return &pTables->pDifficultyLevelsTxt[Min(Max(nDifficulty, 0), pTables->nDifficultyLevelsTxtRecordCount - 1)];
}

inline int GetMonsterBaseId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        const int nClassId = pUnit->dwClassId;
        Record_14006CAE0* pMonStats = sub_000000014006CAE0(pUnit->tableIndex, nClassId);
        return pMonStats ? pMonStats->nBaseId : nClassId;
    }
    return -1;
}

// MONSTERUNIQUE_UMod5_Strong (1.14d 0x005A17E0, body from Iblis-Codex): raises a unique monster's damage and attack rating.
// 0x00000001403D6010
void sub_00000001403D6010(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    D2GameStrc* pGame = pUnit->pUnkD8;
    if (!pGame)
        return;
    const Style_140377340 tStyle = sub_0000000140377340(pGame, pUnit);
    const unsigned char nDifficulty = tStyle.nFirst;
    int nDamage;
    int nToHit;
    if (bUnique)
    {
        const unsigned char nVersion = pGame->nItemsTxtVersion;
        nDamage = GetMonUModConstant(nVersion, 15);
        nToHit = GetMonUModConstant(nVersion, 13);
    }
    else
    {
        nDamage = GetMonUModConstant(pGame->nItemsTxtVersion, 14);
        nToHit = GetMonUModConstant(pGame->nItemsTxtVersion, 12);
    }
    D2DifficultyLevelsTxt* pDifficulty = GetDifficultyLevelsTxtRecord(pGame->nItemsTxtVersion, nDifficulty);
    if (pDifficulty)
    {
        nDamage = nDamage * pDifficulty->dwChampionDmgBonus / 100;
        nToHit = nToHit * pDifficulty->dwChampionDmgBonus / 100;
        const int nMonsterId = GetMonsterBaseId(pUnit);
        if (nMonsterId >= 0 && nMonsterId < GetTables(pGame->nItemsTxtVersion)->nMonStatsTxtRecordCount && static_cast<short>(nMonsterId) == 0x76)
            nDamage /= 2;
    }
    sub_00000001402544F0(pUnit, 25, nDamage);
    sub_00000001402544F0(pUnit, 119, nToHit);
}
