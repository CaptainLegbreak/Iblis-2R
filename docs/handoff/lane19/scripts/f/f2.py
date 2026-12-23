import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
F('140494E60','AITHINK_Fn002_Skeleton: in combat attacks in one of two modes at its chance or stalls; out of combat walks to its target\nat its chance or stalls.',['TAMN','TAMNC'],'''
    if (pAiTickParam->bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(2))
        {
            if (AI_RollPercentage(pUnit) < PARAM(3))
            {
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                return;
            }
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            return;
        }
        IDLE(PARAM(1));
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(0))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    IDLE(PARAM(1));
''')
F('140495020','AITHINK_Fn003_Zombie: attacks in combat; otherwise it runs at a target that is near, that hits it or that it meets in the\nburial grounds, and wanders when there is none of these.',['DTACMN','DTAMN','DATMN','DTAMNC'],'''
    if (pAiTickParam->bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(3))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        return;
    }
    const int nParam1 = PARAM(1);
    const int nParam0 = PARAM(0);
    if (AIUTIL_IsGettingHit(pUnit))
        goto lApproach;
    if (nDistance < nParam1 && AI_RollPercentage(pUnit) < nParam0)
        goto lApproach;
    if (DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit)) == 17)
    {
lApproach:
        AITACTICS_SetAiParam(pUnit, 0, 100, 0);
        AITACTICS_RunToTargetUnit(pGame, pUnit, pTarget);
        return;
    }
    AITACTICS_WalkCloseToUnit(pGame, pUnit, 3);
''',extra='''struct Level_140495020
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomEx_140495020
{
    char unk0x00[0x90];
    Level_140495020* pLevel;                // 0x90
};
struct Room_140495020
{
    char unk0x00[0x18];
    RoomEx_140495020* pRoomEx;              // 0x18
};
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    return pRoom ? ((Room_140495020*)pRoom)->pRoomEx->pLevel->nLevelId : 0;
}
''')
F('140495230','AITHINK_Fn004_Bighead: attacks when near or when it can shoot, walks up to its target while it is healthy, and keeps its\ndistance when it is not.',['DCT','DTC'],'''
    int nTargetDistance = nDistance;
    int bInMeleeRange;
    @AM@
    if (!bCombat && AIUTIL_IsGettingHit(pUnit))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        return;
    }
    if (sub_0000000140281450(pUnit) >= PARAM(0))
    {
        if (bCombat)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        if (nDistance < 15 && sub_0000000140415470(pGame, pUnit, &nTargetDistance, &bInMeleeRange) && AI_RollPercentage(pUnit) < PARAM(2))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            return;
        }
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    if (nDistance < 3)
    {
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        if (!AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 5, 1))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        return;
    }
    if (nDistance > 15)
    {
        AITACTICS_WalkToTargetUnitWithSteps(pGame, pUnit, pTarget, 6);
        return;
    }
    if (sub_0000000140415470(pGame, pUnit, &nTargetDistance, &bInMeleeRange) && AI_RollPercentage(pUnit) < PARAM(3))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        return;
    }
    if (AI_RollPercentage(pUnit) >= PARAM(1))
        IDLE(10);
    else
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
''',axes=dict(AM=['D2_ASSERT(pUnit);\n    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;\n    const @UC@ nDifficulty = pAiTickParam->nDifficulty;','D2_ASSERT(pUnit);\n    const @UC@ nDifficulty = pAiTickParam->nDifficulty;\n    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;'],UC=['unsigned char','unsigned long long']))
F('140495580','AITHINK_Fn005_BloodHawk: swoops at its target, attacks and flies off again.',['DCTAMNK','DTCAMNK'],'''
    if (pAiControl->dwAiParam[0] == 1 && bCombat)
    {
        pAiControl->dwAiParam[0] = 0;
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    pAiControl->dwAiParam[0] = 0;
    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(2))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        AITACTICS_SetAiParam(pUnit, 0, PARAM(3), 0);
        if (!AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 4, 1))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(0))
    {
        AITACTICS_SetAiParam(pUnit, 0, PARAM(4), nDistance);
        pAiControl->dwAiParam[0] = 1;
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    if (nDistance > 3)
    {
        if (AI_RollPercentage(pUnit) < PARAM(1))
        {
            AITACTICS_SetAiParam(pUnit, 0, -50, 0);
            AITACTICS_WalkCloseToUnit(pGame, pUnit, 4);
        }
        else
        {
            AITACTICS_SetAiParam(pUnit, 0, 0, 0);
            AITACTICS_WalkCloseToUnit(pGame, pUnit, 3);
        }
        return;
    }
    AITACTICS_SetAiParam(pUnit, 0, PARAM(3), 0);
    if (!AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 4, 1))
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
''',limit=600)
