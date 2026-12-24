#include "D2Assert.h"

struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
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
    char p2D4[0xF8C];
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
struct StatList;
struct AiControl_14040FEA0
{
    char p00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
};
struct MonsterData_14040FEA0
{
    char p00[0x30];
    AiControl_14040FEA0* pAiControl;        // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    MonsterData_14040FEA0* pMonsterData;    // 0x010
    char p18[0x70];
    StatList* pStatList;                    // 0x088
    char p90[0x58];
    int nOwnerType;                          // 0x0E8
    int nOwnerId;                            // 0x0EC
    char pF0[0x34];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char p130[0x8D];
    unsigned char nTableIndex;              // 0x1BD
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
const D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
// iblis: differs the same object under the type this unit uses
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80

__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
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
D2ItemStatCostTxt* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
// iblis: differs the same object under the type this unit uses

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
extern const char g_0000000141568C30[];   // 0x0000000141568C30
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x000000014020F240
bool sub_000000014023D130(D2UnitStrc* pUnit, bool bFlag2, bool bFlag3, bool bFlag4, bool bFlag5);   // 0x000000014023D130
int sub_000000014040F240(void* pUnused, D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014040F240
// iblis: differs the same object under the type this unit uses
int CanApply(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014040F150
StatList* ApplyState(D2CurseStrc* pCurse);   // 0x0000000140363230
// iblis: differs the same object under the type this unit uses
void sub_000000014040F0C0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState);   // 0x000000014040F0C0
void sub_00000001403F5EB0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiControl_14040FEA0* pAiControl, int nAiState);   // 0x00000001403F5EB0
// iblis: differs the same object under the type this unit uses
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
void Animation(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140238EB0
int sub_000000014020BB00(StatList* pStatList, int nKey, D2ItemStatCostTxt* pRecord);   // 0x000000014020BB00
// iblis: differs the same object under the type this unit uses
void sub_000000014036AFD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nOwnerGuid, int nUnused5, int nState, D2UnitStrc* pOwner, const short* pEvents, const short* pFunctions, int nUnused10);   // 0x000000014036AFD0

inline int GetUnitType(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }
inline unsigned char GetVersion(D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->nTableIndex; }
inline int GetStatOr(unsigned char nVersion, StatList* pStatList, int nStat, int nDefault)
{
    if (D2ItemStatCostTxt* pRecord = sub_00000001400DD5D0(nVersion, nStat))
        if (const int nValue = sub_000000014020BB00(pStatList, nStat << 16, pRecord))
            return nValue;
    return nDefault;
}
inline AiControl_14040FEA0* GetAiControl(D2UnitStrc* pUnit)
{
    if (GetUnitType(pUnit) != 1)
        return nullptr;
    MonsterData_14040FEA0* pData = pUnit->pMonsterData;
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
    const D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (pSkillsTxtRecord)
        sub_00000001403F5EB0(pGame, pTarget, GetAiControl(pTarget), GetAiState(pSkillsTxtRecord->wAuraTargetState));
}
inline D2UnitStrc* GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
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
    return sub_000000014032BC80(pArgs->pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}
inline D2UnitStrc* GetCaster(D2CurseArgStrc* pArgs)
{
    D2UnitStrc* pUnit = pArgs->pUnit;
    if (pUnit && pUnit->dwUnitType == 3)
        return GetOwner2(pArgs, pUnit);
    return pUnit;
}
// Puts a curse on one unit in range: its state, its six stats and its events, and for the mind curses the unit's new
// behaviour.
// 0x000000014040F340
int sub_000000014040F340(D2UnitStrc* pUnit, void* pArg)
{
    D2CurseArgStrc* pArgs = static_cast<D2CurseArgStrc*>(pArg);
    const unsigned char nVersion = GetVersion(pUnit);
    if (pArgs->bResetAi)
    {
        if (GetUnitType(pUnit) != 1)
            return 0;
        if (STATLIST_GetUnitAlignment(pUnit) == 1)
            return 0;
        if (!sub_000000014023D130(pUnit, true, true, true, true))
            return 0;
    }
    int nValue = 0;
    if (pArgs->nAuraStat[0] >= 0)
    {
        nValue = sub_000000014040F240(nullptr, pUnit, pArgs->nAuraStat[0], pArgs->nAuraStatCalc[0]);
        if (!nValue)
            return 0;
    }
    if (!CanApply(pArgs->pGame, pArgs->pUnit, pUnit))
        return 0;
    D2CurseStrc tCurse;
    tCurse.pUnit = pArgs->pUnit;
    tCurse.pTarget = pUnit;
    tCurse.nSkill = pArgs->nSkillId;
    tCurse.nSkillLevel = pArgs->nSkillLevel;
    tCurse.nDuration = pArgs->nDuration;
    tCurse.nStat = pArgs->nAuraStat[0];
    tCurse.nStatValue = nValue;
    tCurse.nState = pArgs->nAuraTargetState;
    tCurse.pStateRemoveCallback = pArgs->bResetAi ? sub_000000014040F0C0 : nullptr;
    StatList* pStatList = ApplyState(&tCurse);
    if (!pStatList)
        return 0;
    if (pArgs->bResetAi)
        ExecuteCurseTargetAi(pArgs->pGame, pUnit, pArgs->nSkillId);
    for (int i = 1; i < 6; ++i)
    {
        if (pArgs->nAuraStat[i] >= 0 && pArgs->nAuraStat[i] < DATATBLS_GetDataTables(nVersion)->nItemStatCostTxtRecordCount)
        {
            const int nStatValue = sub_000000014040F240(nullptr, pUnit, pArgs->nAuraStat[i], pArgs->nAuraStatCalc[i]);
            if (nStatValue)
                STATLIST_SetStatValue(nVersion, pStatList, pArgs->nAuraStat[i], nStatValue, 0);
        }
    }
    if (pArgs->bUpdateAnimRate)
        Animation(pUnit, g_0000000141568C30, 0);
    const int nGuid = GetStatOr(nVersion, pStatList, 202, pArgs->nOwnerGuid);
    D2UnitStrc* pOwner = GetCaster(pArgs);
    sub_000000014036AFD0(pArgs->pGame, pUnit, pArgs->nSkillId, pArgs->nSkillLevel, nGuid, nGuid, pArgs->nAuraTargetState, pOwner, pArgs->nAuraEvent, pArgs->nAuraEventFunc, nGuid);
    return 1;
}
