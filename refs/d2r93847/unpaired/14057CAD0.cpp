// 0x000000014057CAD0  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo092_QuickStrike (1.14d 0x005CBF90, SkillMonst.cpp). D2R gets the mode
// missile only for monsters, passes the cast id to the missile helper, and counts the missiles through 0x1401B89A0.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x68];
    short wSrvMissileA;                              // +0x68
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0
void sub_000000014044BF50(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender);   // 0x000000014044BF50
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int sub_00000001403AE930(D2UnitStrc* pMonster, int nMode);   // 0x00000001403AE930
int sub_00000001401B89A0_GetMissilesTxtCount(unsigned char nDataSet);   // 0x00000001401B89A0
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
D2UnitStrc* sub_00000001404333F0(D2GameStrc* pGame, int nMissileId, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nCastId, int nX, int nY, int nOffsetX, int nOffsetY, int a11);   // 0x00000001404333F0

// 0x000000014057CAD0
int sub_000000014057CAD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    sub_000000014044BF50(pGame, pUnit, pTarget);

    int nMissileId = pSkillsTxtRecord->wSrvMissileA;
    if (nMissileId < 0)
    {
        if (UNITS_GetUnitType(pUnit) != 1)
        {
            return 0;
        }

        nMissileId = sub_00000001403AE930(pUnit, 1);
        if (nMissileId < 0)
        {
            return 0;
        }
    }

    if (nMissileId >= sub_00000001401B89A0_GetMissilesTxtCount(pGame->nDataSet))
    {
        return 0;
    }

    sub_00000001404333F0(pGame, nMissileId, pUnit, nSkillId, nSkillLevel, GetUnitCastId(pUnit), 0, 0, 0, 0, 1);
    return 1;
}
