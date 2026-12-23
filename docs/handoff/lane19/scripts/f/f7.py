import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
F('1404974D0','AITHINK_Fn014_QuillRat: shoots when a neighbour calls or something hits it, bites in combat, and keeps its distance.',['DCTAMN','DCTANM','CDTAMN'],'''@MN@
    if (AiCommand* pCommand = AIGENERAL_GetCurrentAiCommandFromUnit(pUnit))
    {
        if (sub_00000001403772D0(pGame, pCommand->nTargetType, pCommand->y))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            sub_0000000140339930(pGame, pUnit);
            return;
        }
        sub_0000000140339930(pGame, pUnit);
    }
    if (bCombat)
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    if (AIUTIL_IsGettingHit(pUnit))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        return;
    }
    if (nDistance < PARAM(0))
    {
        if (AI_RollPercentage(pUnit) < PARAM(1))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            return;
        }
        if (sub_000000014042CD00(pGame, pUnit, pTarget, (unsigned char)PARAM(3), 1))
            return;
        if (nDistance < 4)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            return;
        }
    }
    AITACTICS_WalkCloseToUnit(pGame, pUnit, @WD@);
''',extra='''int sub_000000014042CD00(void* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nMaxDistance, int bDeleteEvent);   // 0x000000014042CD00
inline AiCommand* AIGENERAL_GetCurrentAiCommandFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData || !pUnit->pMonsterData->pAiControl)
        return nullptr;
    return pUnit->pMonsterData->pAiControl->pCommands;
}
''',axes=dict(MN=[''],WD=['(unsigned char)(PARAM(3) < 3 ? 3 : PARAM(3))'.replace('PARAM(3)','pMonStatsTxt->wAiParam[3][nDifficulty]'),'(pMonStatsTxt->wAiParam[3][nDifficulty] < 3 ? 3 : (unsigned char)pMonStatsTxt->wAiParam[3][nDifficulty])']))
F('140498F90','AITHINK_Fn017_SandLeaper: leaps at a near target, claws in combat, and closes in or circles out of it.',['DCTAMN','DCTANM','CDTAMN','DTCAMN','TDCAMN','TCDAMN','DCTMNA'],'''
    if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < 5 && AI_RollPercentage(pUnit) < PARAM(0) && sub_0000000140493780(pGame, pUnit, pMonStatsTxt->nSkill[0], pTarget, 0, 0))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
        return;
    }
    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(1))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            return;
        }
        IDLE(10);
        return;
    }
    if (nDistance > 10)
    {
        AITACTICS_SetAiParam(pUnit, 0, 75, 0);
        sub_000000014042D400(pGame, pUnit, pTarget, 5, 0);
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(2))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(3))
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
        return;
    }
    IDLE(10);
''',extra='''void sub_000000014042D400(void* pGame, void* pSource, D2UnitStrc* pUnit, unsigned char nFlag, unsigned short nArg5);   // 0x000000014042D400
''')
F('140499AC0','AITHINK_Fn020: walks to its target when it is hit or near, attacks in one of two modes in combat, and strolls or stalls when the target is far.',['TDCAM','TDCAMN','DTCAMN','TCDAMN'],'''    if (AIUTIL_IsGettingHit(pUnit) && !bCombat)
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
@MN@    if (nDistance > PARAM(0))
    {
        if (AI_RollPercentage(pUnit) < PARAM(1))
            AITACTICS_WalkCloseToUnit(pGame, pUnit, 3);
        else
            IDLE(PARAM(4));
        return;
    }
    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(2))
        {
            if (AI_RollPercentage(pUnit) < PARAM(3))
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            else
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            return;
        }
        IDLE(PARAM(4));
    }
    AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
''',axes=dict(MN=['',LOC['N']]))
