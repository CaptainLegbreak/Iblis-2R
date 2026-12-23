import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
import aip
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
Q['mon']=Q['mon'].replace('    char unk0x00[0x90];\n    short wAiParam','    char unk0x00[0x68];\n    short nVelocity;                        // 0x68\n    short nRun;                             // 0x6A\n    char unk0x6C[0x90 - 0x6C];\n    short wAiParam').replace('''    struct AiCommand* pCommands;            // 0x50
''','''    struct AiCommand* pCommands;            // 0x50
    char unk0x58[0x60 - 0x58];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
''')
VEL='''inline int MONSTERS_GetRunVelocity(D2MonStatsTxt* pMonStatsTxt)
{
@VL@}
'''
VL=['''    int nVelocity = 0;
    if (pMonStatsTxt->nVelocity > 0)
    {
        const int nExcess = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity - 100;
        nVelocity = nExcess > 0 ? nExcess : 0;
        if (nVelocity >= 120)
            nVelocity = 120;
    }
    return nVelocity;
''','''    if (pMonStatsTxt->nVelocity <= 0)
        return 0;
    const int nExcess = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity - 100;
    const int nVelocity = nExcess > 0 ? nExcess : 0;
    return nVelocity < 120 ? nVelocity : 120;
''','''    int nVelocity = 0;
    if (pMonStatsTxt->nVelocity > 0)
    {
        const int nExcess = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity - 100;
        const int nPositive = nExcess > 0 ? nExcess : 0;
        nVelocity = nPositive < 120 ? nPositive : 120;
    }
    return nVelocity;
''','''    int nVelocity = 0;
    if (pMonStatsTxt->nVelocity > 0)
    {
        const int nExcess = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity - 100;
        const int nPositive = nExcess > 0 ? nExcess : 0;
        nVelocity = 120;
        if (nPositive < 120)
            nVelocity = nPositive;
    }
    return nVelocity;
''','''    int nVelocity = 0;
    if (pMonStatsTxt->nVelocity > 0)
    {
        const int nExcess = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity - 100;
        nVelocity = nExcess > 0 ? nExcess : 0;
        nVelocity = nVelocity >= 120 ? 120 : nVelocity;
    }
    return nVelocity;
''']
MIN='''inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}
'''
F('1404A7310','AITHINK_Fn070_FingerMage: hits or drains its target, backs off when it is hurt, and stalls once its curse holds.',['DCTAMKN','DCTANKM','DCTANMK','DCTAMNK'],'''
    const int nLifePercentage = sub_0000000140281450(pUnit);
    @VV@
@ST2@
    if (AIUTIL_IsGettingHit(pUnit))
    {
        @ST3@
        if (bCombat)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < PARAM(4))
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            return;
        }
    }
@ST1@
    {
        ++pAiControl->dwAiParam[1];
        if (nLifePercentage > PARAM(2) || AI_RollPercentage(pUnit) < 25 || pAiControl->dwAiParam[1] > PARAM(5))
        {
            pAiControl->dwAiParam[0] = 0;
        }
        else if (nDistance < 14)
        {
            AITACTICS_SetAiParam(pUnit, 0, nRunVelocity, 0);
            AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 14, 0);
            return;
        }
        IDLE(15);
        return;
    }
    if (!AIGENERAL_GetMinionOwner(pUnit) && nLifePercentage < PARAM(3))
    {
        pAiControl->dwAiParam[0] = 1;
        pAiControl->dwAiParam[1] = 0;
        AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 9, 0);
        return;
    }
    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        if (pMonStatsTxt->nSkill[0] >= 0 && AI_RollPercentage(pUnit) < PARAM(1))
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            return;
        }
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 5, 0);
        return;
    }
    if (nDistance < PARAM(4))
    {
        if (pMonStatsTxt->nSkill[0] >= 0 && AI_RollPercentage(pUnit) < PARAM(1))
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            return;
        }
        if (STATES_CheckState(pTarget, 84))
        {
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
            return;
        }
        IDLE(PARAM(7));
        return;
    }
    if (nDistance >= PARAM(6))
    {
        IDLE(15);
        return;
    }
    AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
''',PRE=(H_STATE,VEL,MIN),needs="server tables",axes=dict(VL=VL,ST1=['    if (pAiControl->dwAiParam[0] == 1)','    const int nAiState = pAiControl->dwAiParam[0];\n    if (nAiState == 1)','    else\n        nAiState = pAiControl->dwAiParam[0];\n    if (nAiState == 1)','    if (nAiState == 1)','    if (pAiControl->dwAiParam[0])'],ST2=['','    int nAiState;','    int& nAiState = pAiControl->dwAiParam[0];'],ST3=['pAiControl->dwAiParam[0] = 0;','nAiState = 0;\n        pAiControl->dwAiParam[0] = 0;','nAiState = 0;'],VV=['const int nRunVelocity = MONSTERS_GetRunVelocity(pMonStatsTxt);']),limit=800,okx=lambda c:(c['ST1'],c['ST2'],c['ST3']) in ((0,0,0),(4,0,0),(1,0,0),(2,1,1),(3,2,2)))
