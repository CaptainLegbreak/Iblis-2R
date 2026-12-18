// 0x000000014045A990  Source/D2Game/Missiles/MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvDo29_RecyclerDelay (1.14d, Source/D2Game/MISSILES/MissMode.cpp) and D2MOO
// (MIT): when the missile reaches dwParam[0] frames it heals its owner by dwCalc[0] percent of max life; D2R adds
// dwCalc[1] percent of max mana. Then the missile collides as usual.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x58];
    short wProgOverlay;                              // +0x58
    char _unk0x5A[0x2];
    int dwParam[5];                                  // +0x5C
};

struct D2SkillsTxt
{
    char _unk0x000[0x190];
    unsigned int dwCalc[2];                          // +0x190
};

const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned int nDataSet, int nId);   // 0x0000000140166040
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int sub_000000014034C2C0(D2UnitStrc* pUnit);   // 0x000000014034C2C0
int MISSILE_GetFramesElapsed(const D2UnitStrc* pMissile);   // 0x00000001403BB0F0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4D20
int sub_00000001402F4E20(D2UnitStrc* pUnit);   // 0x00000001402F4E20
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
int sub_0000000140214160(unsigned char nTableSet);   // 0x0000000140214160
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nLayer);   // 0x0000000140349020
int sub_0000000140463100(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x0000000140463100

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

// 0x000000014045A990
int MISSMODE_SrvDo29_RecyclerDelay(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
#line 2708 "D2Game\\src\\Missiles\\MissMode.cpp"
    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord)
    {
        return 2;
    }

    const int nSkillId = sub_00000001403BC450(pMissile);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 2;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner || sub_000000014034C2C0(pOwner))
    {
        return sub_0000000140463100(pGame, pMissile);
    }

    const int nLevel = sub_00000001403BB470(pMissile);
    if (MISSILE_GetFramesElapsed(pMissile) == pMissilesTxtRecord->dwParam[0])
    {
        const int nLifePercent = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwCalc[0], nSkillId, nLevel);
        if (nLifePercent > 0)
        {
            int nHitpoints = STATLIST_UnitGetStatValue(pOwner, 6, 0) >> 8;
            const int nMaxHp = STATLIST_GetMaxLifeFromUnit(pOwner) >> 8;
            if (nHitpoints < nMaxHp)
            {
                nHitpoints += DATATBLS_ApplyRatio(nMaxHp, nLifePercent, 100);
                STATLIST_SetUnitStat(pOwner, 6, (nHitpoints < nMaxHp ? nHitpoints : nMaxHp) << 8, 0);
                if (pMissilesTxtRecord->wProgOverlay > 0 && pMissilesTxtRecord->wProgOverlay < sub_0000000140214160(pGame->nDataSet))
                {
                    UNITS_SetOverlay(pOwner, pMissilesTxtRecord->wProgOverlay, 0);
                }
            }
        }

        const int nManaPercent = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwCalc[1], nSkillId, nLevel);
        if (nManaPercent > 0)
        {
            int nMana = STATLIST_UnitGetStatValue(pOwner, 8, 0) >> 8;
            const int nMaxMana = sub_00000001402F4E20(pOwner) >> 8;
            if (nMana < nMaxMana)
            {
                nMana += DATATBLS_ApplyRatio(nMaxMana, nManaPercent, 100);
                STATLIST_SetUnitStat(pOwner, 8, (nMana < nMaxMana ? nMana : nMaxMana) << 8, 0);
                if (pMissilesTxtRecord->wProgOverlay > 0 && pMissilesTxtRecord->wProgOverlay < sub_0000000140214160(pGame->nDataSet))
                {
                    UNITS_SetOverlay(pOwner, pMissilesTxtRecord->wProgOverlay, 0);
                }
            }
        }
    }

    return sub_0000000140463100(pGame, pMissile);
}
