// Adapted from Iblis-Codex SKILLS_SrvSt63_Corpse_VineCycler (1.14d, Source/D2Game/Skills/SkillDruid.cpp) and D2MOO
// (MIT).
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    unsigned char pad0044[0x54];
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId); // 0x0000000140097790
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void UNITROOM_RefreshUnit(D2UnitStrc* pUnit);   // 0x000000014038EBF0
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit); // 0x000000014048FE20
D2UnitStrc* sub_00000001404A53C0(D2UnitStrc* pMonster); // 0x00000001404A53C0
D2UnitStrc* sub_00000001405371A0(D2GameStrc* pGame, D2MissileStrc* pParams); // 0x00000001405371A0
void sub_00000001405396D0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nSkillId, short nArg4, int nArg5, int nArg6, bool bArg7);   // 0x00000001405396D0

// 0x0000000140587B50
int SKILLS_SrvSt63_Corpse_VineCycler(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    if (UNITS_GetUnitType(pUnit) != 1)
    {
        return 0;
    }

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = pSkillsTxtRecord->wSrvMissileA;
    if (nMissileId <= 0 || nMissileId >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    D2UnitStrc* pOwner = sub_00000001404A53C0(pUnit);
    if (!pOwner)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget || STATES_CheckState(pTarget, 118))
    {
        return 0;
    }

    STATES_ToggleState(pTarget, 118, 1);
    UNITROOM_RefreshUnit(pTarget);

    D2MissileStrc tMissileParams{};
    tMissileParams.pOwner = pOwner;
    tMissileParams.pOrigin = pTarget;
    tMissileParams.nMissile = nMissileId;
    tMissileParams.nSkill = nSkillId;
    tMissileParams.nSkillLevel = nSkillLevel;
    sub_00000001405371A0(pGame, &tMissileParams);
    sub_00000001405396D0(pUnit, pTarget, nSkillId, 1, 0, 0, false);
    return 1;
}
