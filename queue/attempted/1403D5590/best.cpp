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
    char p000[0x1A];
    unsigned short nTypeFlags;              // 0x01A
    char p01C[0x1C];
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
    char p000[0x1180];
    int nMonLvlTxtRecordCount;              // 0x1180
    char p1184[0x2E4];
    D2MonUModTxt* pMonUModTxt;              // 0x1468
    unsigned long long nMonUModTxtRecordCount;// 0x1470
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
struct D2MonUModTxt
{
    char p00[0x1C];
    int nConstant;                          // 0x1C
};

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
// iblis: differs the same objects under the type names this unit uses
Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340
D2MonLvlTxt* sub_00000001402ADBC0(unsigned char nVersion, int nLevel);   // 0x00000001402ADBC0
// iblis: differs the same objects under the type names this unit uses
void sub_00000001402544F0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x00000001402544F0
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
void MONSTERUNIQUE_ApplyMonsterPenalty(D2UnitStrc* pUnit, unsigned char nMode, int bApply);   // 0x00000001403D5290
void STATLIST_AddStat(unsigned char nTableIndex, D2StatListStrc* pStats, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254130
struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const void* pEvent);   // 0x00000001400780C0
struct StatChange
{
    D2UnitStrc* pUnit;                      // 0x00
    int nStat;                              // 0x08
    int nAmount;                            // 0x0C
};

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int GetStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, (nStat << 16) + nLayer, pRecord);
}

inline int ClampDifficulty(unsigned char nDifficulty)
{
return nDifficulty ? (nDifficulty >= 2 ? 2 : (nDifficulty > 0 ? nDifficulty : 0)) : 0;
}

inline int Min(int a, int b)
{
    return a < b ? a : b;
}

inline int Clamp(int n, int lo, int hi)
{
    return n < lo ? lo : (n > hi ? hi : n);
}

inline int Max(int a, int b)
{
    return a < b ? b : a;
}

__forceinline D2MonUModTxt* GetMonUModTxtRecord(D2DataTablesStrc* pTables, int nIndex)
{
    if (nIndex >= static_cast<int>(pTables->nMonUModTxtRecordCount))
        return nullptr;
    const unsigned long long nEntry = static_cast<unsigned int>(nIndex);
    return nEntry < pTables->nMonUModTxtRecordCount ? &pTables->pMonUModTxt[nEntry] : nullptr;
}

__forceinline int GetMonUModConstant(unsigned char nVersion, int nIndex)
{
    D2MonUModTxt* pRecord = GetMonUModTxtRecord(GetTables(nVersion), nIndex);
    return pRecord ? pRecord->nConstant : 0;
}

inline D2MonLvlTxt* GetMonLvlTxtRecord(unsigned char nVersion, int nLevel)
{
    return sub_00000001402ADBC0(nVersion, Max(1, Min(nLevel, GetTables(nVersion)->nMonLvlTxtRecordCount - 1)) );
}

__forceinline void AddUnitStat(D2UnitStrc* pUnit, int nStat, int nAmount)
{
    if (!nAmount)
        return;
    D2_ASSERT(pUnit);
    STATLIST_AddStat(pUnit->tableIndex, pUnit->stats, nStat, nAmount, 0);
    if (nAmount > 0)
    {
        StatChange tChange = { pUnit, nStat, nAmount };
        sub_00000001400780C0(((char*)sub_000000014028B4C0()) + 0x5C8, &tChange);
    }
}

// MONSTERUNIQUE_UMod9_ColdEnchanted's shape: marks the monster, sets stat 36 to 80, applies the unique-mod penalty, then gives it
// cold damage for its level (stats 54 and 55 from monlvl and the monumod percentages) and a cold length of 150.
// 0x00000001403D5590
void sub_00000001403D5590(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    D2GameStrc* pGame = pUnit->pUnkD8;
    if (!pGame || !bUnique)
        return;
    const Style_140377340 tStyle = sub_0000000140377340(pGame, pUnit);
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        pUnit->pMonsterData->nTypeFlags |= 0x40;
    STATLIST_SetUnitStat(pUnit, 36, 80, 0);
    MONSTERUNIQUE_ApplyMonsterPenalty(pUnit, nUMod, bUnique);
    const unsigned int nDifficulty = ClampDifficulty(tStyle.nFirst);
    const unsigned long long nGameType = tStyle.nThird || tStyle.nValue ? 21 : 18;
    D2MonLvlTxt* pRecord = GetMonLvlTxtRecord(pGame->nItemsTxtVersion, GetStat(pUnit, 12, 0));
    if (!pRecord)
        return;
    const unsigned int nDamage = pRecord->nValues[nGameType + nDifficulty];
    const int nMinDamage = GetMonUModConstant(pGame->nItemsTxtVersion, nDifficulty + 22) * static_cast<int>(nDamage) / 100;
    const int nMaxDamage = GetMonUModConstant(pGame->nItemsTxtVersion, nDifficulty + 25) * static_cast<int>(nDamage) / 100;
    sub_00000001402544F0(pUnit, 54, nMinDamage);
    sub_00000001402544F0(pUnit, 55, nMaxDamage);
    AddUnitStat(pUnit, 56, 150);
}
