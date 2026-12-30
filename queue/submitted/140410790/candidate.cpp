#include "D2Assert.h"
#include <cstring>

struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0x120];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x4];
    int dwOwnerGUID;                        // 0x12C
};

struct D2SkillsTxt
{
    char p000[0x70];
    int dwAuraFilter;                       // 0x070
    short wAuraStat[6];                     // 0x074
    int dwAuraLenCalc;                      // 0x080
    int dwAuraRangeCalc;                    // 0x084
    int dwAuraStatCalc[6];                  // 0x088
    char p0A0[0x2];
    short wAuraTargetState;                 // 0x0A2
    char p0A4[0xEC];
    int dwCalc[4];                          // 0x190
};

struct D2DataTablesStrc
{
    char p0000[0x298];
    int nStates;                            // 0x0298
    char p029C[0xFC4];
    int nItemStats;                         // 0x1260
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Record_1400DD5D0
{
    char p00[0x5];
    unsigned char nFlags;                   // 0x05
};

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

struct Style_140377340
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    int nValue;                             // 0x04
    unsigned char nThird;                   // 0x08
};

struct Block_140377340
{
    Style_140377340 tStyle;                 // 0x00
    int aRest[11];                          // 0x0C
};

struct OwnStyleData_140377340
{
    char unk0x00[0x70];
    unsigned char nFlags;                   // 0x70
    char unk0x71[7];
    Block_140377340 tBlock;                 // 0x78
};

struct GameStyle_140377340
{
    char unk0x000[0x101];
    unsigned char nThird;                   // 0x101
    char unk0x102[2];
    unsigned char nFirst;                   // 0x104
    char unk0x105;
    unsigned char nSecond;                  // 0x106
    char unk0x107;
    int nValue;                             // 0x108
};
D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
// iblis: differs the same object under the type this unit uses
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240
int sub_000000014040F670(unsigned char nVersion, unsigned char nDifficulty, int nLength);   // 0x000000014040F670
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
unsigned int sub_0000000140255AB0(unsigned char nVersion, int nIndex);   // 0x0000000140255AB0
int sub_0000000140410270(D2UnitStrc* pUnit, D2CurseArgStrc* pArg);   // 0x0000000140410270
// iblis: differs the same object under the type this unit uses
int sub_0000000140361D30(D2GameStrc* pGame, int nTargetType, D2UnitStrc* pUnit, int nRange, int (*pfCallback)(D2UnitStrc* pUnit, D2CurseArgStrc* pArg), D2CurseArgStrc* pArg);   // 0x0000000140361D30
// iblis: differs the same object under the type this unit uses

inline bool GetBlock(OwnStyleData_140377340* pData, Block_140377340* pBlock)
{
    if (!pData)
        return false;
    *pBlock = pData->tBlock;
    return true;
}

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->dwUnitType == 1)
    {
        OwnStyleData_140377340* pData = *reinterpret_cast<OwnStyleData_140377340**>(reinterpret_cast<char*>(pUnit) + 0x10);
        if (pData && (pData->nFlags & 4))
        {
            Block_140377340 tBlock = pData->tBlock;
            tStyle = tBlock.tStyle;
        }
    }
    return tStyle;
}

inline unsigned char GetDifficulty(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    return GetStyle(pGame, pUnit).nFirst;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline unsigned int UNITS_GetOwnerGUID(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

inline void UNITS_SetFlag40(D2UnitStrc* pUnit)
{
    if (pUnit)
        pUnit->dwFlagEx |= 0x40;
}

// Puts a curse skill on everything in its range: gathers the stats, the length and the state that the skill's record gives and calls the
// curse on each unit that the record's filter lets through.
// 0x0000000140410790
int sub_0000000140410790(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;
    if (pSkillsTxtRecord->wAuraStat[0] < -1 || pSkillsTxtRecord->wAuraStat[0] >= GetTables(pGame->nItemsTxtVersion)->nItemStats)
        return 0;
    if (pSkillsTxtRecord->wAuraTargetState < 0 || pSkillsTxtRecord->wAuraTargetState >= GetTables(pGame->nItemsTxtVersion)->nStates)
        return 0;
    UNITS_SetFlag40(pUnit);
    const int nRange = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    int nLength = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    const int nState = pSkillsTxtRecord->wAuraTargetState;
    if (sub_0000000140255AB0(pGame->nItemsTxtVersion, nState))
    {
        const unsigned char nDifficulty = GetStyle(pGame, pUnit).nFirst;
        nLength = sub_000000014040F670(pGame->nItemsTxtVersion, nDifficulty, nLength);
    }
    D2CurseArgStrc tArg = {};
    tArg.pGame = pGame;
    tArg.pUnit = pUnit;
    tArg.nSkillId = nSkillId;
    tArg.nSkillLevel = nSkillLevel;
    tArg.nOwnerGuid = UNITS_GetOwnerGUID(pUnit);
    tArg.nDuration = nLength;
    tArg.bUpdateAnimRate = 0;
    // The six stats lie right before their six values, so one pointer serves both.
    const short* pRecordStat = pSkillsTxtRecord->wAuraStat;
    const int* pRecordCalc = pSkillsTxtRecord->dwAuraStatCalc;
    int* pValue = tArg.nAuraStatCalc;
    for (int i = 0; i < 6; ++i, ++pRecordStat, ++pValue, ++pRecordCalc)
    {
        pValue[-6] = -1;
        const short nStat = *pRecordStat;
        if (nStat < 0 || nStat >= GetTables(pGame->nItemsTxtVersion)->nItemStats)
            break;
        Record_1400DD5D0* pStatRecord = sub_00000001400DD5D0(pGame->nItemsTxtVersion, nStat);
        if (!pStatRecord)
            break;
        if (pStatRecord->nFlags & 1)
            tArg.bUpdateAnimRate = 1;
        pValue[-6] = *pRecordStat;
        *pValue = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, *pRecordCalc, nSkillId, nSkillLevel);
    }
    tArg.nAuraTargetState = nState;
    tArg.nCalcValue = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    return sub_0000000140361D30(pGame, pSkillsTxtRecord->dwAuraFilter, pUnit, nRange, sub_0000000140410270, &tArg);
}
