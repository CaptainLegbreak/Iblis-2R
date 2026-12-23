#include "D2Assert.h"

struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2SkillsTxt
{
    char p00[0x70];
    int dwAuraFilter;                       // 0x70
    short wAuraStat[6];                     // 0x74
    unsigned int dwAuraLenCalc;             // 0x80
    unsigned int dwAuraRangeCalc;           // 0x84
    unsigned int dwAuraStatCalc[6];         // 0x88
    char pA0[2];
    short wAuraTargetState;                 // 0xA2
    short wAuraEvent[4];                    // 0xA4
    short wAuraEventFunc[4];                // 0xAC
    char pB4[0xDC];
    unsigned int dwCalc[4];                 // 0x190
};
struct D2DifficultyLevelsTxt
{
    char p00[0x18];
    int dwAiCurseDivisor;                   // 0x18
    char p1C[0x68];
};
struct D2DataTables
{
    char p00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char p2D4[0xFC4];
    int nItemStatCostTxtRecordCount;        // 0x1298
    char p129C[0x27C];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt; // 0x1518
    int nDifficultyLevelsTxtRecordCount;    // 0x1520
};
struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};
struct D2UnitStrc;
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char p01[0x37];
    UnitEvent* next;                        // 0x38
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct Record_14006CAE0
{
    char p00[0x3E];
    unsigned char nFlags;                   // 0x3E
};
struct StatList;
struct AiControl_14045B670
{
    char p00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
};
struct MonsterData_14045B670
{
    char p00[0x38];
    AiControl_14045B670* pAiControl;        // 0x38
    char p40[8];
    int nValue;                             // 0x48
    int nKind;                              // 0x4C
};
struct D2DynamicPathStrc
{
    char p00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    MonsterData_14045B670* pMonsterData;    // 0x010
    char p18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p30[0x58];
    StatList* pStatList;                    // 0x088
    char p90[0x58];
    int ownerType;                          // 0x0E8
    int ownerId;                            // 0x0EC
    char pF0[0x34];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int nOwnerGuid;                         // 0x12C
    char p130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char p150[0x6D];
    unsigned char nTableIndex;              // 0x1BD
};
struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
const D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
int sub_000000014045A390(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pTarget);   // 0x000000014045A390
Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340
void sub_0000000140379F40(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x0000000140379F40
void sub_0000000140436870(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nType);   // 0x0000000140436870
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
void sub_0000000140339DC0(D2UnitStrc* pUnit);   // 0x0000000140339DC0
void sub_0000000140339C50(D2UnitStrc* pUnit);   // 0x0000000140339C50
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610

__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline void UNITS_SetFlag40(D2UnitStrc* pUnit)
{
    if (pUnit)
        pUnit->dwFlagEx |= 0x40;
}
struct D2CurseArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    int bResetAi;                           // 0x10
    int bUpdateAnimRate;                    // 0x14
    int nSkillId;                           // 0x18
    int nSkillLevel;                        // 0x1C
    int nOwnerGuid;                         // 0x20
    int nDuration;                          // 0x24
    int nAuraStat[6];                       // 0x28
    int nAuraStatCalc[6];                   // 0x40
    int nAuraTargetState;                   // 0x58
    int nCalcValue;                         // 0x5C
    short nAuraEvent[4];                    // 0x60
    short nAuraEventFunc[4];                // 0x68
};
struct D2ItemStatCostTxt
{
    char p00[5];
    unsigned char nFlags;                   // 0x05
};
D2ItemStatCostTxt* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_000000014029D7D0(unsigned char nVersion, int nState);   // 0x000000014029D7D0
int sub_000000014045AE70(unsigned char nVersion, unsigned char nDifficulty, int nLength);   // 0x000000014045AE70

