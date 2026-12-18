// SKILLDESC_GetElementalDamage: adds the unit's elemental and poison damage to a skill description's range.
// Body from Iblis-Codex's SKILLDESC_GetElementalDamage (1.14d 0x004E89A0, Source/D2Client/UI/SkillDesc.cpp); D2R
// clamps each element's range, takes an unused fifth argument and returns nothing.
struct D2UnitStrc;
struct D2SkillStrc;

struct D2SkillsTxt
{
    char _unk0x00[0x24];
    unsigned char nFlags[4];                         // +0x24
};

struct D2ElemDamageStatStrc
{
    int nMinStat;                                    // +0x00
    int nMaxStat;                                    // +0x04
    int nMasteryStat;                                // +0x08
};

extern const D2ElemDamageStatStrc gaElemDamageStats[4];   // 0x0000000141CEF730
extern const int gaElemDamageColors[4];   // 0x0000000141CEF760
extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
const D2SkillsTxt* SKILLS_GetSkillsTxtFromSkill(const D2SkillStrc* pSkill);   // 0x000000014033CBC0
void sub_000000014028F6E0(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor);   // 0x000000014028F6E0
int STATES_CheckStateMaskDamBlueOnUnit(D2UnitStrc* pUnit);   // 0x0000000140336030
int STATES_CheckStateMaskDamRedOnUnit(D2UnitStrc* pUnit);   // 0x0000000140336060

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

template<class T> inline const T& Max(const T& a, const T& b)
{
    return (a < b) ? b : a;
}

// 0x000000014028D5F0
void SKILLDESC_GetElementalDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nUnused, D2SkillStrc* pSkill)
{
    for (int i = 0; i < 4; ++i)
    {
        int nMin = STATLIST_UnitGetStatValue(pUnit, gaElemDamageStats[i].nMinStat, 0);
        int nMax = STATLIST_UnitGetStatValue(pUnit, gaElemDamageStats[i].nMaxStat, 0);
        if (gaElemDamageStats[i].nMasteryStat != -1)
        {
            const int nMastery = STATLIST_UnitGetStatValue(pUnit, gaElemDamageStats[i].nMasteryStat, 0);
            if (nMastery)
            {
                nMin += DATATBLS_ApplyRatio(nMin, nMastery, 100);
                nMax += DATATBLS_ApplyRatio(nMax, nMastery, 100);
            }
        }

        nMin = nMin < nMax ? nMin : nMax;
        nMax = nMin > nMax ? nMin : nMax;
        *pMinDamage += nMin;
        *pMaxDamage += nMax;
        if (nMin || nMax)
        {
            *pColor = gaElemDamageColors[i];
        }
    }

    int nPoisonMin = STATLIST_UnitGetStatValue(pUnit, 57, 0);
    int nPoisonMax = STATLIST_UnitGetStatValue(pUnit, 58, 0);
    if (nPoisonMax)
    {
        const int nMastery = STATLIST_UnitGetStatValue(pUnit, 332, 0);
        if (nMastery)
        {
            nPoisonMin += DATATBLS_ApplyRatio(nPoisonMin, nMastery, 100);
            nPoisonMax += DATATBLS_ApplyRatio(nPoisonMax, nMastery, 100);
        }

        int nLength = STATLIST_UnitGetStatValue(pUnit, 101, 0);
        if (nLength <= 0)
        {
            const int nCount = STATLIST_UnitGetStatValue(pUnit, 326, 0);
            nLength = STATLIST_UnitGetStatValue(pUnit, 59, 0) / Max(1, nCount);
        }

        *pColor = 2;
        *pMinDamage += nLength * nPoisonMin >> 8;
        *pMaxDamage += nLength * nPoisonMax >> 8;
    }

    if (*pMaxDamage > 0)
    {
        *pMinDamage = Max(*pMinDamage, 1);
        *pMaxDamage = (*pMinDamage + 1 > *pMaxDamage) ? *pMinDamage + 1 : *pMaxDamage;
    }

    if (pSkill)
    {
        const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtFromSkill(pSkill);
        if (pSkillsTxt && (pSkillsTxt->nFlags[3 >> 3] & gdwBitMasks[3 & 7]))
        {
            sub_000000014028F6E0(pUnit, pMinDamage, pMaxDamage, pColor);
        }
    }

    if (STATES_CheckStateMaskDamBlueOnUnit(pUnit))
    {
        *pColor = 3;
    }

    if (STATES_CheckStateMaskDamRedOnUnit(pUnit))
    {
        *pColor = 1;
    }
}
