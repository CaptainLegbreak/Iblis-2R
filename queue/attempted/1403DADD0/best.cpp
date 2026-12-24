#include "D2Assert.h"

struct D2UnitStrc;
struct D2MonUModTxt;
struct UnitEvent;
struct D2SkillListStrc;
struct D2StatListStrc
{
    char p000[0x1C];
    int dwFlags;                            // 0x1C
    char p020[0x48];
    D2StatListStrc* pPrevLink;              // 0x68
    char p070[0x60];
    D2StatListStrc* pMyStats;               // 0xD0
};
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
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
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

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB70(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
// iblis: differs the same objects under the type names this unit uses
Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340
D2MonLvlTxt* sub_0000000140265E50(unsigned char nVersion, int nLevel);   // 0x0000000140265E50
struct D2MissilesTxt_1400C5F30
{
    char p00[0x25];
    unsigned char nFlags;                   // 0x25
};
D2MissilesTxt_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nClassId);   // 0x00000001400C5F30
void STATLIST_SetStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
int sub_000000014020E750(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x000000014020E750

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
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}

inline int ClampDifficulty(unsigned char nDifficulty)
{
    return nDifficulty ? (nDifficulty >= 2 ? 2 : (nDifficulty > 0 ? nDifficulty : 0)) : 0;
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
    return sub_0000000140265E50(nVersion, Min(Max(nLevel, 1), GetTables(nVersion)->nMonLvlTxtRecordCount - 1));
}

inline D2StatListStrc* STATLIST_GetStatListFromUnitAndFlag(D2UnitStrc* pUnit, int nFlag)
{
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats || pStats->dwFlags >= 0)
        return nullptr;
    for (D2StatListStrc* pList = pStats->pMyStats; pList; pList = pList->pPrevLink)
    {
        if (pList->dwFlags & nFlag)
            return pList;
    }
    return nullptr;
}
inline void STATLIST_SetStatIfListIsValid(unsigned char nVersion, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer)
{
    if (pStatList)
        STATLIST_SetStatValue(nVersion, pStatList, nStatId, nValue, nLayer);
}

// The second half of MONSTERUNIQUE_ApplyElementalDamage: gives the unit the element's damage for its level (monlvl,
// with monumod rows 28 and 31 as the percentages) and adds 40 to the element's length when it has one.
// 0x00000001403DADD0
void sub_00000001403DADD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMinDamageStatId, int nMaxDamageStatId, int nLengthStatId)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        D2MissilesTxt_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nItemsTxtVersion, pUnit->dwClassId);
        if (!pMissilesTxtRecord || (pMissilesTxtRecord->nFlags & 0x20))
            return;
    }

    const Style_140377340 tStyle = sub_0000000140377340(pGame, pUnit);
    const unsigned int nDifficulty = ClampDifficulty(tStyle.nFirst);
    const unsigned long long nGameType = tStyle.nThird || tStyle.nValue ? 21 : 18;
    D2MonLvlTxt* pRecord = GetMonLvlTxtRecord(pGame->nItemsTxtVersion, GetStat(pUnit, 12, 0));
    if (!pRecord)
        return;
    const unsigned int nDamage = pRecord->nValues[nGameType + nDifficulty];
    const int nMinDamage = GetMonUModConstant(pGame->nItemsTxtVersion, 28) * static_cast<int>(nDamage) / 100;
    const int nMaxDamage = GetMonUModConstant(pGame->nItemsTxtVersion, 31) * static_cast<int>(nDamage) / 100;

    D2StatListStrc* pStatList = nullptr;
    if (pUnit && pUnit->dwUnitType == 1)
    {
        pStatList = STATLIST_GetStatListFromUnitAndFlag(pUnit, 1);
        STATLIST_SetStatIfListIsValid(pGame->nItemsTxtVersion, pStatList, nMinDamageStatId, nMinDamage, 0);
        STATLIST_SetStatIfListIsValid(pGame->nItemsTxtVersion, pStatList, nMaxDamageStatId, nMaxDamage, 0);
    }
    else
    {
        STATLIST_SetUnitStat(pUnit, nMinDamageStatId, nMinDamage, 0);
        STATLIST_SetUnitStat(pUnit, nMaxDamageStatId, nMaxDamage, 0);
    }

    if (nLengthStatId == -1)
        return;

    const int nLength = sub_000000014020E750(pUnit, nLengthStatId, 0) + 40;
    if (pUnit && pUnit->dwUnitType == 1)
        STATLIST_SetStatIfListIsValid(pGame->nItemsTxtVersion, pStatList, nLengthStatId, nLength, 0);
    else
        STATLIST_SetUnitStat(pUnit, nLengthStatId, nLength, 0);
}