struct D2CurseStrc
{
    D2UnitStrc* pUnit;                      // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    int nSkill;                             // 0x10
    int nSkillLevel;                        // 0x14
    int nDuration;                          // 0x18
    int nStat;                              // 0x1C
    int nStatValue;                         // 0x20
    int nState;                             // 0x24
    void (*pStateRemoveCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState);   // 0x28
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
int sub_0000000140255080(D2UnitStrc* pUnit);   // 0x0000000140255080
bool sub_0000000140284120(D2UnitStrc* pUnit, bool bFlag2, bool bFlag3, bool bFlag4, bool bFlag5);   // 0x0000000140284120
int sub_000000014045AA40(void* pUnused, D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014045AA40
int sub_000000014045A950(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014045A950
StatList* ApplyState(D2CurseStrc* pCurse);   // 0x00000001403AEF40
void sub_000000014045B980(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState);   // 0x000000014045B980
void sub_0000000140441530(D2GameStrc* pGame, D2UnitStrc* pUnit, AiControl_14045B670* pAiControl, int nAiState);   // 0x0000000140441530
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
void sub_000000014027FE50(D2UnitStrc* pUnit, const void* szFile, int nLine);   // 0x000000014027FE50
int sub_0000000140250EA0(StatList* pStatList, int nKey, D2ItemStatCostTxt* pRecord);   // 0x0000000140250EA0
void sub_00000001403B6D00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nOwnerGuid, int nUnused5, int nState, D2UnitStrc* pOwner, const short* pEvents, const short* pFunctions, int nUnused10);   // 0x00000001403B6D00

inline int GetUnitType(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }
inline unsigned char GetVersion(D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->nTableIndex; }
inline int GetStatOr(unsigned char nVersion, StatList* pStatList, int nStat, int nDefault)
{
    if (D2ItemStatCostTxt* pRecord = sub_00000001400F94C0(nVersion, nStat))
        if (const int nValue = sub_0000000140250EA0(pStatList, nStat << 16, pRecord))
            return nValue;
    return nDefault;
}
inline AiControl_14045B670* GetAiControl(D2UnitStrc* pUnit)
{
    if (GetUnitType(pUnit) != 1)
        return nullptr;
    MonsterData_14045B670* pData = pUnit->pMonsterData;
    return pData ? pData->pAiControl : nullptr;
}
inline int GetAiState(int nState)
{
    switch (nState)
    {
    case 23:
        return 10;
    case 27:
        return 12;
    case 56:
        return 11;
    default:
        return 0;
    }
}
inline void ExecuteCurseTargetAi(D2GameStrc* pGame, D2UnitStrc* pTarget, int nSkillId)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (pSkillsTxtRecord)
        sub_0000000140441530(pGame, pTarget, GetAiControl(pTarget), GetAiState(pSkillsTxtRecord->wAuraTargetState));
}
inline D2UnitStrc* GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->ownerType, pUnit->ownerId);
}
inline D2UnitStrc* GetCaster(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3)
        return GetOwner(pGame, pUnit);
    return pUnit;
}

inline D2UnitStrc* GetOwner2(D2CurseArgStrc* pArgs, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_00000001403772D0(pArgs->pGame, pUnit->ownerType, pUnit->ownerId);
}
inline D2UnitStrc* GetCaster(D2CurseArgStrc* pArgs)
{
    D2UnitStrc* pUnit = pArgs->pUnit;
    if (pUnit && pUnit->dwUnitType == 3)
        return GetOwner2(pArgs, pUnit);
    return pUnit;
}
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bCheckHostile);   // 0x0000000140379B10
int sub_00000001403B04B0(D2UnitStrc* pUnit, int nState, int bSelf);   // 0x00000001403B04B0
void sub_0000000140379F40(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x0000000140379F40
void sub_0000000140436870(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nType);   // 0x0000000140436870
int sub_00000001402837E0(D2UnitStrc* pUnit);   // 0x00000001402837E0
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int n6, int n7, int n8);   // 0x0000000140336310
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0

inline int IsDead(D2UnitStrc* pUnit)
{
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 |\
| pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 |\
| pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}
inline int GetStat(unsigned char nVersion, StatList* pStatList, int nStat, int nLayer)
{
    D2ItemStatCostTxt* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250EA0(pStatList, (nStat << 16) + nLayer, pRecord);
}
inline unsigned int RollRandom(D2UnitStrc* pUnit, unsigned int nMax)
{
    D2_ASSERT(pUnit);
    D2SeedStrc* pUnitSeed = &pUnit->pSeed;
    const unsigned long long lSeed = 0x6AC690C5ull * pUnitSeed->nLowSeed + pUnitSeed->nHighSeed;
    pUnitSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pUnitSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed) % nMax;
}
inline int RollBetween(D2UnitStrc* pUnit, int nMin, int nMax)
{
    if (nMin >= nMax)
        return nMin;
    const int nRange = nMax - nMin + 1;
    if (nRange > 0)
        return nMin + RollRandom(pUnit, nRange);
    return nMin;
}
inline int RollChance(D2UnitStrc* pUnit, int nChance)
{
    return static_cast<int>(RollRandom(pUnit, 100) + 1) <= nChance;
}
inline int HasFlag(D2UnitStrc* pUnit)
{
    if (!pUnit |\
| pUnit->dwUnitType != 1)
        return 0;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->nTableIndex, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags & 1;
}
inline void SetOrder(D2UnitStrc* pUnit, int nKind, int nValue)
{
    if (!HasFlag(pUnit))
        return;
    if (pUnit->dwUnitType != 1)
        return;
    MonsterData_14045B670* pOrder = pUnit->pMonsterData;
    if (!pOrder)
        return;
    pOrder->nKind = nKind;
    pOrder->nValue = nValue;
}
__forceinline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    if (pUnit)
    {
        UnitEvent* pNext;
        for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
        {
            pNext = pEvent->next;
            if (pEvent->type == nType)
                sub_0000000140335020(pGame, pEvent);
        }
    }
}
__forceinline void EVENT_Reset(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, int nDelay)
{
    EVENT_DeleteEvent(pGame, pUnit, nType);
    Event(pGame, pUnit, nType, pGame->dwGameFrame + nDelay, nullptr, 0, 0, 0);
}

