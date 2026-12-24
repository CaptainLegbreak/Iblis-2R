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
    float fExpiry;                          // 0x24
    int nSkillId;                           // 0x28
    int nValue2C;                           // 0x2C
    char unk0x30[0x38];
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
struct D2CombatStrc
{
    char unk0x00[0x8];
    int nAttackerType;                      // 0x08
    int nAttackerId;                        // 0x0C
    int nDefenderType;                      // 0x10
    int nDefenderId;                        // 0x14
    char aDamage[0x180];                    // 0x18
    D2CombatStrc* pNext;                    // 0x198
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
    char unk0xE0[0x28];
    D2CombatStrc* pCombat;                  // 0x108
    char unk0x110[0x14];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char unk0x134[0x14];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0000[0x2D0];
    int nStatesTxtRecordCount;              // 0x02D0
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

struct Unit;
struct StatList;
struct StatRecord;
struct List;
struct Record_1401B7560
{
    char unk0x00[0x80];
    int nAuraLenCalc;                       // 0x80
    char unk0x84[0x1E];
    short nAuraTargetState;                 // 0xA2
    char unk0xA4[0x74];
    short nSkillId;                         // 0x118
    char unk0x11A[0xA];
    int nLevelCalc;                         // 0x124
    char unk0x128[0x68];
    int aCalcs[4];                          // 0x190
    char unk0x1A0[0x28];
    int nMode;                              // 0x1C8
};
struct Record_1402B5C00
{
    char unk0x00[0xC];
    int nField0C;                           // 0x0C
};
struct Object_1402019A0;
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x0000000140253E30
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
D2StatListStrc* sub_0000000140254A60(D2UnitStrc* pUnit, int nState);   // 0x0000000140254A60
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
void sub_0000000140255AD0(D2StatListStrc* pList, void (*pfnRemove)(unsigned char, D2UnitStrc*, int, D2StatListStrc*));   // 0x0000000140255AD0
bool sub_0000000140284120(D2UnitStrc* pUnit, bool bFlag2, bool bFlag3, bool bFlag4, bool bFlag5);   // 0x0000000140284120
Record_1402B5C00* sub_00000001402B5C00(unsigned char nVersion, int bHigh, int nId);   // 0x00000001402B5C00
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
void sub_0000000140339C50(D2UnitStrc* pUnit);   // 0x0000000140339C50
void sub_0000000140339DC0(D2UnitStrc* pUnit);   // 0x0000000140339DC0
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
bool Drain(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nFlags, bool bKnockback);   // 0x000000014039B150
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001404367B0
void sub_0000000140481950(unsigned char nVersion, D2UnitStrc* pUnit, int nState, D2StatListStrc* pStatList);   // 0x0000000140481950
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
// The body of 0x0000000140116EB0, as recorded: the caller keeps values in the registers that it leaves alone.
// 0x0000000140116EB0
__declspec(noinline) int sub_0000000140116EB0(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor <= nValue >> 4)
            return nValue / nDivisor * nMultiplier;
        return (int)((long long)nValue * nMultiplier / nDivisor);
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > nMultiplier >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }

    return nValue * nMultiplier / nDivisor;
}

int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x0000000140253270
void SetStat(Unit* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x000000014029D1C0
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
void sub_0000000140379F40(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x0000000140379F40

__forceinline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

__forceinline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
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

__forceinline void D2COMMON_RemoveStatList(D2GameStrc* pGame, D2UnitStrc* pUnit, D2StatListStrc* pStatList)
{
    sub_0000000140252850(pUnit->nItemsTxtVersion, pStatList);
    if (pStatList->dwFlags >= 0)
        STATLIST_FreeStatList(pGame->nItemsTxtVersion, reinterpret_cast<List*>(pStatList));
}

__forceinline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

__forceinline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = pPath ? pPath->pTargetUnit : nullptr;
    return pTarget != pUnit ? pTarget : nullptr;
}

__forceinline void* SUNITDMG_GetDamage(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    for (D2CombatStrc* pCombat = pUnit->pCombat; pCombat; pCombat = pCombat->pNext)
    {
        if (pCombat->nAttackerType == pUnit->dwUnitType && pCombat->nAttackerId == pUnit->dwUnitId && pCombat->nDefenderType == pTarget->dwUnitType && pCombat->nDefenderId == pTarget->dwUnitId)
            return pCombat->aDamage;
    }
    return nullptr;
}

__forceinline unsigned int SEED_RollPercentage(D2UnitStrc* pUnit)
{
    D2SeedStrc* pSeed = &pUnit->pSeed;
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed) % 100;
}

__forceinline bool MONSTERS_HasField0C(D2UnitStrc* pUnit)
{
    Record_1402B5C00* pRecord = sub_00000001402B5C00(pUnit->nItemsTxtVersion, pUnit->nItemsTxtVersion != 1, pUnit->dwClassId);
    return pRecord && pRecord->nField0C;
}

__forceinline bool MONSTERS_CanBeConverted(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return false;
    if (STATLIST_GetUnitAlignment(pUnit))
        return false;
    return sub_0000000140284120(pUnit, true, true, true, true);
}

// Rolls the skill's chance on a monster that can be turned.
__forceinline int SKILLS_RollConversion(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    if (pTarget->dwUnitType != 1 || MONSTERS_HasField0C(pTarget))
        return 0;
    if (!MONSTERS_CanBeConverted(pTarget))
        return 0;
    const int nChance = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[0], nSkillId, nSkillLevel);
    return static_cast<int>(SEED_RollPercentage(pUnit)) < nChance;
}

