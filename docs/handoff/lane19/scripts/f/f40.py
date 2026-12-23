import sys; sys.path.insert(0,'/home/claude/s')
_c40=sys.argv; sys.argv=['f28.py','NONE']
exec(open('/home/claude/s/f/f28.py').read())
sys.argv=_c40; W=sys.argv[1:]
aip.LOC['T2']=''
P13='''inline void AITACTICS_WalkToTargetWithPathType13(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    AITACTICS_SetAiParam(pUnit, 13, 0, 0);
    AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, nFlags);
}
'''
if 'pMonstats2Txt' not in Q['mon']:
    Q['mon']=Q['mon'].replace('struct D2AiTickParamStrc\n','struct D2MonStats2Txt\n{\n    char unk0x00[0x0E];\n    unsigned char nMeleeRng;                // 0x0E\n};\nstruct D2AiTickParamStrc\n').replace('    char unk0x30[0x3C - 0x30];','    D2MonStats2Txt* pMonstats2Txt;          // 0x30\n    char unk0x38[0x3C - 0x38];')
STEPS='''@SI2@ void AITACTICS_WalkToTargetSteps(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps)
{
@S3@    sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, @SN@, 0);
}
@SI2@ void AITACTICS_RunToTargetSteps(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps)
{
@S3@    sub_000000014042C800(pGame, pUnit, pTarget, 15, 0, 0, @SN@, 0);
}
'''
SN=['nSteps','nSteps ? nSteps : 1','!nSteps ? 1 : nSteps']
S3=['    if (!nSteps)\n        nSteps = 1;\n','','    nSteps = nSteps ? nSteps : 1;\n']
GTH='''__forceinline D2UnitStrc* AIGENERAL_GetCommandTarget(D2GameStrc* pGame, AiCommand* pCommand)
{
    return sub_00000001403772D0(pGame, pCommand->nTargetType, pCommand->y);
}
inline D2UnitStrc* AIGENERAL_FindCommandTarget(D2GameStrc* pGame, AiCommand* pCommand, int nCommand)
{
    if (pCommand->nCommand != nCommand)
        return nullptr;
    return sub_00000001403772D0(pGame, pCommand->nTargetType, pCommand->y);
}
'''
GT=['sub_00000001403772D0(pGame, pCommand->nTargetType, pCommand->y)','AIGENERAL_GetCommandTarget(pGame, pCommand)']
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
F('14049E820','AITHINK_Fn030_Fetish: runs in on an order or when its target is weak enough to finish; otherwise strikes, then backs off for a while.',['DCTANKM','DCTAKNM','DCTANMK','DCTAKMN'],'''
    AiCommand* pCommand = AIGENERAL_GetCurrentAiCommandFromUnit(pUnit);
    if (pCommand)
    {
        if (pCommand->nCommand == 1)
        {
            D2UnitStrc* pCmdTarget = @GT@;
            if (pCmdTarget)
            {
                pAiControl->dwAiParam[0] = 0;
                pAiControl->dwAiParam[1] = 0;
                @WK@
                sub_0000000140339930(pGame, pUnit);
                return;
            }
        }
        if (pCommand->nCommand == 10)
        {
            D2UnitStrc* pCmdTarget = @GT@;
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
    const int nLife = sub_0000000140281450(pTarget);
    switch (pAiControl->dwAiParam[0])
    {
    case 2:
        if (nDistance > 12)
        {
            ++pAiControl->dwAiParam[1];
            if (pAiControl->dwAiParam[1] > 1)
            {
                pAiControl->dwAiParam[0] = 0;
                pAiControl->dwAiParam[1] = 0;
            }
            if (@CHF@ < 20)
                AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
            else
                IDLE(10);
            return;
        }
        AITACTICS_SetAiParam(pUnit, 2, 50, 0);
        if (AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 14, 1))
            return;
        pAiControl->dwAiParam[0] = 0;
        pAiControl->dwAiParam[1] = 0;
        break;
    case 1:
        ++pAiControl->dwAiParam[1];
        if (pAiControl->dwAiParam[1] > PARAM(2) && nLife > PARAM(3))
        {
            pAiControl->dwAiParam[0] = 2;
            pAiControl->dwAiParam[1] = 0;
            AITACTICS_SetAiParam(pUnit, 2, 50, 0);
            AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 14, 1);
            return;
        }
        if (bCombat)
        {
            if (CH(0))
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            else
                IDLE(PARAM(1));
            return;
        }
        AITACTICS_SetAiParam(pUnit, 13, 50, 0);
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    case 0:
        if (bCombat)
        {
            pAiControl->dwAiParam[1] = 0;
            pAiControl->dwAiParam[0] = 1;
            if (CH(0))
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            else
                IDLE(PARAM(1));
            return;
        }
        AITACTICS_SetAiParam(pUnit, 13, 50, 0);
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    IDLE(10);
''',extra=WKH+CMD+GTH,axes=dict(WK=WKX,GT=GT,**CMDX),needs='command server freecmd life attack walkf walkaway',limit=800)
RA=ZQ[ZQ.index('@FI@ int AITACTICS_RunAwayFromTarget'):]
F('14049F290','AITHINK_Fn035_CorruptArcher: shoots or uses a skill on a target it can hit, runs off when it is near, and closes in when it is far.',['YCTAMN','VCTAMN','YCTANM'],'''
    D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &nDistance, nullptr);
    if (!pSeen)
    {
        if (@CHF@ < 50)
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
        else
            IDLE(PARAM(2));
        return;
    }
    if (!bCombat && AIUTIL_IsGettingHit(pUnit))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);
        return;
    }
    if (nDistance < 6 && CH(3))
    {
        AITACTICS_SetAiParam(pUnit, 0, 100, 0);
        if (AITACTICS_RunAwayFromTarget(pGame, pUnit, pSeen, 12, 1))
            return;
    }
    if (PARAM(7) > 0 && nDistance > PARAM(7) && CH(0))
    {
        AITACTICS_SetAiParam(pUnit, 0, 10, 0);
        AITACTICS_WalkToTargetSteps(pGame, pUnit, pSeen, (unsigned char)PARAM(7));
        return;
    }
    if (nDistance > PARAM(4))
    {
        AITACTICS_SetAiParam(pUnit, 0, 100, 0);
        AITACTICS_RunToTargetSteps(pGame, pUnit, pSeen, (unsigned char)PARAM(4));
        return;
    }
    if (CH(1))
    {
        if (pMonStatsTxt->nSkill[1] >= 0 && CH(5))
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pSeen, 0, 0);
            return;
        }
        if (pMonStatsTxt->nSkill[2] >= 0 && CH(6))
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[2], pMonStatsTxt->nSkill[2], pSeen, 0, 0);
            return;
        }
        if (pMonStatsTxt->nSkill[0] >= 0)
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pSeen, 0, 0);
            return;
        }
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);
        return;
    }
    IDLE(PARAM(2));
''',extra=STEPS+RA,okx=lambda c:(c['SN']==0)==(c['S3']!=1),axes=dict(S3=S3,SI2=['__forceinline'],SN=SN),needs='selcol attack hit walkaway unitxy',limit=800)
def FORCE():
    aip.ROLL=aip.ROLL.replace('inline ','__forceinline '); aip.RP[:]=[x.replace('inline ','__forceinline ') for x in aip.RP]
