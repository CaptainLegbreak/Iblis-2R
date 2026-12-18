// 0x0000000140460BC0  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvHit43_HealingVortex (1.14d 0x005AC350). D2R gets the missile's seed through
// an accessor; the damage getters take the data set first.
struct D2UnitStrc;
struct D2SeedStrc;
struct D2SkillsTxt;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x000[0x58];
    short wProgOverlay;                              // +0x58
    char _unk0x05A[0x1AE - 0x5A];
    unsigned char nCollideKill;                      // +0x1AE
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_00000001403385B0(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bDoubled);   // 0x00000001403385B0
int sub_0000000140338160(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bDoubled);   // 0x0000000140338160
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_00000001402F4D20(D2UnitStrc* pUnit);   // 0x00000001402F4D20
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nLayer);   // 0x0000000140349020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10

// 0x0000000140460BC0
int sub_0000000140460BC0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pUnit)
{
#line 5436 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || !pUnit)
    {
        return 1;
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    const int nSkillLevel = sub_00000001403BB470(pMissile);
    if (!SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId))
    {
        return 1;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    const int nMin = sub_00000001403385B0(pGame->nDataSet, pOwner, nSkillId, nSkillLevel, 1);
    pOwner = SUNIT_GetOwner(pGame, pMissile);
    const int nMax = sub_0000000140338160(pGame->nDataSet, pOwner, nSkillId, nSkillLevel, 1);
    const int nHeal = SEED_RollLimitedRandomNumber(UNITS_GetSeed(pMissile), nMax - nMin) + nMin;

    int nHitpoints = STATLIST_UnitGetStatValue(pUnit, 6, 0);
    const int nMaxHitpoints = sub_00000001402F4D20(pUnit);
    if (nHitpoints != nMaxHitpoints && pMissilesTxtRecord->wProgOverlay > 0)
    {
        UNITS_SetOverlay(pUnit, pMissilesTxtRecord->wProgOverlay, 0);
    }

    nHitpoints += nHeal;
    STATLIST_SetUnitStat(pUnit, 6, nHitpoints < nMaxHitpoints ? nHitpoints : nMaxHitpoints, 0);
    if (!pMissilesTxtRecord->nCollideKill)
    {
        return 0;
    }

    return 1;
}
