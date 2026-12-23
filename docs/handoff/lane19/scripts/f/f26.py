import sys; sys.path.insert(0,'/home/claude/s')
_c26=sys.argv; sys.argv=['f25.py','NONE']
exec(open('/home/claude/s/f/f25.py').read())
sys.argv=_c26; W=sys.argv[1:]
Q['unit']=Q['unit'].replace('int mode;  ','int mode;    ') if 'mode;' in Q['unit'] else Q['unit']
aip.LOC['Z']='    int bCombat = pAiTickParam->bCombat;\n'
R33H='''inline int SEED_RollRange(D2SeedStrc* pSeed, int nMin, int nMax)
{
    return nMin < nMax ? nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin) : nMin;
}
inline int SEED_RollRange2(D2SeedStrc* pSeed, int nMin, int nMax)
{
    if (nMax <= nMin)
        return nMin;
    return nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin);
}
'''
CMD='''@IFC@ AiCommand* AIGENERAL_GetCurrentAiCommandFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData || !pUnit->pMonsterData->pAiControl)
        return nullptr;
    return pUnit->pMonsterData->pAiControl->pCommands;
}
'''
CMDX=dict(IFC=['__forceinline'])
FARTGT='''void sub_000000014042D400(void* pGame, void* pSource, D2UnitStrc* pUnit, unsigned char nFlag, unsigned short nArg5);   // 0x000000014042D400
'''
WKX=['AITACTICS_SetAiParam(pUnit, 13, 50, 0);\n                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pCmdTarget, 0);', 'AITACTICS_WalkToTargetWithParams(pGame, pUnit, pCmdTarget, 13, 50, 0);', 'AITACTICS_WalkToTargetWithParams2(pGame, pUnit, pCmdTarget, 0, 13, 50, 0);', 'AITACTICS_SetAiParam(pUnit, 13, 50, 0);\n                sub_000000014042C800(pGame, pUnit, pCmdTarget, 2, 0, 0, 1, 0);', 'AITACTICS_WalkUnit(pGame, pUnit, pCmdTarget, 0);', 'AITACTICS_WalkToTargetWithSpeedF(pGame, pUnit, pCmdTarget, 50);']
WKH='''inline void AITACTICS_WalkToTargetWithParams(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nVelocity, int nNewDistance)
{
    AITACTICS_SetAiParam(pUnit, nPathType, nVelocity, nNewDistance);
    AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
}
__forceinline void AITACTICS_WalkToTargetWithParams2(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags, int nPathType, int nVelocity, int nNewDistance)
{
    AITACTICS_SetAiParam(pUnit, nPathType, nVelocity, nNewDistance);
    sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
inline int AITACTICS_WalkUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    if (!pTarget)
        return 0;
    AITACTICS_SetAiParam(pUnit, 13, 50, 0);
    return sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
__forceinline void AITACTICS_WalkToTargetWithSpeedF(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nVelocity)
{
    D2UnitStrc* pTo = pTarget;
    AITACTICS_SetAiParam(pUnit, 13, nVelocity, 0);
    sub_000000014042C800(pGame, pUnit, pTo, 2, 0, 0, 1, 0);
}
'''
F('1404ABAA0','AITHINK_Fn096_FetishBlowgun: obeys an order to shoot or follow; else shoots for a while, strolls, and backs off when its target is close.',['ZDTAMKN','ZDTANMK','ZDTAMNK','KDZTAMN','DZTAMNK','DZTAMKN'],'''
    AiCommand* pCommand = AIGENERAL_GetCurrentAiCommandFromUnit(pUnit);
    if (pCommand)
    {
        @CT@
        if (pCommand->nCommand == 1)
        {
            @CU@pCmdTarget = sub_00000001403772D0(pGame, pCommand->nTargetType, pCommand->y);
            if (pCmdTarget)
            {
                pAiControl->dwAiParam[0] = 0;
                pAiControl->dwAiParam[1] = 0;
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pCmdTarget);
                sub_0000000140339930(pGame, pUnit);
                return;
            }
        }
        if (pCommand->nCommand == 10)
        {
            @CU@pCmdTarget = sub_00000001403772D0(pGame, pCommand->nTargetType, pCommand->y);
            if (pCmdTarget)
            {
                pAiControl->dwAiParam[0] = 0;
                pAiControl->dwAiParam[1] = 0;
                @WK@
                sub_0000000140339930(pGame, pUnit);
                return;
            }
        }
        sub_0000000140339930(pGame, pUnit);
    }
    if (!bCombat && nDistance > PARAM(0))
    {
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        sub_000000014042D400(pGame, pUnit, pTarget, 6, 0);
        return;
    }
    if ((bCombat || nDistance < 6) && CH(1))
        pAiControl->dwAiParam[0] = 2;
    @SC@
    @SD@
    D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &@SV@, nullptr);
    switch (pAiControl->dwAiParam[0])
    {
    case 0:
    {
        ++pAiControl->dwAiParam[1];
        @R3@
        {
            pAiControl->dwAiParam[0] = 1;
            pAiControl->dwAiParam[1] = 0;
        }
        if (pSeen)
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);
        else
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
        return;
    }
    case 1:
        pAiControl->dwAiParam[0] = 0;
        pAiControl->dwAiParam[1] = 0;
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        if (AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 6, 1))
            return;
        break;
    case 2:
        if (nDistance > 12)
        {
            if (@CHF@ < 20 && AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 1))
                return;
            pAiControl->dwAiParam[0] = 0;
            pAiControl->dwAiParam[1] = 0;
            break;
        }
        AITACTICS_SetAiParam(pUnit, 2, 50, 0);
        if (!AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 14, 1))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);
            pAiControl->dwAiParam[0] = 0;
            pAiControl->dwAiParam[1] = 0;
        }
        return;
    }
@SE@
    IDLE(10);
''',extra=WKH+R33H+CMD+FARTGT,okx=lambda c:c['CT']==c['CU'] and c['SC']==c['SE'],axes=dict(WK=WKX,SD=['int nSeenDistance;'],SV=['nSeenDistance'],CT=['','D2UnitStrc* pCmdTarget;'],CU=['D2UnitStrc* ',''],SC=['','{'],SE=['','}'],R3=['if (pAiControl->dwAiParam[1] > SEED_RollRange(&pUnit->pSeed, 3, 6))','if (pAiControl->dwAiParam[1] > SEED_RollRange2(&pUnit->pSeed, 3, 6))'],**CMDX),needs='command server freecmd walkf attack selcol',limit=1500)
DEAD='''inline int SUNIT_IsDead(D2UnitStrc* pUnit)
{
@DE@
}
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
'''
DE=['''    if (pUnit->dwUnitType == 0)
        return pUnit->mode == 0 || pUnit->mode == 17;
    if (pUnit->dwUnitType == 1)
        return pUnit->mode == 0 || pUnit->mode == 12;
    return pUnit->secondaryFlags & 0x4000000;''','''    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    }
    return pUnit->secondaryFlags & 0x4000000;''']
