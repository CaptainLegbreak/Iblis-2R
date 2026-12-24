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
    short wAuraState;                       // 0xA0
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
    char p2D4[0xF94];
    int nOverlayTxtRecordCount;             // 0x1268
    char p126C[0x2C];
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
    char p00[0x38];
    AiControl_14040FEA0* pAiControl;        // 0x38
    char p40[8];
    int nValue;                             // 0x48
    int nKind;                              // 0x4C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    MonsterData_14040FEA0* pMonsterData;    // 0x010
    char p18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p30[0x58];
    StatList* pStatList;                    // 0x088
    char p90[0x58];
    int nOwnerType;                          // 0x0E8
    int nOwnerId;                            // 0x0EC
    char pF0[0x34];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char p130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char p150[0x6D];
    unsigned char nTableIndex;              // 0x1BD
};
void sub_000000014032E850(D2UnitStrc* pUnit, unsigned char nAlignment, int bSet);   // 0x000000014032E850
// iblis: differs the callers in this build zero-extend the second argument from one byte
void sub_00000001403EABE0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nType);   // 0x00000001403EABE0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80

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
// iblis: differs the same objects under the type names this unit uses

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
// Not in the original source: noalias. The link had the callee's body and knew that it leaves the caller's memory alone.
__declspec(noalias) StatList* ApplyState(D2CurseStrc* pCurse);   // 0x0000000140363230
// iblis: differs this unit names the list by its own prefix of it
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
int sub_000000014020BB00(StatList* pStatList, int nKey, D2ItemStatCostTxt* pRecord);   // 0x000000014020BB00
// iblis: differs the same objects under the type names this unit uses
void sub_000000014036AFD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nOwnerGuid, int nUnused5, int nState, D2UnitStrc* pOwner, const short* pEvents, const short* pFunctions, int nUnused10);   // 0x000000014036AFD0

inline unsigned char GetVersion(D2UnitStrc* pUnit) { if (!pUnit) return 0; return pUnit->nTableIndex; }
inline int GetStatOr(unsigned char nVersion, StatList* pStatList, int nStat, int nDefault)
{
    if (D2ItemStatCostTxt* pRecord = sub_00000001400DD5D0(nVersion, nStat))
        if (const int nValue = sub_000000014020BB00(pStatList, nStat << 16, pRecord))
            return nValue;
    return nDefault;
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
void sub_00000001403EABE0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nType);   // 0x00000001403EABE0

inline int GetStat(unsigned char nVersion, StatList* pStatList, int nStat, int nLayer)
{
    D2ItemStatCostTxt* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB00(pStatList, (nStat << 16) + nLayer, pRecord);
}

typedef int (*CURSECALLBACK)(D2UnitStrc* pUnit, void* pArg);
void sub_000000014041B5C0(D2UnitStrc* pUnit, StatList* pStatList, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel);   // 0x000000014041B5C0
// iblis: differs the same objects under the type names this unit uses
StatList* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
// iblis: differs the same objects under the type names this unit uses
struct D2LinkedCurseStrc
{
    int n00;                                // 0x00
    int nSkillId;                           // 0x04
    int nSkillLevel;                        // 0x08
    int nDuration;                          // 0x0C
    const D2SkillsTxt* pSkillsTxtRecord;    // 0x10
};
inline int TypeOf(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }
inline unsigned int IdOf(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->dwUnitId; }
inline unsigned int GetOwnerGuidU(D2UnitStrc* pUnit) { unsigned int n = -1; if (pUnit) n = pUnit->dwOwnerGUID; return n; }

// Puts a skill's target state on one unit for another, and writes each of the two into the other's state list.
// 0x000000014040AF10
void sub_000000014040AF10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, const D2LinkedCurseStrc* pArgs)
{
    D2CurseStrc tCurse = {};
    tCurse.pUnit = pUnit;
    tCurse.pTarget = pTarget;
    tCurse.nSkill = pArgs->nSkillId;
    tCurse.nSkillLevel = pArgs->nSkillLevel;
    tCurse.nDuration = pArgs->nDuration;
    tCurse.nStat = -1;
    tCurse.nStatValue = 0;
    tCurse.nState = pArgs->pSkillsTxtRecord->wAuraTargetState;
    StatList* pStatList = ApplyState(&tCurse);
    if (pStatList)
    {
        const int nGuid = GetStatOr(pGame->nItemsTxtVersion, pStatList, 202, GetOwnerGuidU(pUnit));
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 350, pArgs->nSkillId, 0);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 351, pArgs->nSkillLevel, 0);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 202, nGuid, 0);
        sub_000000014041B5C0(pUnit, pStatList, pArgs->pSkillsTxtRecord, pArgs->nSkillId, pArgs->nSkillLevel);
        sub_000000014036AFD0(pGame, pTarget, pArgs->nSkillId, pArgs->nSkillLevel, nGuid, nGuid, pArgs->pSkillsTxtRecord->wAuraState, nullptr, pArgs->pSkillsTxtRecord->wAuraEvent, pArgs->pSkillsTxtRecord->wAuraEventFunc, pArgs->nSkillLevel);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 353, TypeOf(pUnit), 0);
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 354, IdOf(pUnit), 0);
        StatList* pSourceList = sub_000000014020EC20(pUnit, pArgs->pSkillsTxtRecord->wAuraState);
        if (pSourceList)
        {
            unsigned short nCount = static_cast<unsigned short>(GetStat(GetVersion(pUnit), pSourceList, 84, 0));
            STATLIST_SetStatValue(GetVersion(pUnit), pSourceList, 353, TypeOf(pTarget), nCount);
            STATLIST_SetStatValue(GetVersion(pUnit), pSourceList, 354, IdOf(pTarget), nCount);
            ++nCount;
            STATLIST_SetStatValue(GetVersion(pUnit), pSourceList, 84, nCount, 0);
        }
    }
}
