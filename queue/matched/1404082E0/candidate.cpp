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
    char pB4[6];
    short wPassiveStat[14];                 // 0xBA
    char pD6[2];
    unsigned int dwPassiveCalc[14];         // 0xD8
    char p110[0x80];
    int dwCalc[4];                          // 0x190
    char p1A0[0x18];
    short w1B8;                             // 0x1B8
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
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
const D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
// iblis: differs the same object, seen through the types this unit names
void sub_000000014032E850(D2UnitStrc* pUnit, int nAlignment, int bSet);   // 0x000000014032E850
// iblis: differs the same object, seen through the types this unit names
void sub_00000001403EABE0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nType);   // 0x00000001403EABE0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240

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
// iblis: differs the same object, seen through the types this unit names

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
StatList* ApplyState(D2CurseStrc* pCurse);   // 0x0000000140363230
// iblis: differs the same object, seen through the types this unit names
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
int sub_000000014020BB00(StatList* pStatList, int nKey, D2ItemStatCostTxt* pRecord);   // 0x000000014020BB00
// iblis: differs the same object, seen through the types this unit names
void sub_000000014036AFD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nOwnerGuid, int nUnused5, int nState, D2UnitStrc* pOwner, const short* pEvents, const short* pFunctions, int nUnused10);   // 0x000000014036AFD0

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
int sub_0000000140364820(D2UnitStrc* pUnit, int nState, int bSelf);   // 0x0000000140364820
void sub_00000001403EABE0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nType);   // 0x00000001403EABE0

__forceinline int IsDead(D2UnitStrc* pUnit)
{
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return 1;
        return 0;
    }
}

typedef int (*CURSECALLBACK)(D2UnitStrc* pUnit, void* pArg);
struct D2DamageStrc;
void sub_000000014041B5C0(D2UnitStrc* pUnit, StatList* pStatList, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel);   // 0x000000014041B5C0
// iblis: differs the same object, seen through the types this unit names

inline bool IsMonster(D2UnitStrc* pUnit) { return pUnit && pUnit->dwUnitType == 1; }
inline bool IsPlayer(D2UnitStrc* pUnit) { return pUnit && pUnit->dwUnitType == 0; }

// Unit event: puts the skill's target state on the unit that was hit for as long as the skill's first calc says. The state
// 217 brings its own three events.
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x00000001404082E0
int sub_00000001404082E0(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel, int nOwnerGuid)
{
    ParamHold<int> t_nSkillId(nSkillId);
    if (!pUnit)
        return 0;
    if (!IsMonster(pTarget) && !IsPlayer(pTarget))
        return 0;
    if (IsDead(pUnit) || IsDead(pTarget))
        return 0;
    const D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(pGame->nItemsTxtVersion, t_nSkillId.v);
    if (!pSkillsTxtRecord)
        return 0;
    const int nDuration = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwCalc[0], t_nSkillId.v, nSkillLevel);
    if (nDuration <= 0)
        return 0;
    if (pSkillsTxtRecord->wAuraTargetState < 0 || pSkillsTxtRecord->wAuraTargetState >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
        return 0;
    sub_0000000140364820(pTarget, pSkillsTxtRecord->wAuraTargetState, 0);
    D2CurseStrc tCurse;
    tCurse.nDuration = nDuration;
    tCurse.pStateRemoveCallback = nullptr;
    tCurse.nStatValue = 0;
    tCurse.nState = pSkillsTxtRecord->wAuraTargetState;
    tCurse.pUnit = pUnit;
    tCurse.pTarget = pTarget;
    tCurse.nSkill = t_nSkillId.v;
    tCurse.nSkillLevel = nSkillLevel;
    tCurse.nStat = -1;
    StatList* pStatList = ApplyState(&tCurse);
    if (!pStatList)
        return 0;
    sub_000000014041B5C0(pUnit, pStatList, pSkillsTxtRecord, t_nSkillId.v, nSkillLevel);
    STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 350, t_nSkillId.v, 0);
    STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 351, nSkillLevel, 0);
    STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 202, nOwnerGuid, 0);
    const int nCount = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwCalc[2], t_nSkillId.v, nSkillLevel);
    if (nCount > 0)
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, 84, nCount, 0);
    if (tCurse.nState == 217)
    {
        const short aEvents[4] = { 2, 1, 15, -1 };
        const short aFunctions[4] = { pSkillsTxtRecord->w1B8, pSkillsTxtRecord->w1B8, pSkillsTxtRecord->w1B8, -1 };
        const int nGuid = GetStatOr(pGame->nItemsTxtVersion, pStatList, 202, nOwnerGuid);
        sub_000000014036AFD0(pGame, pTarget, t_nSkillId.v, nSkillLevel, nGuid, 0, 217, nullptr, aEvents, aFunctions, 0);
    }
    return 1;
}
