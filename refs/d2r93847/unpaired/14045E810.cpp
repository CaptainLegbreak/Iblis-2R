// 0x000000014045E810  D2Game\src\Missiles\MissMode.cpp
// Adapted from Iblis-Codex MISSMODE_SrvHit17_Howl (1.14d 0x005AAFB0). D2R evaluates the terror range and duration
// from the skill's calc columns (+0x194, +0x198) for the terror helper (0x140597030); SKILLDESC_GetSkillParamTwo is
// inlined.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x000[0xA2];
    short wAuraTargetState;                          // +0xA2
    char _unk0x0A4[0x194 - 0xA4];
    int dwCalc194;                                   // +0x194
    int dwCalc198;                                   // +0x198
    char _unk0x19C[0x1BC - 0x19C];
    int dwParam2;                                    // +0x1BC
};

int sub_00000001403BC450(D2UnitStrc* pMissile);   // 0x00000001403BC450
int sub_00000001403BB470(D2UnitStrc* pMissile);   // 0x00000001403BB470
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140490300
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_0000000140597030(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pTarget, int nSkillId, int nRange, int nDuration);   // 0x0000000140597030

static __forceinline int SKILLDESC_GetSkillParamTwo(unsigned char nDataSet, int nSkillId)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    return pSkillsTxtRecord->dwParam2;
}

// 0x000000014045E810
int sub_000000014045E810(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    const int nSkillId = sub_00000001403BC450(pMissile);
    const int nSkillLevel = sub_00000001403BB470(pMissile);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 1;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return 1;
    }

    if (pTarget && UNITS_GetUnitType(pTarget) == 1)
    {
        if (pSkillsTxtRecord->wAuraTargetState < 0 || pSkillsTxtRecord->wAuraTargetState >= sub_00000001402141A0(pGame->nDataSet))
        {
            return 1;
        }

        if (!STATES_CheckState(pTarget, pSkillsTxtRecord->wAuraTargetState))
        {
            const int nMaxLevel = SKILLDESC_GetSkillParamTwo(pGame->nDataSet, nSkillId) + STATLIST_UnitGetStatValue(pOwner, 12, 0) + nSkillLevel;
            if (nMaxLevel > STATLIST_UnitGetStatValue(pTarget, 12, 0))
            {
                const int nRange = sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwCalc194, nSkillId, nSkillLevel);
                sub_0000000140597030(pGame, pOwner, pTarget, nSkillId, nRange, sub_00000001403B5160(pGame->nDataSet, pOwner, pSkillsTxtRecord->dwCalc198, nSkillId, nSkillLevel));
            }
        }
    }

    return 0;
}
