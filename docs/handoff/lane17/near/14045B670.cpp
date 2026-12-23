#include "D2Assert.h"
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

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
    char p18[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char p40[0xA8];
    int ownerType;                          // 0x0E8
    int ownerId;                            // 0x0EC
    char pF0[0x34];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int nOwnerGuid;                         // 0x12C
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
struct Block_140377340
{
    char aHeader[0x14];      // 0x00
    Style_140377340 tStyle;  // 0x14
    char aRest[0x3C - 0x1C]; // 0x1C (0x3C bytes in all)
};
struct Data_140377340
{
    char pad0[0x30];
    unsigned char nFlags;    // 0x30
    char pad31[0x78 - 0x31];
    Block_140377340 tBlock;  // 0x78
};
struct Unit_140377340
{
    int nType;               // 0x00
    char pad4[0x10 - 4];
    Data_140377340* pData;   // 0x10
};
struct Defaults_140377340
{
    char pad0[0x101];
    unsigned char nThird;    // 0x101
    char pad102[0x104 - 0x102];
    unsigned char nFirst;    // 0x104
    char pad105;
    unsigned char nSecond;   // 0x106
    char pad107;
    int nValue;              // 0x108
};
static __declspec(noinline) Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit);

// The verified body, kept here so the compiler sees which registers the call leaves alone, as the original's
// whole-program build did.
// 0x0000000140377340
static Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit)
{
    _ReadWriteBarrier();
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}
inline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    return sub_0000000140377340(reinterpret_cast<Defaults_140377340*>(pGame), reinterpret_cast<Unit_140377340*>(pUnit));
}

struct AttractArg_14045B670
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    int nSkillId;                           // 0x10
    int nSkillLevel;                        // 0x14
    unsigned char nUnitType;                // 0x18
    int nUnitGUID;                          // 0x1C
    int nLength;                            // 0x20
};
typedef int (*AURACALLBACK)(D2UnitStrc* pUnit, void* pArg);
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
int sub_000000014045AE70(unsigned char nVersion, unsigned char nDifficulty, int nLength);   // 0x000000014045AE70
int sub_00000001403ADA40(D2GameStrc* pGame, int nTargetType, D2UnitStrc* pUnit, int nRange, AURACALLBACK pfCallback, void* pArg);   // 0x00000001403ADA40
void ApplyState(D2CurseStrc* pCurse);   // 0x00000001403AEF40
int sub_000000014045B570(D2UnitStrc* pUnit, void* pArg);   // 0x000000014045B570
void sub_000000014045B500(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState);   // 0x000000014045B500

inline D2UnitStrc* GetPathTarget(D2DynamicPathStrc* pPath)
{
    if (!pPath)
        return nullptr;
    return pPath->pTargetUnit;
}
inline D2UnitStrc* GetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = GetPathTarget(pPath);
    return pTarget != pUnit ? pTarget : nullptr;
}
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData && pUnit->pMonsterData->pAiControl)
    {
        AiControl_14045B670* pAiControl = pUnit->pMonsterData->pAiControl;
        if (pAiControl->pGame)
            return sub_00000001403772D0(pAiControl->pGame, pAiControl->nOwnerType, pAiControl->nOwnerId);
    }
    return nullptr;
}
inline void AIGENERAL_LeaveOwner(D2UnitStrc* pUnit)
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
inline unsigned char GetUnitType(D2UnitStrc* pUnit) { if (!pUnit) return 6; return static_cast<unsigned char>(pUnit->dwUnitType); }
inline unsigned int GetUnitId(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->dwUnitId; }

inline void SetTarget(AttractArg_14045B670* pArg, unsigned char nType, int nId) { pArg->nUnitType = nType; pArg->nUnitGUID = nId; }
inline void SetTarget(AttractArg_14045B670* pArg, D2UnitStrc* pTarget) { pArg->nUnitType = GetUnitType(pTarget); pArg->nUnitGUID = GetUnitId(pTarget); }
// The necromancer's Attract: makes the target everyone's enemy, turns the monsters around it on it and puts the
// skill's state on it.
// 0x000000014045B670
int sub_000000014045B670(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;
    D2UnitStrc* pTarget = GetTarget(pGame, pUnit);
    if (!sub_000000014045A390(pGame, pUnit, pTarget))
        return 0;
    if (pSkillsTxtRecord->wAuraStat[0] < -1
        || pSkillsTxtRecord->wAuraStat[0] >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nItemStatCostTxtRecordCount
        || pSkillsTxtRecord->wAuraTargetState < 0
        || pSkillsTxtRecord->wAuraTargetState >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
        return 0;
    const unsigned char nDifficulty = GetStyle(pGame, pUnit).nFirst;
    UNITS_SetFlag40(pUnit);
    sub_0000000140379F40(pTarget, 1, 1);
    sub_0000000140436870(pGame, pTarget, nullptr, 9);
    AIGENERAL_LeaveOwner(pTarget);
    const int nRange = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    const int nBaseLength = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    const int nLength = sub_000000014045AE70(pGame->nItemsTxtVersion, nDifficulty, nBaseLength);
 D2CurseStrc tCurse;
 {
        AttractArg_14045B670 tArg;
        tArg.pGame = pGame;
        tArg.pUnit = pUnit;
        tArg.nSkillId = nSkillId;
        tArg.nSkillLevel = nSkillLevel;
        tArg.nLength = nLength;
        tArg.nUnitType = GetUnitType(pTarget);
        tArg.nUnitGUID = GetUnitId(pTarget);
        sub_00000001403ADA40(pGame, pSkillsTxtRecord->dwAuraFilter, pUnit, nRange, sub_000000014045B570, &tArg);
    }
     tCurse.nState = pSkillsTxtRecord->wAuraTargetState;
    tCurse.pStateRemoveCallback = sub_000000014045B500;
    tCurse.nStatValue = 0;
    tCurse.pUnit = pUnit;
    tCurse.pTarget = pTarget;
    tCurse.nSkill = nSkillId;
    tCurse.nSkillLevel = nSkillLevel;
    tCurse.nDuration = nLength;
    tCurse.nStat = -1;
     ApplyState(&tCurse);
    return 1;
}
