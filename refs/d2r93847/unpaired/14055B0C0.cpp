// 0x000000014055B0C0  Source/D2Game/Skills/SkillNec.cpp
// Adapted from Iblis-Codex SKILLS_EventFunc26_ShareDamageWithOwner (1.14d, Source/D2Game/SKILLS/SkillNec.cpp) and
// D2MOO (MIT): a minion hands a share of the damage it takes (its first monster skill's fifth parameter, in
// percent) to its living owner, never taking the owner below one hit point. The ratio helper is 1.14d's
// DATATBLS_ApplyRatio.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2DamageStrc
{
    char _unk0x00[0x134];
    int nAmount;                                     // +0x134
};

struct D2MonStatsTxt
{
    char _unk0x00[0x1C4];
    short nSkills[8];                                // +0x1C4
};

struct D2SkillsTxt
{
    char _unk0x00[0x1C8];
    int nScaleMin;                                   // +0x1C8
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitStrc* AIGENERAL_GetAiOwner(D2UnitStrc* pUnit);   // 0x00000001404A53C0
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790

static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

inline int SKILLS_GetSkillParamFive(unsigned char nDataSet, int nSkillId)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    return pSkillsTxtRecord->nScaleMin;
}

// 0x000000014055B0C0
int SKILLS_EventFunc26_ShareDamageWithOwner(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
    if (!pUnit || !pDamage)
    {
        return 0;
    }

    if (UNITS_GetUnitType(pUnit) != 1)
    {
        return 0;
    }

    if (pDamage->nAmount <= 0)
    {
        return 0;
    }

    D2UnitStrc* pOwner = AIGENERAL_GetAiOwner(pUnit);
    if (!pOwner)
    {
        return 0;
    }

    if (sub_000000014034C2C0(pOwner))
    {
        return 0;
    }

    int nLife = STATLIST_UnitGetStatValue(pOwner, 6, 0);
    if (nLife < 0x100)
    {
        return 0;
    }

#line 3029 "D2Game\\src\\Skills\\SkillNec.cpp"
    const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
    if (!pMonStatsTxtRecord)
    {
        return 0;
    }

    if (pMonStatsTxtRecord->nSkills[0] >= 0)
    {
        const int nDamage = DATATBLS_ApplyRatio(pDamage->nAmount, SKILLS_GetSkillParamFive(pGame->nDataSet, pMonStatsTxtRecord->nSkills[0]), 100);
        nLife -= nDamage;
        if (nLife < 0x100)
        {
            nLife = 0x100;
        }

        STATLIST_SetUnitStat(pOwner, 6, nLife, 0);
        pDamage->nAmount -= nDamage;
        pDamage->nAmount = pDamage->nAmount > 0 ? pDamage->nAmount : 0;
        return 1;
    }

    return 0;
}
