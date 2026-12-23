import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
F('1404AF4E0','AITHINK_Fn124_FrozenHorror: breathes on a target within its skill level, and otherwise attacks in combat and walks up out of it.',['DCTAMN','DCTAMn'.replace('n','N'),'DCTANM','DCTAmN','dCTAMN'],'''
    int nSkillLevel = 0;
    if (pMonStatsTxt->nSkill[0] >= 0)
    {
        D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromSkillId(pUnit, pMonStatsTxt->nSkill[0]);
        if (pSkill)
            nSkillLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
    }
    if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < (nSkillLevel < 0 ? 0 : nSkillLevel) && AI_RollPercentage(pUnit) < PARAM(2) && !STATES_CheckState(pUnit, 12))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
        return;
    }
    if (STATES_CheckState(pUnit, 12))
        sub_000000014029D1C0(pUnit, 12, 0);
    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        IDLE(PARAM(3));
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(1))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    IDLE(PARAM(3));
''',extra='void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0\n',PRE=(H_STATE,H_SKILL),limit=1200)
for va,c,p,q in (('1404976B0','AITHINK_Fn012_019_Goatman_Swarm: attacks in combat and walks to its target out of it, each at its chance, or stalls.','AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);',(2,1,0,1)),
  ('140496850','AITHINK_Fn009_Wraith: attacks in combat and flits about its target out of it, each at its chance, or stalls.','sub_000000014042D620(pGame, pUnit, pTarget, 2, 12, 0);',(2,1,0,1)),
  ('1404A8270','AITHINK_Fn072_DoomKnight: attacks in combat and marches up to its target out of it, each at its chance, or stalls.','AITACTICS_SetAiParam(pUnit, 13, 0, 0);\n        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);',(0,1,2,3))):
    F(va,c,['TAMN','TAMNC','TANM'],'''
    if (pAiTickParam->bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(%d))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        IDLE(PARAM(%d));
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(%d))
    {
        %s
        return;
    }
    IDLE(PARAM(%d));
'''%(q[0],q[1],q[2],p,q[3]))
F('1404AF8D0','AITHINK_Fn125_BloodLord: in combat strikes with its first skill or its weapon, out of it walks up, each at its chance, or stalls.',['TAMN','TANM'],'''
    if (pAiTickParam->bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
        {
            if (AI_RollPercentage(pUnit) < PARAM(2))
            {
                AITACTICS_UseSkill(pGame, pUnit, 5, pMonStatsTxt->nSkill[0], pTarget, 0, 0);
                return;
            }
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        IDLE(PARAM(3));
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(1))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    IDLE(PARAM(3));
''')
