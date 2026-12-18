// Pet and damage terminology follows D2MOO (MIT); these layouts are D2R-specific.
// ApplyDamageRatio follows D2MOO's DATATBLS_ApplyRatio (MIT).
struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0[0x106];
    unsigned char nDataSet;
};

struct D2SkillsTxt
{
    unsigned char pad0[0x112];
    signed char nPetType;
    unsigned char pad113[0x7d];
    int dwPercentCalc;
    int dwPetLimitCalc;
};

struct D2DamageStrc
{
    unsigned char pad0[0x134];
    int nAmount;
    unsigned char pad138[0xc];
    int nEffectParam;
};

struct BloodOathHitContext
{
    int nAmount;
    int nRemaining;
    int nEffectParam;
    D2UnitStrc* pSource;
};

using BloodOathPetCallback = void (*)(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, BloodOathHitContext*);

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId); // 0x0000000140097790
int sub_00000001402B4420(int nDataSet); // 0x00000001402B4420
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
int sub_000000014034C2C0(D2UnitStrc* pUnit); // 0x000000014034C2C0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel); // 0x00000001403B5160
void sub_0000000140426980(D2GameStrc* pGame, D2UnitStrc* pSource, D2UnitStrc* pPlayer, int nAmount, const char* szSource); // 0x0000000140426980
int sub_00000001404FF0E0(D2UnitStrc* pPlayer, int nPetType, bool bArg); // 0x00000001404FF0E0
int sub_00000001404FF480(D2UnitStrc* pPlayer); // 0x00000001404FF480
void sub_00000001404FF990(D2GameStrc* pGame, D2UnitStrc* pPlayer, BloodOathPetCallback pCallback, BloodOathHitContext* pArg, bool bArg); // 0x00000001404FF990
void sub_00000001404FFA70(D2GameStrc* pGame, D2UnitStrc* pPlayer, BloodOathPetCallback pCallback, BloodOathHitContext* pArg, int nPetType, bool bArg); // 0x00000001404FFA70
void sub_0000000140520720_ApplyBloodOathHit(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pPet, BloodOathHitContext* pContext); // 0x0000000140520720

static __forceinline int ApplyDamageRatio(int nValue, int nMultiplier, int nDivisor)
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

static __forceinline const int& Min(const int& a, const int& b)
{
    return b < a ? b : a;
}

static __forceinline const int& Max(const int& a, const int& b)
{
    return a < b ? b : a;
}

// 0x000000014051F4D0
int sub_000000014051F4D0(D2GameStrc* pGame, int, D2UnitStrc* pPlayer, D2UnitStrc* pSource,
    D2DamageStrc* pDamage, int nSkillId, int nSkillLevel)
{
    if (!pPlayer || !pDamage || !pSource)
        return 0;
    if (UNITS_GetUnitType(pPlayer) != 0 || sub_000000014034C2C0(pPlayer) || pDamage->nAmount <= 0)
        return 0;

    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxt)
        return 0;

    const int nPetLimit = sub_00000001403B5160(pGame->nDataSet, pPlayer, pSkillsTxt->dwPetLimitCalc, nSkillId, nSkillLevel);
    if (nPetLimit <= 0)
        return 0;

    const int nPetType = pSkillsTxt->nPetType;
    const bool bSpecificPetType = nPetType > 0 && nPetType < sub_00000001402B4420(pGame->nDataSet);
    int nPets;
    if (bSpecificPetType)
        nPets = sub_00000001404FF0E0(pPlayer, nPetType, true);
    else
        nPets = sub_00000001404FF480(pPlayer);
    if (nPets <= 0)
        return 0;

    int nPercent = sub_00000001403B5160(pGame->nDataSet, pPlayer, pSkillsTxt->dwPercentCalc, nSkillId, nSkillLevel);
    if (nPercent <= 0)
        return 0;

    nPercent = Min(nPercent, 100);
    if (nPets > nPetLimit)
        nPets = nPetLimit;
    const int nRedirected = ApplyDamageRatio(pDamage->nAmount, nPercent, 100);
    pDamage->nAmount -= nRedirected;
    pDamage->nAmount = Max(0, pDamage->nAmount);
    sub_0000000140426980(pGame, pSource, pPlayer, nRedirected, "BLOODOATH");

    BloodOathHitContext tContext;
    tContext.nAmount = nRedirected / nPets;
    tContext.nRemaining = nPets;
    tContext.nEffectParam = pDamage->nEffectParam;
    tContext.pSource = pSource;

    if (bSpecificPetType)
        sub_00000001404FFA70(pGame, pPlayer, sub_0000000140520720_ApplyBloodOathHit, &tContext, nPetType, true);
    else
        sub_00000001404FF990(pGame, pPlayer, sub_0000000140520720_ApplyBloodOathHit, &tContext, false);
    return 1;
}
