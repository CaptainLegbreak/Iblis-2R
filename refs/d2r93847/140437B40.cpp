// Redemption: consumes a corpse for life and mana. From Iblis-Codex's SKILLS_ApplyRedemptionEffect (SkillPal.cpp);
// D2R evaluates the skill calcs through 0x1403B5160 (data set first) and clears the corpse flags through setters.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x000[0x190];
    int dwCalc[3];                                   // +0x190
};

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
int sub_000000014033A5C0(D2UnitStrc* pCorpse);   // 0x000000014033A5C0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
D2SeedStrc* sub_000000014034A1E0(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int sub_00000001402F4D20(D2UnitStrc* pUnit);   // 0x00000001402F4D20
int sub_00000001402F4E20(D2UnitStrc* pUnit);   // 0x00000001402F4E20
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void sub_000000014034DB10(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DB10
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nValue = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nValue);
    pSeed->nHighSeed = static_cast<unsigned int>(nValue >> 32);
    return static_cast<unsigned int>(nValue);
}

static __forceinline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// 0x0000000140560D90
int SKILLS_ApplyRedemptionEffect(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pCorpse, int nSkillId, int nSkillLevel, int bSkipChanceRoll)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord || !pCorpse || !sub_000000014033A5C0(pCorpse))
    {
        return 0;
    }

    if (!bSkipChanceRoll)
    {
        const int nChance = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
        if (static_cast<int>(SEED_RollRandomNumber(sub_000000014034A1E0(pUnit)) % 100) >= nChance)
        {
            return 0;
        }
    }

    const int nLifeBonus = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel) << 8;
    const int nMaxLife = sub_00000001402F4D20(pUnit);
    const int nNewHp = nLifeBonus + STATLIST_UnitGetStatValue(pUnit, 6, 0);
    STATLIST_SetUnitStat(pUnit, 6, nMaxLife < nNewHp ? nMaxLife : nNewHp, 0);

    const int nManaBonus = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel) << 8;
    const int nMaxMana = sub_00000001402F4E20(pUnit);
    const int nNewMana = nManaBonus + STATLIST_UnitGetStatValue(pUnit, 8, 0);
    STATLIST_SetUnitStat(pUnit, 8, nMaxMana < nNewMana ? nMaxMana : nNewMana, 0);

    STATES_ToggleState(pCorpse, 99, 1);
    sub_000000014034DB10(pCorpse, 0);
    sub_000000014034EE20(pCorpse, 0);
    return 1;
}