__forceinline const int& D2_Max(const int& a, const int& b)
{
    return a > b ? a : b;
}

__forceinline const int& D2_Min(const int& a, const int& b)
{
    return a < b ? a : b;
}

__forceinline void STATLIST_SetExpiry(D2StatListStrc* pStatList, int nFrame)
{
    if (nFrame > 0)
        pStatList->dwFlags |= 2;
    pStatList->fExpiry = static_cast<float>(nFrame);
}

__forceinline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

__forceinline void MONSTERS_LeaveOwner(D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (pOwner && pOwner->dwUnitType == 1)
    {
        if (pOwner == pUnit)
            sub_0000000140339DC0(pUnit);
        else
            sub_0000000140339C50(pUnit);
    }
}

__forceinline void SUNIT_ResetTarget(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType == 0 || pUnit->dwUnitType == 1 || pUnit->dwUnitType == 3);
    pUnit->pDynamicPath->pTargetUnit = nullptr;
}

// Conversion: a hit turns the monster to the player's side for a time, and brings its level and life down to the player's level.
// 0x0000000140481CF0
int sub_0000000140481CF0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    if (pUnit)
        pUnit->dwFlagEx |= 0x40;
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    int bConverted = 0;
    if (SUNITDMG_GetDamage(pUnit, pTarget))
        bConverted = SKILLS_RollConversion(pGame, pUnit, pTarget, nSkillId, nSkillLevel);
    if (pSkillsTxt->nAuraTargetState >= 0 && pSkillsTxt->nAuraTargetState < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount && bConverted)
    {
        const int nFrame = pGame->dwGameFrame;
        const int nExpiry = D2_Max(nFrame + SKILLS_Calc(pGame, pUnit, pSkillsTxt->nAuraLenCalc, nSkillId, nSkillLevel), nFrame + 1);
        D2StatListStrc* pStatList = sub_0000000140254A60(pTarget, pSkillsTxt->nAuraTargetState);
        if (!pStatList)
        {
            pStatList = AllocState(0x802, nExpiry, pUnit->dwUnitType, pUnit->dwUnitId);
            if (!pStatList)
                return 0;
            pStatList->nState = pSkillsTxt->nAuraTargetState;
            sub_0000000140255AD0(pStatList, sub_0000000140481950);
            Merge(pTarget, pStatList, 1);
            sub_000000014029D1C0(pTarget, pSkillsTxt->nAuraTargetState, 1);
        }
        pStatList->nSkillId = pSkillsTxt->nSkillId;
        int nValue = SKILLS_Calc(pGame, pUnit, pSkillsTxt->nLevelCalc, nSkillId, nSkillLevel);
        if (nValue > 0)
            nValue = nValue * 2 | (pSkillsTxt->nMode == 1);
        pStatList->nValue2C = nValue;
        STATLIST_SetExpiry(pStatList, nExpiry);
        Event(pGame, pTarget, 12, nExpiry, nullptr, 0, 0, 0);
        MONSTERS_LeaveOwner(pTarget);
        sub_0000000140379F40(pTarget, 2, 1);
        sub_00000001404367B0(pGame, pTarget, nullptr, pUnit->nNode);
        SUNIT_ResetTarget(pUnit);
        D2StatListStrc* pTimed = STATLIST_GetStatListFromUnitAndFlag(pTarget, 8);
        while (pTimed)
        {
            D2COMMON_RemoveStatList(pGame, pTarget, pTimed);
            pTimed = STATLIST_GetStatListFromUnitAndFlag(pTarget, 8);
        }
        const int nTargetLevel = STATLIST_UnitGetStatValue(pTarget, 12, 0);
        const int nLevel = STATLIST_UnitGetStatValue(pUnit, 12, 0);
        if (nTargetLevel && nLevel < nTargetLevel && !STATLIST_GetStatListFromUnitAndState(pTarget, 109))
        {
            D2StatListStrc* pLevelList = AllocState(0, 0, pTarget->dwUnitType, pTarget->dwUnitId);
            if (pLevelList)
            {
                pLevelList->nState = 109;
                Merge(pTarget, pLevelList, 1);
                const int nLife = STATLIST_UnitGetStatValue(pTarget, 6, 0) >> 8;
                const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pTarget) >> 8;
                STATLIST_SetStatValue(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pLevelList), 176, nTargetLevel, 0);
                STATLIST_SetStatValue(pGame->nItemsTxtVersion, reinterpret_cast<StatList*>(pLevelList), 177, nMaxLife, 0);
                const int nNewLife = D2_Max(sub_0000000140116EB0(nLife, nLevel, nTargetLevel) << 8, 1);
                const int nNewMaxLife = D2_Max(sub_0000000140116EB0(nMaxLife, nLevel, nTargetLevel) << 8, 1);
                SetStat(reinterpret_cast<Unit*>(pTarget), 12, nLevel, 0);
                SetStat(reinterpret_cast<Unit*>(pTarget), 6, D2_Min(nNewLife, nNewMaxLife), 0);
                SetStat(reinterpret_cast<Unit*>(pTarget), 7, nNewMaxLife, 0);
            }
        }
        return 1;
    }
    Drain(pGame, pUnit, pTarget, 0, true);
    return 1;
}
