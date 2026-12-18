// 0x00000001405AA430  D2Game\src\Ai\AiBaal.cpp
// D2R's AIBAAL_GetUberTargetScore, from Iblis-Codex's 1.14d body (Source/D2Game/Ai/AiBaal.cpp, 0x005FBB00): weighs a
// target by resistances, max damage, the cold state, low life, its left/right skills' attack rank and how reachable it
// is (D2R folds the cold and life multipliers into the weights); monsters with a MonStats threat of 1 or less score 0, every other score is at least 1. D2R dropped the
// command-point distance term (and the command argument).

struct D2UnitStrc;
struct D2SkillStrc;

struct D2SkillsTxt
{
    unsigned char pad0x000[0x230];
    unsigned char nAttackRank;                         // +0x230
};

struct D2MonStatsTxt
{
    unsigned char pad00[0x89];
    unsigned char nThreat;                             // +0x89
};

int sub_0000000140348650(D2UnitStrc*, D2UnitStrc*, int, int); // 0x0000000140348650
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer); // 0x00000001402F5020
int STATES_CheckState(D2UnitStrc*, int); // 0x00000001403351B0
int sub_000000014034A220(D2UnitStrc* pUnit); // 0x000000014034A220
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2SkillStrc* UNITS_GetLeftSkill(D2UnitStrc* hUnit);   // 0x000000014034A540
D2SkillStrc* UNITS_GetRightSkill(D2UnitStrc* hUnit);   // 0x000000014034B400
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nValue, int nUnused);   // 0x000000014033D1E0
// iblis: differs the caller passes 1 as a 32-bit value (mov r8d, eax with eax = 1; lea r8d, [r9 + 1]), not a byte
int sub_000000014033E080(D2SkillStrc* pSkill, const char* szFile, int nLine);   // 0x000000014033E080
// iblis: differs the caller passes __FILE__ and the line in rdx/r8d, as SKILLS_GetSkillIdFromSkill does in 1.14d
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_0000000140597470(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140597470
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId); // 0x00000001400976E0

// 0x00000001405AA430
int sub_00000001405AA430(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    const int bInMeleeRange = sub_0000000140348650(pUnit, pTarget, 0, 0);

    const int nDamageResist = STATLIST_UnitGetStatValue(pTarget, 36, 0);
    const int nFireResist = STATLIST_UnitGetStatValue(pTarget, 39, 0);
    const int nLightningResist = STATLIST_UnitGetStatValue(pTarget, 41, 0);
    const int nMagicResist = STATLIST_UnitGetStatValue(pTarget, 37, 0);
    const int nColdResist = STATLIST_UnitGetStatValue(pTarget, 43, 0);
    const int nResistWeight = (nFireResist + nColdResist + nLightningResist + 4 * (nDamageResist + 2 * nMagicResist)) / 15;

    const int nMaxDamage = STATLIST_UnitGetStatValue(pTarget, 22, 0);
    const int nFireMaxDamage = STATLIST_UnitGetStatValue(pTarget, 49, 0);
    const int nLightningMaxDamage = STATLIST_UnitGetStatValue(pTarget, 51, 0);
    const int nMagicMaxDamage = STATLIST_UnitGetStatValue(pTarget, 53, 0);
    const int nColdMaxDamage = STATLIST_UnitGetStatValue(pTarget, 55, 0);
    const int nPoisonMaxDamage = STATLIST_UnitGetStatValue(pTarget, 58, 0) >> 8;
    const int nDamageWeight = (nMaxDamage + nFireMaxDamage + nLightningMaxDamage + nMagicMaxDamage + nColdMaxDamage + nPoisonMaxDamage) / 2;

    const int nColdStateWeight = STATES_CheckState(pTarget, 11) ? 200 : 0;
    const int nLifePercentageWeight = sub_000000014034A220(pTarget) < 20 ? 300 : 0;

    int nLeftSkillLevel;
    int nRightSkillLevel;
    int nLeftSkillAttackRank;
    int nRightSkillAttackRank;
    nLeftSkillLevel = 0;
    nRightSkillLevel = 0;
    nLeftSkillAttackRank = 0;
    nRightSkillAttackRank = 0;

    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    D2SkillStrc* pLeftSkill = UNITS_GetLeftSkill(pTarget);
    if (pLeftSkill)
    {
        nLeftSkillLevel = sub_000000014033D1E0_GetSkillLevel(pTarget, pLeftSkill, 1, 0);
#line 118 "D2Game\\src\\Ai\\AiBaal.cpp"
        nLeftSkillAttackRank = SKILLS_GetSkillsTxtRecord(nDataSet, sub_000000014033E080(pLeftSkill, __FILE__, __LINE__))->nAttackRank;
    }

    D2SkillStrc* pRightSkill = UNITS_GetRightSkill(pTarget);
    if (pRightSkill)
    {
        nRightSkillLevel = sub_000000014033D1E0_GetSkillLevel(pTarget, pRightSkill, 1, 0);
#line 125 "D2Game\\src\\Ai\\AiBaal.cpp"
        nRightSkillAttackRank = SKILLS_GetSkillsTxtRecord(nDataSet, sub_000000014033E080(pRightSkill, __FILE__, __LINE__))->nAttackRank;
    }

    const int nAttackRankWeight = (nLeftSkillLevel * nLeftSkillAttackRank + nRightSkillLevel * nRightSkillAttackRank) / 4;

    int nCollisionRangeWeight = 0;
    if (bInMeleeRange)
    {
        nCollisionRangeWeight = 100;
    }
    else if (sub_0000000140597470(pUnit, pTarget))
    {
        nCollisionRangeWeight = 75;
    }

    if (UNITS_GetUnitType(pTarget) == 1)
    {
#line 140 "D2Game\\src\\Ai\\AiBaal.cpp"
        const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(nDataSet, UNITS_GetUnitClassId(pTarget, __FILE__, __LINE__));
        if (!pMonStatsTxtRecord)
            return 0;

        if (pMonStatsTxtRecord->nThreat <= 1)
            return 0;
    }

    int nTotalScore = (nResistWeight + 5 * nCollisionRangeWeight + 2 * (nDamageWeight + nAttackRankWeight + nColdStateWeight) + nLifePercentageWeight) / 22;
    if (!nTotalScore)
        nTotalScore = 1;

    return nTotalScore;
}