PSTEP='''inline void PATH_SetStepNum(D2PathStrc* pPath, unsigned char nSteps)
{
    if (!pPath)
        return;
@PS2@
}
inline D2PathStrc* UNITS_GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}
__forceinline void UNITS_SetStepNum(D2UnitStrc* pUnit, unsigned char nSteps)
{
    PATH_SetStepNum(UNITS_GetPath(pUnit), nSteps);
}
'''
PS2=['''    --nSteps;
    pPath->nStepNum = nSteps > 18 ? 0 : nSteps;''','''    const unsigned char nStepNum = nSteps - 1;
    pPath->nStepNum = nStepNum <= 18 ? nStepNum : 0;''']
if W and W[0]=='14049F810':
    Q['unit']=Q['unit'].replace('''    struct D2UnitStrc* pTargetUnit;         // 0x70
''','''    struct D2UnitStrc* pTargetUnit;         // 0x70
    char unk0x78[0xBF - 0x78];
    unsigned char nStepNum;                 // 0xBF
''')
F('14049F810','AITHINK_Fn036_CorruptLancer: runs at a far target and strikes at once when it arrives; in combat attacks or uses one of three skills.',['TANMK','TAMNK','TANKM','TMANK'],'''
    if (pAiTickParam->nTargetDistance > PARAM(4))
    {
        UNITS_SetStepNum(pUnit, pAiTickParam->pMonstats2Txt->nMeleeRng);
        AITACTICS_SetAiParam(pUnit, 13, 100, 0);
        AITACTICS_RunToTargetSteps(pGame, pUnit, pTarget, pAiTickParam->pMonstats2Txt->nMeleeRng);
        pAiControl->dwAiParam[0] = 1;
        return;
    }
    if (pAiTickParam->bCombat)
    {
        if (pAiControl->dwAiParam[0] || CH(1))
        {
            pAiControl->dwAiParam[0] = 0;
            if (pMonStatsTxt->nSkill[0] >= 0 && CH(5))
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            else if (pMonStatsTxt->nSkill[1] >= 0 && CH(6))
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pTarget, 0, 0);
            else if (pMonStatsTxt->nSkill[2] >= 0 && CH(7))
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[2], pMonStatsTxt->nSkill[2], pTarget, 0, 0);
            else
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
    }
    else if (CH(0))
    {
        UNITS_SetStepNum(pUnit, pAiTickParam->pMonstats2Txt->nMeleeRng);
        if (CH(3))
        {
            AITACTICS_SetAiParam(pUnit, 13, 100, 0);
            AITACTICS_RunToTargetSteps(pGame, pUnit, pTarget, pAiTickParam->pMonstats2Txt->nMeleeRng);
            return;
        }
        AITACTICS_WalkToTargetSteps(pGame, pUnit, pTarget, 3);
        return;
    }
    IDLE(PARAM(2));
''',extra=STEPS+PSTEP,okx=lambda c:(c['SN']==0)==(c['S3']!=1),axes=dict(S3=S3,SI2=['__forceinline'],SN=SN,PS2=PS2),needs='attack aiparam',limit=800)
F('14049CA10','AITHINK_Fn026_Arach: fights until it is hurt, then lays a web or backs off until it has mended; otherwise closes in now and then.',['DCTAKNM','DCTAKMN','DCTAMKN','DCTANKM'],'''
    const int nLife = sub_0000000140281450(pUnit);
    if (pAiControl->dwAiParam[0] == 1)
    {
        pAiControl->dwAiParam[1] = 0;
        if (nLife > 75)
        {
            pAiControl->dwAiParam[0] = 0;
            if (CH(2))
            {
                pAiControl->dwAiParam[0] = 2;
                AITACTICS_WalkToTargetWithPathType13(pGame, pUnit, pTarget, 0);
                return;
            }
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 6, 0);
            return;
        }
        if (bCombat && PARAM(0) > 25 && @CHF@ < PARAM(0) - 25)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        if (nDistance < PARAM(3) || AIUTIL_IsGettingHit(pUnit))
        {
            AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 4, 0);
            return;
        }
        pAiControl->dwAiParam[0] = 0;
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 12, 0);
        return;
    }
    if (bCombat)
    {
        pAiControl->dwAiParam[0] = 2;
        if (CH(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        if (nLife < PARAM(4))
        {
            pAiControl->dwAiParam[0] = 1;
            if (pMonStatsTxt->nSkill[0] < 0 || STATES_CheckState(pUnit, 22))
            {
                AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 8, 0);
                return;
            }
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], nullptr, 0, 0);
            return;
        }
        if (CH(1))
        {
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
            return;
        }
        IDLE(15);
        return;
    }
    if (!AIUTIL_IsGettingHit(pUnit) && pAiControl->dwAiParam[1] != 1)
    {
        ++pAiControl->dwAiParam[2];
        if (pAiControl->dwAiParam[2] > 20)
            pAiControl->dwAiParam[2] = 0;
        pAiControl->dwAiParam[1] = 0;
        if (pAiControl->dwAiParam[2] != 1 || @CHF@ >= PARAM(2))
        {
            if (@CHF@ < 20)
            {
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 6);
                return;
            }
            IDLE(15);
            return;
        }
        pAiControl->dwAiParam[1] = 1;
        AITACTICS_WalkToTargetWithPathType13(pGame, pUnit, pTarget, 0);
        return;
    }
    pAiControl->dwAiParam[1] = 1;
    AITACTICS_WalkToTargetWithPathType13(pGame, pUnit, pTarget, 0);
''',extra=P13,PRE=(H_STATE,),needs='life tables attack hit walkaway walkclose walkf',limit=800)
F('140498030','AITHINK_Fn015_SandMaggot: burrows while nobody is near or it is badly hurt, comes up when somebody is, and there bites, spits, walks and lays eggs.',['CTAKMN','CTAMKN','MCTAKN'],'''
@SQ@    if (!pTarget && @S0@ < 3 && (!pSeen || nDistance > 10) && pGame->frame > pAiControl->dwAiParam[1] && pMonStatsTxt->nSkill[1] >= 0)
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], nullptr, 0, 0);
        sub_000000014042C720((Game*)pGame, (Unit*)pUnit, 30);
        pAiControl->dwAiParam[1] = pGame->frame + PARAM(4);
        pAiControl->dwAiParam[0] = 3;
        return;
    }
    if ((pTarget || pSeen && nDistance < 16) && @S0@ == 3)
    {
        if (pGame->frame > pAiControl->dwAiParam[1] && pMonStatsTxt->nSkill[0] >= 0)
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            sub_000000014042C720((Game*)pGame, (Unit*)pUnit, 25);
            pAiControl->dwAiParam[1] = pGame->frame + PARAM(4);
            pAiControl->dwAiParam[0] = 1;
            return;
        }
    }
    if (@S0@ == 3)
    {
        sub_000000014042C720((Game*)pGame, (Unit*)pUnit, 20);
        return;
    }
    if (sub_0000000140281450(pUnit) < 25 && pMonStatsTxt->nSkill[1] >= 0 && nDistance < 7 && pGame->frame > pAiControl->dwAiParam[1] && @CHF@ < 20)
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pTarget, 0, 0);
        sub_000000014042C720((Game*)pGame, (Unit*)pUnit, 30);
        pAiControl->dwAiParam[1] = pGame->frame + PARAM(4);
        pAiControl->dwAiParam[0] = 3;
        return;
    }
    if (bCombat && CH(3))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    if (pSeen && nDistance < 15 && CH(1))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pSeen);
        return;
    }
    if (@CHF@ < 20)
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 6, 0);
        return;
    }
    if (pAiControl->dwAiParam[2] >= PARAM(2) || @CHF@ >= PARAM(0))
    {
        sub_000000014042C720((Game*)pGame, (Unit*)pUnit, 12);
        return;
    }
    if (pAiControl->dwAiParam[0] == 2 && pMonStatsTxt->nSkill[2] >= 0)
    {
        ++pAiControl->dwAiParam[2];
        pAiControl->dwAiParam[0] = 1;
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[2], pMonStatsTxt->nSkill[2], pTarget, 0, 0);
        sub_000000014042C720((Game*)pGame, (Unit*)pUnit, 20);
        return;
    }
    AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 6, 0);
    pAiControl->dwAiParam[0] = 2;
''',axes=dict(SQ=['    int nSeenDistance;\n    D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &nSeenDistance, nullptr);\n    const int nState = pAiControl->dwAiParam[0];\n    const int nDistance = nSeenDistance;\n','    int nSeenDistance;\n    D2UnitStrc* pSeen;\n    pSeen = sub_0000000140415470(pGame, pUnit, &nSeenDistance, nullptr);\n    const int nState = pAiControl->dwAiParam[0];\n    const int nDistance = nSeenDistance;\n','    int nSeenDistance;\n    D2UnitStrc* const pSeen = sub_0000000140415470(pGame, pUnit, &nSeenDistance, nullptr);\n    int nState = pAiControl->dwAiParam[0];\n    const int nDistance = nSeenDistance;\n'],S0=['nState']),needs='selcol life attack wait',limit=800)
