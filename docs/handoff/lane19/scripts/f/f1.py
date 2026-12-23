import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
FN('1404A0740','AITHINK_Fn044_Duriel: gives itself its fourth skill, then in combat casts, or attacks in one of two modes; out of\ncombat it charges or walks up to its target.',['CTAMN','TCAMN'],'''
    if (pMonStatsTxt->nSkill[3] >= 0 && !UNITS_GetRightSkill(pUnit))
    {
        sub_00000001403B5790(pUnit, pMonStatsTxt->nSkill[3], PARAM(0), 1);
        sub_00000001403B3D90(pUnit, 0, pMonStatsTxt->nSkill[3], 0xFFFFFFFF);
    }
    if (bCombat)
    {
        if (pMonStatsTxt->nSkill[2] >= 0 && AI_RollPercentage(pUnit) < PARAM(1))
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[2], pMonStatsTxt->nSkill[2], pTarget, 0, 0);
        else if (pMonStatsTxt->nSkill[1] >= 0 && AI_RollPercentage(pUnit) < PARAM(2))
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pTarget, 0, 0);
        else if (AI_RollPercentage(pUnit) < PARAM(3))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        else
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    if (pMonStatsTxt->nSkill[0] >= 0 && AI_RollPercentage(pUnit) < PARAM(4))
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
    else
    {
        AITACTICS_SetAiParam(pUnit, 13, 0, 0);
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
    }
''',extra='''void sub_00000001403B5790(D2UnitStrc* pUnit, int nSkillId, int nLevel, int bFlag);   // 0x00000001403B5790
void sub_00000001403B3D90(D2UnitStrc* pUnit, int bLeftSkill, int nSkillId, unsigned int nOwnerId);   // 0x00000001403B3D90
inline void* UNITS_GetRightSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pRightSkill;
}
''')
