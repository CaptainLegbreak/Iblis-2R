import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
F('14049EFC0','AITHINK_Fn034_Andariel: sprays poison or claws in combat; out of it stalls, casts one of its two skills or closes in.',['TAMN','TANM','TMNA','TMAN','ATMN','TNAM'],'''
    if (pAiTickParam->bCombat)
    {
        if (pMonStatsTxt->nSkill[0] >= 0 && AI_RollPercentage(pUnit) < PARAM(0))
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            return;
        }
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(1))
    {
        IDLE(5);
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(2))
    {
        if (pMonStatsTxt->nSkill[0] >= 0 && AI_RollPercentage(pUnit) < PARAM(3))
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            return;
        }
        if (pMonStatsTxt->nSkill[1] >= 0)
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pTarget, 0, 0);
            return;
        }
    }
    AITACTICS_SetAiParam(pUnit, 7, 0, 0);
    AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
''')
F('14049FC90','AITHINK_Fn037_SkeletonBow: shoots back at once when it is hit; otherwise shoots, circles or stalls when it has a target in\nreach, and strolls about when it has none.',['TA','AT'],'''@DD@    @AS@
@MN@
    if (AIUTIL_IsGettingHit(pUnit))
    {
        if (D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &nDistance, nullptr))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);
            return;
        }
    }
    D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &nDistance, nullptr);
    if (pSeen && nDistance < 20)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);
            return;
        }
        if (AI_RollPercentage(pUnit) < 20)
        {
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
            return;
        }
        IDLE(PARAM(1));
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(2))
    {
        sub_000000014042D620(pGame, pUnit, pTarget, 2, PARAM(3), PARAM(4));
        return;
    }
    IDLE(20);
''',axes=dict(ORD=[LOC['T']+'    int nDistance = pAiTickParam->nTargetDistance;\n','    int nDistance = pAiTickParam->nTargetDistance;\n'+LOC['T']],DD=[''],AS=['D2_ASSERT(pUnit);'],MN=[LOC['M']+LOC['N'],LOC['N']+LOC['M']]))
F('1404A0090','AITHINK_Fn039_PinHead: attacks or casts in combat after a first blow, now and then stalling; out of combat it walks up or stalls.',['TAMKN'],'''
    if (pAiTickParam->bCombat)
    {
        if (pAiControl->dwAiParam[0] && AI_RollPercentage(pUnit) >= PARAM(0))
        {
            IDLE(PARAM(1));
            return;
        }
        pAiControl->dwAiParam[0] = 1;
        if (pMonStatsTxt->nSkill[0] >= 0 && AI_RollPercentage(pUnit) < PARAM(4))
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
        else if (pMonStatsTxt->nSkill[1] >= 0 && AI_RollPercentage(pUnit) < PARAM(5))
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pTarget, 0, 0);
        else
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    pAiControl->dwAiParam[0] = 0;
    if (AI_RollPercentage(pUnit) < PARAM(2))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    IDLE(PARAM(3));
''')
F('14049ED80','AITHINK_Fn033_HellMeteor: at its chance drops a meteor somewhere around itself, within its third AI parameter; otherwise waits.',['NMA','AMN','ANM'],'''
    if (pMonStatsTxt->nSkill[0] >= 0 && AI_RollPercentage(pUnit) < PARAM(0))
    {
        const int nX = CLIENTS_GetUnitX(pUnit) + (int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * PARAM(2)) - PARAM(2);
        const int nY = CLIENTS_GetUnitY(pUnit) + (int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 2 * PARAM(2)) - PARAM(2);
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], nullptr, nX, nY);
        return;
    }
    IDLE(PARAM(1));
''',extra='''__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return AI_RollSeed(pSeed) % nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
''')
