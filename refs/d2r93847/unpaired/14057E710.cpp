// 0x000000014057E710  D2Game\src\Skills\SkillMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvSt55_Mosquito (1.14d 0x005CD910). D2R reads the unit ids through the asserting
// getter and stores the target's type before its id.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x000[0x190];
    int dwCalc;                                      // +0x190
    int dwCalc194;                                   // +0x194
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    char _unk0x28[0x4];
    int nParam3;                                     // +0x2C
    int nParam4;                                     // +0x30
};

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
void sub_0000000140367100_InitSeed(D2SeedStrc* pSeed);   // 0x0000000140367100
void sub_0000000140367110(D2SeedStrc* pSeed, int nSeed);   // 0x0000000140367110
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0

// 0x000000014057E710
int sub_000000014057E710(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    D2SeedStrc seed;
    sub_0000000140367100_InitSeed(&seed);
#line 2163 "D2Game\\src\\Skills\\SkillMonst.cpp"
    sub_0000000140367110(&seed, UNITS_GetUnitId(pUnit, __FILE__, __LINE__) + UNITS_GetUnitId(pTarget, __FILE__, __LINE__));

    const int nMin = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc, nSkillId, nSkillLevel);
    const int nMax = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc194, nSkillId, nSkillLevel);
    int nValue = SEED_RollLimitedRandomNumber(&seed, nMax - nMin) + nMin;
    if (nValue < 1)
    {
        nValue = 1;
    }

    pSkill->nParam1 = nValue;
    pSkill->nParam3 = UNITS_GetUnitType(pTarget);
#line 2173 "D2Game\\src\\Skills\\SkillMonst.cpp"
    pSkill->nParam4 = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    return 1;
}