DE+=[x.replace('pUnit->secondaryFlags & 0x4000000','(pUnit->secondaryFlags & 0x4000000) != 0') for x in DE]+[x.replace('return pUnit->secondaryFlags & 0x4000000','return pUnit->secondaryFlags & 0x4000000 ? 1 : 0') for x in DE]
F('1404ACB20','Fights the target it was ordered to for as long as the order holds, and otherwise its own, with either attack.',['ZTAMN','ZTANM','TZAMN','ZTMAN'],'''
    @BO@
    AiCommand* pCommand = AIGENERAL_GetCurrentAiCommandFromUnit(pUnit);
    if (pCommand)
    {
@CB@
    }
    if (bCombat)
    {
        if (@O1@)
        {
@AT@
            return;
        }
        IDLE(PARAM(1));
        return;
    }
    if (bOrdered || CH(2))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    IDLE(PARAM(3));
''',extra=CMD+DEAD,axes=dict(BO=['int bOrdered = 0;','int bOrdered;\n    bOrdered = 0;'],CB=['''        D2UnitStrc* pOrder;
        if (pCommand->nCommand == 1 && pCommand->nKind > pGame->frame)
        {
            pOrder = sub_00000001403772D0(pGame, pCommand->nTargetType, pCommand->y);
            if (pOrder && !(pOrder->dwFlags & 0x10000) && !SUNIT_IsDead(pOrder))
            {
                bOrdered = 1;
                if (pTarget != pOrder)
                {
                    pTarget = pOrder;
                    UNITS_GetDistanceToOtherUnit(pUnit, pOrder);
                    bCombat = sub_0000000140283680(pUnit, pOrder, 0, nullptr);
                }
            }
            else
            {
                sub_0000000140339930(pGame, pUnit);
            }
        }
        else
        {
            sub_0000000140339930(pGame, pUnit);
        }''','''        if (pCommand->nCommand == 1 && pGame->frame < pCommand->nKind)
        {
            D2UnitStrc* pOrder = sub_00000001403772D0(pGame, pCommand->nTargetType, pCommand->y);
            if (!pOrder || pOrder->dwFlags & 0x10000 || SUNIT_IsDead(pOrder))
            {
                sub_0000000140339930(pGame, pUnit);
            }
            else
            {
                bOrdered = 1;
                if (pTarget != pOrder)
                {
                    pTarget = pOrder;
                    UNITS_GetDistanceToOtherUnit(pUnit, pTarget);
                    bCombat = sub_0000000140283680(pUnit, pTarget, 0, nullptr);
                }
            }
        }
        else
        {
            sub_0000000140339930(pGame, pUnit);
        }'''],O1=['bOrdered || CH(0)'],AT=['            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, CH(1) ? 5 : 4, pTarget);','''            if (CH(1))
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            else
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);'''],DE=DE,**CMDX),needs='command server freecmd walkf attack game',limit=1500)
