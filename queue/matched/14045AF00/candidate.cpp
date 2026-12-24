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
// iblis: differs the same object under the type this unit uses
int sub_000000014045AE70(unsigned char nVersion, unsigned char nDifficulty, int nLength);   // 0x000000014045AE70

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
    // non-original: a compiler barrier in this copied-in body only; the original reads the value again after the call, at 0x14045AFDB.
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
int sub_00000001403ADA40(D2GameStrc* pGame, int nTargetType, D2UnitStrc* pUnit, int nRange, CURSECALLBACK pfCallback, void* pArg);   // 0x00000001403ADA40
// iblis: differs the same object under the type this unit uses
inline int GetOwnerGuid(D2UnitStrc* pUnit)
{
    unsigned int nGuid = -1;
    if (pUnit)
        nGuid = pUnit->dwOwnerGUID;
    return nGuid;
}
int sub_000000014045AB40(D2UnitStrc* pUnit, void* pArg);   // 0x000000014045AB40
inline int IsAiState(int nState)
{
    switch (nState)
    {
    case 23:
        return 1;
    case 56:
        return 1;
    }
    return 0;
}

// Casts the skill's curse on the units around the target: its six stats, its state and its events go along in the call.
// 0x000000014045AF00
int sub_000000014045AF00(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;
    if (pSkillsTxtRecord->wAuraStat[0] < -1
        || pSkillsTxtRecord->wAuraStat[0] >= (DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nItemStatCostTxtRecordCount)
        || pSkillsTxtRecord->wAuraTargetState < 0
        || pSkillsTxtRecord->wAuraTargetState >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
        return 0;
    const unsigned char nDifficulty = GetStyle(pGame, pUnit).nFirst;
    UNITS_SetFlag40(pUnit);
    const int bResetAi = IsAiState(pSkillsTxtRecord->wAuraTargetState);
    const int nRange = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    int nLength = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    if (bResetAi)
        nLength = sub_000000014045AE70(pGame->nItemsTxtVersion, nDifficulty, nLength);
    D2CurseArgStrc tArgs = {};
    tArgs.pGame = pGame;
    tArgs.pUnit = pUnit;
    tArgs.bResetAi = bResetAi;
    tArgs.nSkillId = nSkillId;
    tArgs.nSkillLevel = nSkillLevel;
    tArgs.nOwnerGuid = GetOwnerGuid(pUnit);
    tArgs.nDuration = nLength;
    tArgs.bUpdateAnimRate = 0;
    for (int i = 0; i < 6; ++i)
    {
        if (pSkillsTxtRecord->wAuraStat[i] < 0 || pSkillsTxtRecord->wAuraStat[i] >= (DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nItemStatCostTxtRecordCount))
        {
            tArgs.nAuraStat[static_cast<unsigned int>(i)] = -1;
            break;
        }
        const D2ItemStatCostTxt* pRecord = sub_00000001400F94C0(pGame->nItemsTxtVersion, pSkillsTxtRecord->wAuraStat[i]);
        if (!pRecord)
            break;
        if (pRecord->nFlags & 1)
            tArgs.bUpdateAnimRate = 1;
        tArgs.nAuraStat[i] = pSkillsTxtRecord->wAuraStat[i];
        tArgs.nAuraStatCalc[i] = sub_00000001402C1610(pGame->nItemsTxtVersion, GetCaster(pGame, pUnit), pSkillsTxtRecord->dwAuraStatCalc[i], nSkillId, nSkillLevel);
    }
    tArgs.nAuraTargetState = pSkillsTxtRecord->wAuraTargetState;
    tArgs.nAuraEvent[0] = pSkillsTxtRecord->wAuraEvent[0];
    tArgs.nAuraEventFunc[0] = pSkillsTxtRecord->wAuraEventFunc[0];
    tArgs.nAuraEvent[1] = pSkillsTxtRecord->wAuraEvent[1];
    tArgs.nAuraEventFunc[1] = pSkillsTxtRecord->wAuraEventFunc[1];
    tArgs.nAuraEvent[2] = pSkillsTxtRecord->wAuraEvent[2];
    tArgs.nAuraEventFunc[2] = pSkillsTxtRecord->wAuraEventFunc[2];
    tArgs.nAuraEvent[3] = pSkillsTxtRecord->wAuraEvent[3];
    tArgs.nAuraEventFunc[3] = pSkillsTxtRecord->wAuraEventFunc[3];
    return sub_00000001403ADA40(pGame, pSkillsTxtRecord->dwAuraFilter, pUnit, nRange, sub_000000014045AB40, &tArgs);
}
