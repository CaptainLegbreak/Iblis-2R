// Adapted from Iblis-Codex SKILLITEM_EventFunc15_OpenWounds and SKILLITEM_CalculateOpenWoundsHpRegen (1.14d,
// Source/D2Game/SKILLS/SkillItem.cpp) and D2MOO (MIT).
struct D2UnitStrc;
struct D2GameStrc;
struct D2DamageStrc;
struct D2StatListStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

// D2MOO's D2CurseStrc, named as the verified units name it (0x140524820): +0x1C and +0x20 carry the curse's stat id
// and value here.
struct StateListParams
{
    D2UnitStrc* pCaster;                             // +0x00
    D2UnitStrc* pTarget;                             // +0x08
    int nSkillId;                                    // +0x10
    int nSkillLevel;                                 // +0x14
    int nDuration;                                   // +0x18
    int nExpireFrame;                                // +0x1C
    int nFlags;                                      // +0x20
    int nState;                                      // +0x24
    void* pCallback;                                 // +0x28
};

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5C60
D2SeedStrc* sub_000000014034A1E0(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
bool sub_000000014038E870(D2UnitStrc* pUnit, unsigned int nFlag);   // 0x000000014038E870
D2StatListStrc* sub_0000000140433D20(StateListParams* pParams);   // 0x0000000140433D20

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

static __forceinline int SKILLITEM_CalculateOpenWoundsHpRegen(int nLevel, const int* pValues)
{
    if (nLevel <= 1 || !pValues)
    {
        return 0;
    }

    if (nLevel > 60)
    {
        return (pValues[4] * (nLevel - 60)) + 15 * (pValues[1] + pValues[2] + pValues[3]) + 14 * pValues[0];
    }

    if (nLevel > 45)
    {
        return (pValues[3] * (nLevel - 45)) + 15 * (pValues[1] + pValues[2]) + 14 * pValues[0];
    }

    if (nLevel > 30)
    {
        return 15 * pValues[1] + pValues[2] * (nLevel - 30) + 14 * pValues[0];
    }

    if (nLevel > 15)
    {
        return pValues[1] * (nLevel - 15) + 14 * pValues[0];
    }

    return pValues[0] * (nLevel - 1);
}

// 0x0000000140584170
int SKILLITEM_EventFunc15_OpenWounds(D2GameStrc* pGame, int nEvent, D2UnitStrc* pAttacker, D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId)
{
    if (!pAttacker || !pUnit)
    {
        return 0;
    }

    const int nChance = STATLIST_UnitGetItemStatOrSkillStatValue(pAttacker, (unsigned int)nSkillId >> 16, nSkillId);
    if (nChance <= 0)
    {
        return 0;
    }

    if ((int)(SEED_RollRandomNumber(sub_000000014034A1E0(pAttacker)) % 100) >= nChance)
    {
        return 0;
    }

    int nLevel = STATLIST_UnitGetStatValue(pAttacker, 12, 0);
    nLevel = nLevel > 1 ? nLevel : 1;

    const int nValues[] = { 9, 18, 27, 36, 45 };
    int nHpRegen = SKILLITEM_CalculateOpenWoundsHpRegen(nLevel, nValues) + 40;
    if (UNITS_GetUnitType(pUnit) == 0)
    {
        nHpRegen /= 4;
        if (nEvent == 6)
        {
            nHpRegen /= 2;
        }
    }
    else if (UNITS_GetUnitType(pUnit) == 1 && sub_000000014038E870(pUnit, 0x0C))
    {
        nHpRegen /= 2;
    }

    StateListParams tCurse = {};
    tCurse.pCaster = pAttacker;
    tCurse.pTarget = pUnit;
    tCurse.nSkillId = 0;
    tCurse.nSkillLevel = 1;
    tCurse.nDuration = 200;
    tCurse.nExpireFrame = 74;
    tCurse.nFlags = -nHpRegen;
    tCurse.nState = 62;
    sub_0000000140433D20(&tCurse);
    return 1;
}
