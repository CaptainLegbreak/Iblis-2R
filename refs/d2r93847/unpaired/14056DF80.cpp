// 0x000000014056DF80  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo036_ClawsOfThunder_ProgressiveFn2 (1.14d 0x005D4DB0, SkillAss.cpp). D2R
// passes the caster's cast id to the missile-ring helper (0x140435980), before the velocity.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    int dwCalc;                                      // +0x190
};

D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140571700
int sub_00000001403C4860(unsigned char nDataFlag, int nMissileId, int nSkillLevel);   // 0x00000001403C4860
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int GetUnitCastId(D2UnitStrc* pMissile);   // 0x000000014034B6C0
void sub_0000000140435980(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMissileId, int nSkillId, int nSkillLevel, int nCastId, int nVelocity);   // 0x0000000140435980

// 0x000000014056DF80
int sub_000000014056DF80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    if (nSkillLevel <= 0)
    {
        return 0;
    }

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = sub_0000000140571700(pUnit, nSkillId);
    if (nMissileId <= 0)
    {
        return 0;
    }

    int nVelocity = sub_00000001403C4860(pGame->nDataSet, nMissileId, nSkillLevel);
    nVelocity += sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc, nSkillId, nSkillLevel);
    sub_0000000140435980(pGame, pUnit, pTarget, nMissileId, nSkillId, nSkillLevel, GetUnitCastId(pUnit), nVelocity);
    return 1;
}
