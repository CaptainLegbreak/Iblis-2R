// Source/D2Game/Skills/SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo112_MonCurseCast (1.14d, Source/D2Game/SKILLS/SkillMonst.cpp) and D2MOO (MIT):
// a monster casts one of five curses picked at random on the units around its target.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2CurseArgStrc;
struct D2DataTables;
struct D2DataTablesSlotStrc;
struct D2GameStrc;
struct D2SeedStrc;
struct D2SkillsTxt;
struct D2UnitStrc;

typedef int (*CURSECALLBACK)(D2UnitStrc* pUnit, void* pArg);
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;                 // 0x106
};

struct D2SkillsTxt
{
    char unk0x00[0x80];
    int dwAuraLenCalc;                      // 0x80
    int dwAuraRangeCalc;                    // 0x84
    char unk0x88[0x1A];
    short wAuraTargetState;                 // 0xA2
    char unk0xA4[0x114];
    int dwParam[8];                         // 0x1B8
};

struct D2DataTables
{
    char unk0x00[0x2D0];
    unsigned long long nStatesTxtRecordCount; // 0x2D0
};

struct D2CurseArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    int bResetAi;                           // 0x10
    int bUpdateAnimRate;                    // 0x14
    int nSkillId;                           // 0x18
    int nSkillLevel;                        // 0x1C
    char unk0x20[0x4];
    int nDuration;                          // 0x24
    int nAuraStat[6];                       // 0x28
    int nAuraStatCalc[6];                   // 0x40
    int nAuraTargetState;                   // 0x58
    char unk0x5C[0x4];
    short nAuraEvent[4];                    // 0x60
    short nAuraEventFunc[4];                // 0x68
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc
{
    char unk0x00[0x28];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0xF4];
    unsigned int dwFlagEx;                   // 0x124
};

struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};

extern const int gaMonCurseIds[5];   // 0x0000000141734000
const D2SkillsTxt* sub_000000014006CD90(unsigned char nItemsTxtVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
int sub_00000001402C1610(unsigned char nItemsTxtVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
// iblis: differs the same object under the type this unit uses
int sub_0000000140294980(unsigned char nItemsTxtVersion, int nLevel, int nSkill);   // 0x0000000140294980
int sub_00000001403ADA40(D2GameStrc* pGame, int nTargetType, D2UnitStrc* pUnit, int nRange, CURSECALLBACK pfCallback, void* pArg);   // 0x00000001403ADA40
int sub_000000014045AB40(D2UnitStrc* pUnit, void* pArg);   // 0x000000014045AB40

inline unsigned int SEED_RollRandomNumberInline(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline D2DataTables* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet)
{
    D2_ASSERT(pUnit);
        unsigned int dwFlagEx = pUnit->dwFlagEx;
        if (bSet)
           pUnit->dwFlagEx = dwFlagEx | 0x40;
        else
           pUnit->dwFlagEx = dwFlagEx & ~0x40u;
}

// 0x000000014047C530
int SKILLS_SrvDo112_MonCurseCast(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const int nIndex = SEED_RollRandomNumberInline(UNITS_GetSeed(pUnit)) % 5;
    const int nCurseSkillId = gaMonCurseIds[nIndex];
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nCurseSkillId);
    if (!pSkillsTxtRecord || pSkillsTxtRecord->wAuraTargetState < 0 || pSkillsTxtRecord->wAuraTargetState >= static_cast<int>(DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);
    const int nRange = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nCurseSkillId, nSkillLevel);
    const int nDuration = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nCurseSkillId, nSkillLevel);
    D2CurseArgStrc args = {};
    args.pGame = pGame;
    args.pUnit = pUnit;
    args.bResetAi = 0;
    args.nSkillId = nCurseSkillId;
    args.nSkillLevel = nSkillLevel;
    args.nDuration = nDuration;
    args.bUpdateAnimRate = 0;
    args.nAuraTargetState = pSkillsTxtRecord->wAuraTargetState;
    for (int i = 0; i < 6; ++i)
    {
        args.nAuraStat[i] = -1;
        args.nAuraStatCalc[i] = 0;
    }

    switch (nIndex)
    {
    case 0:
        args.nAuraStat[0] = 36;
        args.nAuraStatCalc[0] = -100;
        break;

    case 1:
        args.nAuraStat[0] = 25;
        args.nAuraStatCalc[0] = -50;
        break;

    case 2:
        args.nAuraEvent[0] = 1;
        args.nAuraEventFunc[0] = 5;
        args.nAuraEvent[1] = 2;
        args.nAuraEventFunc[1] = 5;
        break;

    case 3:
        args.bUpdateAnimRate = 1;
        args.nAuraStat[0] = 67;
        args.nAuraStatCalc[0] = pSkillsTxtRecord->dwParam[6];
        args.nAuraStat[1] = 25;
        args.nAuraStatCalc[1] = -50;
        args.nAuraStat[2] = 36;
        args.nAuraStatCalc[2] = -50;
        args.nAuraStat[3] = 68;
        args.nAuraStatCalc[3] = pSkillsTxtRecord->dwParam[6];
        break;

    default:
    {
        const int nResSubstraction = sub_0000000140294980(pGame->nItemsTxtVersion, nSkillLevel, nCurseSkillId);
        args.nAuraStat[0] = 37;
        args.nAuraStatCalc[0] = -nResSubstraction;
        args.nAuraStat[1] = 39;
        args.nAuraStatCalc[1] = -nResSubstraction;
        args.nAuraStat[2] = 41;
        args.nAuraStatCalc[2] = -nResSubstraction;
        args.nAuraStat[3] = 43;
        args.nAuraStatCalc[3] = -nResSubstraction;
        args.nAuraStat[4] = 45;
        args.nAuraStatCalc[4] = -nResSubstraction;
        break;
    }
    }

    return sub_00000001403ADA40(pGame, 3, pUnit, nRange, sub_000000014045AB40, &args);
}