// Confuses one unit in range: puts the skill's state and stats on it and, when the roll succeeds, makes a monster turn
// on everyone near it until the curse ends.
// 0x000000014045BA10
int sub_000000014045BA10(D2UnitStrc* pUnit, void* pArg)
{
    D2CurseArgStrc* pArgs = static_cast<D2CurseArgStrc*>(pArg);
    if (!pUnit |\
| IsDead(pUnit))
        return 0;
    const unsigned char nVersion = pArgs->pGame->nItemsTxtVersion;
    const bool bMonster = pUnit->dwUnitType == 1 && sub_0000000140379B10(pArgs->pGame, pArgs->pUnit, pUnit, false)
        && sub_0000000140284120(pUnit, true, true, true, true);
    const bool bHasStat = pArgs->nAuraStat[0] > -1 && pArgs->nAuraStat[0] < DATATBLS_GetDataTables(nVersion)->nItemStatCostTxtRecordCount;
    if (!bMonster && !bHasStat)
        return 0;
    sub_00000001403B04B0(pUnit, pArgs->nAuraTargetState, 0);
    D2CurseStrc tCurse;
    tCurse.pTarget = pUnit;
    tCurse.nStatValue = 0;
    tCurse.pUnit = pArgs->pUnit;
    tCurse.nSkill = pArgs->nSkillId;
    tCurse.nSkillLevel = pArgs->nSkillLevel;
    tCurse.nDuration = pArgs->nDuration;
    tCurse.nState = pArgs->nAuraTargetState;
    tCurse.pStateRemoveCallback = sub_000000014045B980;
    tCurse.nStat = -1;
    StatList* pStatList = ApplyState(&tCurse);
    if (!pStatList)
        return 0;
    const int nGuid = GetStatOr(nVersion, pStatList, 202, pArgs->nOwnerGuid);
    STATLIST_SetStatValue(nVersion, pStatList, 202, nGuid, 0);
    if (bHasStat)
    {
        for (int i = 0; i < 6; ++i)
        {
            if (pArgs->nAuraStat[i] < 0 |\
| pArgs->nAuraStat[i] >= DATATBLS_GetDataTables(nVersion)->nItemStatCostTxtRecordCount)
                break;
            STATLIST_SetStatValue(nVersion, pStatList, pArgs->nAuraStat[i], sub_000000014045AA40(pArgs, pUnit, pArgs->nAuraStat[i], pArgs->nAuraStatCalc[i]), 0);
        }
    }
    if (pArgs->bUpdateAnimRate)
        sub_000000014027FE50(pUnit, g_00000001415F6C40, 0);
    if (bMonster)
    {
        const int nLastGuid = GetStat(nVersion, pStatList, 84, 1);
        bool bConfused = GetStat(nVersion, pStatList, 84, 0) == 1;
        if (nLastGuid != nGuid && !sub_0000000140255080(pUnit))
        {
            const int nChance = pArgs->nCalcValue;
            if (nChance >= RollBetween(tCurse.pUnit, 1, 100))

            {
                bConfused = true;
                STATLIST_SetStatValue(nVersion, pStatList, 84, 1, 0);
                sub_0000000140379F40(pUnit, 1, 1);
                sub_0000000140436870(pArgs->pGame, pUnit, nullptr, 9);
                SetOrder(pUnit, 3, 0);
                D2GameStrc* pGame = pArgs->pGame;
                if (pUnit->mode == 1 |\
| sub_00000001402837E0(pUnit))
                    EVENT_Reset(pGame, pUnit, 2, 1);
            }
            STATLIST_SetStatValue(nVersion, pStatList, 84, nGuid, 1);
        }
        if (bConfused)
        {
            EVENT_DeleteEvent(pArgs->pGame, pUnit, 10);
            Event(pArgs->pGame, pUnit, 10, pArgs->pGame->dwGameFrame + pArgs->nDuration, nullptr, 0, 0, 0);
        }
    }
    return 1;
}
