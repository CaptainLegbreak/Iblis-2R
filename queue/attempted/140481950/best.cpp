#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    char unk0x24[0x44];
    D2StatListStrc* pPrevious;              // 0x68
    char unk0x70[0x60];
    D2StatListStrc* pLastList;              // 0xD0
    D2StatListStrc* pMyLastList;            // 0xD8
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x48];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char unk0xE0[0x44];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0000[0x11F0];
    int nRecords_11F0;                      // 0x11F0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct D2StateListParamStrc
{
    char unk0x00[0x8];
    int nOwnerType;                         // 0x08
    int nOwnerId;                           // 0x0C
    char unk0x10[0x18];
    int nSkillId;                           // 0x28
    int nValue2C;                           // 0x2C
};
struct Unit;
struct StatList;
struct StatRecord;
struct List;
struct Unit_14045B500;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140116EB0(int nValue, int nMultiplier, int nDivisor);   // 0x0000000140116EB0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x0000000140253270
void SetStat(Unit* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
void sub_0000000140379F40(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x0000000140379F40
// iblis: differs the second argument is loaded as a byte here, which an int parameter does not give
void sub_00000001404369E0(D2GameStrc* pGame, Unit_14045B500* pUnit);   // 0x00000001404369E0
int sub_000000014046AEC0(D2UnitStrc* pPlayer, int nSkillId, int nArg3, D2UnitStrc* pUnit, int nArg5);   // 0x000000014046AEC0

inline int STATLIST_GetBaseStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, unsigned short nLayer)
{
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats || pStats->dwFlags >= 0)
        return nullptr;
    for (D2StatListStrc* pStatList = pStats->pLastList; pStatList; pStatList = pStatList->pPrevious)
    {
        if (pStatList->nState == nState)
            return pStatList;
    }
    for (D2StatListStrc* pStatList = pStats->pMyLastList; pStatList; pStatList = pStatList->pPrevious)
    {
        if (pStatList->nState == nState)
            return pStatList;
    }
    return nullptr;
}

__forceinline D2StatListStrc* STATLIST_GetStatListFromUnitAndFlag(D2UnitStrc* pUnit, int nFlag)
{
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats || pStats->dwFlags >= 0)
        return nullptr;
    D2StatListStrc* pStatList = pStats->pLastList;
    while (pStatList)
    {
        if (pStatList->dwFlags & nFlag)
            return pStatList;
        pStatList = pStatList->pPrevious;
    }
    return pStatList;
}

inline void D2COMMON_RemoveStatList(unsigned char nVersion, D2UnitStrc* pUnit, D2StatListStrc* pStatList)
{
    sub_0000000140252850(pUnit->nItemsTxtVersion, pStatList);
    if (pStatList->dwFlags >= 0)
        STATLIST_FreeStatList(nVersion, reinterpret_cast<List*>(pStatList));
}

inline bool SUNIT_IsDead(D2UnitStrc* pUnit)
{
    if (pUnit->dwFlagEx & 0x10000)
        return true;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 17;
    case 1:
        return pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

// Ends a conversion: takes the unit's state and its changed life off again, with its life kept in proportion, frees what else was put on it
// for a time, and goes on with the skill the state names for the player who cast it, when the unit is alive or the value asks for it anyway.
// 0x0000000140481950
void sub_0000000140481950(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StateListParamStrc* pParam)
{
    sub_000000014029D1C0(pUnit, nState, 0);
    sub_0000000140379F40(pUnit, 0, 1);
    D2_ASSERT(pUnit);
    sub_00000001404369E0(pUnit->pUnkD8, reinterpret_cast<Unit_14045B500*>(pUnit));
    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 109);
    if (pStatList)
    {
        const int nLevel = STATLIST_GetBaseStatValue(nVersion, pStatList, 176, 0);
        const int nMaxLife = STATLIST_GetBaseStatValue(nVersion, pStatList, 177, 0);
        const int nOldMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit) >> 8;
        const int nLife = STATLIST_UnitGetStatValue(pUnit, 6, 0) >> 8;
        int nNewLife = 1;
        if (nOldMaxLife)
            nNewLife = sub_0000000140116EB0(nMaxLife, nLife, nOldMaxLife);
        SetStat(reinterpret_cast<Unit*>(pUnit), 12, nLevel, 0);
        SetStat(reinterpret_cast<Unit*>(pUnit), 6, nNewLife << 8, 0);
        SetStat(reinterpret_cast<Unit*>(pUnit), 7, nMaxLife, 0);
        D2COMMON_RemoveStatList(nVersion, pUnit, pStatList);
        D2StatListStrc* pTimed = STATLIST_GetStatListFromUnitAndFlag(pUnit, 8);
        while (pTimed)
        {
            D2COMMON_RemoveStatList(nVersion, pUnit, pTimed);
            pTimed = STATLIST_GetStatListFromUnitAndFlag(pUnit, 8);
        }
    }
    const int nSkillId = pParam->nSkillId;
    if (nSkillId > 0 && nSkillId < DATATBLS_GetDataTables(nVersion)->nRecords_11F0 && pParam->nValue2C > 0)
    {
        const int nSkillLevel = pParam->nValue2C >> 1;
        const int bAlways = pParam->nValue2C & 1;
        if (!SUNIT_IsDead(pUnit) || bAlways)
        {
            D2UnitStrc* pOwner = sub_00000001403772D0(pUnit->pUnkD8, pParam->nOwnerType, pParam->nOwnerId);
            if (pOwner && pOwner->dwUnitType == 0)
                sub_000000014046AEC0(pOwner, nSkillId, nSkillLevel, pUnit, 0);
        }
    }
}
