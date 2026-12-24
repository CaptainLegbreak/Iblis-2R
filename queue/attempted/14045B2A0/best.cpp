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
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    MonsterData_14045B670* pMonsterData;    // 0x010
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
struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
const D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
// iblis: differs the same object under the type this unit uses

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
D2ItemStatCostTxt* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
// iblis: differs the same object under the type this unit uses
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
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
bool sub_0000000140284120(D2UnitStrc* pUnit, bool bFlag2, bool bFlag3, bool bFlag4, bool bFlag5);   // 0x0000000140284120
int sub_000000014045AA40(void* pUnused, D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014045AA40
// iblis: differs the same object under the type this unit uses
int CanApply(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014045A950
StatList* ApplyState(D2CurseStrc* pCurse);   // 0x00000001403AEF40
// iblis: differs the same object under the type this unit uses
void sub_000000014045A8C0();   // 0x000000014045A8C0
void sub_0000000140441530(D2GameStrc* pGame, D2UnitStrc* pUnit, AiControl_14045B670* pAiControl, int nAiState);   // 0x0000000140441530
// iblis: differs the same object under the type this unit uses
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254220
void Animation(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014027FE50
int sub_0000000140250EA0(StatList* pStatList, int nKey, D2ItemStatCostTxt* pRecord);   // 0x0000000140250EA0
// iblis: differs the same object under the type this unit uses
void sub_00000001403C9CA0(void* pUnused, D2UnitStrc* pUnit, int nType, int nState);   // 0x00000001403C9CA0
long long sub_00000001403B6C30(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nSkillId, int nSkillLevel, int nOwnerGuid, int nFunction, int nType, int nState, D2UnitStrc* pOwner);   // 0x00000001403B6C30
static __declspec(noinline) void sub_00000001403B6D00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nOwnerGuid, int nUnused5, int nState, D2UnitStrc* pOwner, const short* pEvents, const short* pFunctions, int nUnused10);   // 0x00000001403B6D00

// The verified body, kept here so the compiler sees that it keeps no pointer to the events, as the original's
// whole-program build did.
// 0x00000001403B6D00
static void sub_00000001403B6D00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nOwnerGuid, int nUnused5, int nState, D2UnitStrc* pOwner, const short* pEvents, const short* pFunctions, int nUnused10)
{
    if (pEvents[0] < 0 || pFunctions[0] <= 0)
        return;
    // The first argument is one that function never uses.
    sub_00000001403C9CA0(pUnit, pUnit, 1, nState);
    for (long long i = 0; i < 4; ++i)
    {
        if (pEvents[i] < 0 && pFunctions[i] <= 0)
            return;
        sub_00000001403B6C30(pGame, pUnit, pEvents[i], nSkillId, nSkillLevel, nOwnerGuid, pFunctions[i], 1, nState, pOwner);
    }
}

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
    return sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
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
    return sub_00000001403772D0(pArgs->pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}
inline D2UnitStrc* GetCaster(D2CurseArgStrc* pArgs)
{
    D2UnitStrc* pUnit = pArgs->pUnit;
    if (pUnit && pUnit->dwUnitType == 3)
        return GetOwner2(pArgs, pUnit);
    return pUnit;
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
static __declspec(noinline) Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit);   // 0x0000000140377340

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

typedef int (*CURSECALLBACK)(D2UnitStrc* pUnit, void* pArg);
inline int GetOwnerGuid(D2UnitStrc* pUnit)
{
    int nGuid = -1;
    if (pUnit)
        nGuid = pUnit->dwOwnerGUID;
    return nGuid;
}
static __declspec(noinline) int sub_000000014045AB40(D2UnitStrc* pUnit, void* pArg);   // 0x000000014045AB40
// The verified body, kept here so the compiler sees that the callback keeps no pointer to the arguments, as the
// original's whole-program build did.
// 0x000000014045AB40
static int sub_000000014045AB40(D2UnitStrc* pUnit, void* pArg)
{
    D2CurseArgStrc* pArgs = static_cast<D2CurseArgStrc*>(pArg);
    const unsigned char nVersion = GetVersion(pUnit);
    if (pArgs->bResetAi)
    {
        if (GetUnitType(pUnit) != 1)
            return 0;
        if (STATLIST_GetUnitAlignment(pUnit) == 1)
            return 0;
        if (!sub_0000000140284120(pUnit, true, true, true, true))
            return 0;
    }
    int nValue = 0;
    if (pArgs->nAuraStat[0] >= 0)
    {
        nValue = sub_000000014045AA40(nullptr, pUnit, pArgs->nAuraStat[0], pArgs->nAuraStatCalc[0]);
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
    tCurse.pStateRemoveCallback = pArgs->bResetAi ? reinterpret_cast<void (*)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState)>(sub_000000014045A8C0) : nullptr;
    StatList* pStatList = ApplyState(&tCurse);
    if (!pStatList)
        return 0;
    if (pArgs->bResetAi)
        ExecuteCurseTargetAi(pArgs->pGame, pUnit, pArgs->nSkillId);
    for (int i = 1; i < 6; ++i)
    {
        if (pArgs->nAuraStat[i] >= 0 && pArgs->nAuraStat[i] < DATATBLS_GetDataTables(nVersion)->nItemStatCostTxtRecordCount)
        {
            const int nStatValue = sub_000000014045AA40(nullptr, pUnit, pArgs->nAuraStat[i], pArgs->nAuraStatCalc[i]);
            if (nStatValue)
                STATLIST_SetStatValue(nVersion, pStatList, pArgs->nAuraStat[i], nStatValue, 0);
        }
    }
    if (pArgs->bUpdateAnimRate)
        Animation(pUnit, g_00000001415F6C40, 0);
    const int nGuid = GetStatOr(nVersion, pStatList, 202, pArgs->nOwnerGuid);
    D2UnitStrc* pOwner = GetCaster(pArgs);
    sub_00000001403B6D00(pArgs->pGame, pUnit, pArgs->nSkillId, pArgs->nSkillLevel, nGuid, nGuid, pArgs->nAuraTargetState, pOwner, pArgs->nAuraEvent, pArgs->nAuraEventFunc, nGuid);
    return 1;
}

// Puts the curse of skill 71 (Dim Vision) on one unit, as if this unit had cast it at the given level.
// 0x000000014045B2A0
void sub_000000014045B2A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, 71);
    if (!pSkillsTxtRecord)
        return;
    const Style_140377340 tStyle = GetStyle(pGame, pUnit);
    const int nBaseLength = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraLenCalc, 71, nSkillLevel);
    const int nLength = sub_000000014045AE70(pGame->nItemsTxtVersion, tStyle.nFirst, nBaseLength);
    D2CurseArgStrc tArgs = {};
    tArgs.pGame = pGame;
    tArgs.pUnit = pUnit;
    tArgs.bResetAi = 1;
    tArgs.nSkillId = 71;
    tArgs.nSkillLevel = nSkillLevel;
    tArgs.nOwnerGuid = GetOwnerGuid(pUnit);
    tArgs.nDuration = nLength;
    tArgs.bUpdateAnimRate = 0;
    for (long i = 0; static_cast<int>(i) < 6; ++i)
    {
        if (pSkillsTxtRecord->wAuraStat[i] < 0 || pSkillsTxtRecord->wAuraStat[i] >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nItemStatCostTxtRecordCount)
        {
            tArgs.nAuraStat[static_cast<unsigned int>(i)] = -1;
            break;
        }
        const D2ItemStatCostTxt* pStat = sub_00000001400F94C0(pGame->nItemsTxtVersion, pSkillsTxtRecord->wAuraStat[i]);
        if (!pStat)
            break;
        if (pStat->nFlags & 1)
            tArgs.bUpdateAnimRate = 1;
        tArgs.nAuraStat[i] = pSkillsTxtRecord->wAuraStat[i];
        tArgs.nAuraStatCalc[i] = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraStatCalc[i], 71, nSkillLevel);
    }
    tArgs.nAuraTargetState = pSkillsTxtRecord->wAuraTargetState;
    sub_000000014045AB40(pTarget, &tArgs);
}
