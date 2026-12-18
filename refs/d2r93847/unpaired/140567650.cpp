// 0x0000000140567650  D2Game\src\Skills\SkillBar.cpp
// D2R-only skill do (Colossal Ancients): runs the base do 0x140568920, then reads a follow-up skill and its level
// from the skill's calc4/calc5 and casts it through 0x14056B020 when it is a valid skills.txt row.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2SkillsTxt
{
    unsigned char pad0x000[0x194];
    int dwCalc194;                                       // +0x194
    int nConsumeChargeCalc;                                       // +0x198
    unsigned char pad0x19C[0x1A0 - 0x19C];
    int dwCalc1A0;                                       // +0x1A0
    int dwCalc1A4;                                       // +0x1A4
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                           // +0x00
};

struct D2DataTablesStrc
{
    unsigned char pad0x00[0x11B8];
    unsigned long long nSkillRecords;          // +0x11B8
};

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)
D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nUnused);   // 0x000000014033DD40
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
void sub_000000014056B020(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014056B020
int sub_0000000140568920(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140568920

// 0x0000000140567650
int sub_0000000140567650(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const int nResult = sub_0000000140568920(pGame, pUnit, nSkillId, nSkillLevel);
    D2SkillStrc* pSkill = sub_000000014033DD40_GetSkill(pUnit, nSkillId, 0);
    const int nFollowUpSkill = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkill->pSkillsTxt->dwCalc1A0, nSkillId, nSkillLevel);
    const int nFollowUpLevel = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkill->pSkillsTxt->dwCalc1A4, nSkillId, nSkillLevel);
    if (nFollowUpSkill > 0 && nFollowUpSkill < NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nSkillRecords))
        sub_000000014056B020(pGame, pUnit, nFollowUpSkill, nFollowUpLevel);

    return nResult;
}
