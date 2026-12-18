// 0x00000001405794B0  Source/D2Game/Skills/SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo112_MonCurseCast (1.14d, Source/D2Game/SKILLS/SkillMonst.cpp) and D2MOO (MIT):
// a monster casts one of five curses picked at random on the units around its target.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x80];
    int dwAuraLenCalc;                               // +0x80
    int dwAuraRangeCalc;                             // +0x84
    char _unk0x88[0x1A];
    short wAuraTargetState;                          // +0xA2
    char _unk0xA4[0x114];
    int dwParam[8];                                  // +0x1B8
};

struct D2DataTables
{
    char _unk0x00[0x298];
    unsigned long long nStatesTxtRecordCount;        // +0x298
};

// What the curse callback gets for every unit in range.
struct D2CurseArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pUnit;                               // +0x08
    int bResetAi;                                    // +0x10
    int bUpdateAnimRate;                             // +0x14
    int nSkillId;                                    // +0x18
    int nSkillLevel;                                 // +0x1C
    int _unk0x20;
    int nDuration;                                   // +0x24
    int nAuraStat[6];                                // +0x28
    int nAuraStatCalc[6];                            // +0x40
    int nAuraTargetState;                            // +0x58
    int _unk0x5C;
    short nAuraEvent[4];                             // +0x60
    short nAuraEventFunc[4];                         // +0x68
};

typedef int (*CURSECALLBACK)(D2UnitStrc* pUnit, void* pArg);

extern const int gaMonCurseIds[5];   // 0x0000000141D3E798

D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int sub_000000014033D3A0(unsigned char nDataSet, int nLevel, int nSkill);   // 0x000000014033D3A0
int sub_0000000140434390(D2GameStrc* pGame, int nTargetType, D2UnitStrc* pUnit, int nRange, CURSECALLBACK pfCallback, void* pArg);   // 0x0000000140434390
int sub_000000014055A7E0(D2UnitStrc* pUnit, void* pArg);   // 0x000000014055A7E0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

inline unsigned int SEED_RollRandomNumberInline(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

// 0x00000001405794B0
int SKILLS_SrvDo112_MonCurseCast(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const int nIndex = SEED_RollRandomNumberInline(UNITS_GetSeed(pUnit)) % 5;
    const int nCurseSkillId = gaMonCurseIds[nIndex];
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nCurseSkillId);
    if (!pSkillsTxtRecord || pSkillsTxtRecord->wAuraTargetState < 0 || pSkillsTxtRecord->wAuraTargetState >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nStatesTxtRecordCount))
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);
    const int nRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nCurseSkillId, nSkillLevel);
    const int nDuration = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nCurseSkillId, nSkillLevel);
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
        const int nResSubstraction = sub_000000014033D3A0(pGame->nDataSet, nSkillLevel, nCurseSkillId);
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

    return sub_0000000140434390(pGame, 3, pUnit, nRange, sub_000000014055A7E0, &args);
}
