import sys; sys.path.insert(0,'/home/claude/s')
_b=sys.argv; sys.argv=['f24.py','NONE']
exec(open('/home/claude/s/f/f24.py').read())
sys.argv=_b; W=sys.argv[1:]
PANT='''struct D2AiFindArgsStrc
{
    D2UnitStrc* pResult;                    // 0x00
    char unk0x08[0x18 - 0x08];
    int nDistance;                          // 0x18
    char unk0x1C[0x68 - 0x1C];
};
int sub_0000000140441280(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs);   // 0x0000000140441280
'''
F('140499280','AITHINK_Fn018_PantherWoman: attacks beside its target; away from it runs up to it, back to its javelin thrower, or strolls, each at its chance.',['TAMN','TANM','ATMN','TMAN','TMNA'],'''
    if (pAiTickParam->bCombat)
    {
        if (CH(1))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            IDLE(PARAM(3));
        return;
    }
    if (CH(0))
    {
        AITACTICS_SetAiParam(pUnit, 0, 75, 0);
        AITACTICS_SetAiParam(pUnit, 13, 0, 0);
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    D2AiFindArgsStrc tArgs;
    tArgs.pResult = nullptr;
    tArgs.nDistance = 0x7FFFFFFF;
    sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_0000000140441280, 1);
    D2UnitStrc* pPanther = tArgs.pResult;
    if (pPanther && tArgs.nDistance > PARAM(2) * PARAM(2))
    {
        AITACTICS_SetAiParam(pUnit, 0, 75, 0);
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pPanther, 7);
        return;
    }
    if (@CHF@ < 25)
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
        return;
    }
    IDLE(PARAM(3));
''',extra=PANT,needs='walkf attack findcb',limit=1500)
F('14049B780','AITHINK_Fn024_Mosquito: bites or drains its target; after a while flies off, circles for some time and comes back.',['TAKMN','TAMKN','TAKNM'],'''
    if (pAiTickParam->bCombat)
    {
        if (CH(2) || !pAiControl->dwAiParam[1])
        {
            ++pAiControl->dwAiParam[1];
            if (pMonStatsTxt->nSkill[0] >= 0 && CH(3))
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            else
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        if (@CHF@ > 20)
        {
            IDLE(15);
            return;
        }
        pAiControl->dwAiParam[0] = 2;
        pAiControl->dwAiParam[1] = 0;
    }
@SW@
''',axes=dict(SW=['''    if (pAiControl->dwAiParam[0] == 0)
    {
        AITACTICS_SetAiParam(pUnit, 13, 100, 0);
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
    }
    else if (pAiControl->dwAiParam[0] == 1)
    {
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        AITACTICS_WalkCloseToUnit(pGame, pUnit, 4);
        ++pAiControl->dwAiParam[1];
        if (pAiControl->dwAiParam[1] > PARAM(4))
        {
            pAiControl->dwAiParam[0] = 0;
            pAiControl->dwAiParam[1] = 0;
        }
    }
    else if (pAiControl->dwAiParam[0] == 2)
    {
        AITACTICS_SetAiParam(pUnit, 2, 100, 0);
        AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 10, 1);
        pAiControl->dwAiParam[0] = 1;
        pAiControl->dwAiParam[1] = 0;
    }
    else
    {
        pAiControl->dwAiParam[0] = 0;
        pAiControl->dwAiParam[1] = 0;
        IDLE(10);
    }''']),needs='walkf attack walkclose',limit=1500)
Q['mon']=Q['mon'].replace('''    struct AiCommand* pCommands;            // 0x50
''','''    struct AiCommand* pCommands;            // 0x50
    char unk0x58[0x60 - 0x58];
    struct D2GameStrc* pGame;               // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
''')
MIN2='''inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
@GO@
}
inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    return GetPathTarget(pUnit);
}
'''
GO=['''    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);''']
F('1404A5090','AITHINK_Fn056_Tentacle: like the head, but it follows its owner: it dies with it, and goes under or comes up at a chance while the owner is on its way.',['DCTAMNK','DCTANMK','DCTAMKN','DCTANKM'],'''
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (!pOwner)
    {
        SUNITDMG_KillMonster(pGame, pUnit, nullptr, 1);
        return;
    }
    const int nOwnerMode = pOwner->mode;
    if (nOwnerMode == 12 && @CHF@ < 40)
    {
        SUNITDMG_KillMonster(pGame, pUnit, SUNIT_GetTargetUnit(pGame, pOwner), 1);
        return;
    }
    if (pMonStatsTxt->nSkill[0] >= 0 && !pAiControl->dwAiParam[2])
    {
'''+TH.replace('@K0@','pMonStatsTxt->nSkill[0]')%8+'''    }
    if (pMonStatsTxt->nSkill[0] >= 0 && pAiControl->dwAiParam[2] == 2 && pGame->frame > pAiControl->dwAiParam[1])
    {
        if (nDistance > PARAM(5) || !bCombat && CH(1) || nOwnerMode == 14 && @CHF@ < 50)
        {
    '''+(TH.replace('@K0@','pMonStatsTxt->nSkill[0]')%8).replace('\n','\n    ').rstrip(' ')+'''        }
    }
    @L1@
    if (@S1@ >= 0 && pAiControl->dwAiParam[2] == 1 && pGame->frame > pAiControl->dwAiParam[1]
        && (bCombat || nDistance < PARAM(5) || nOwnerMode != 14 && @CHF@ < 5))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], @S1@, pUnit, 0, 0);
        pAiControl->dwAiParam[1] = pGame->frame + 25 * PARAM(3);
        pAiControl->dwAiParam[2] = 2;
        return;
    }
    if (pAiControl->dwAiParam[2] == 1)
    {
        sub_000000014042C680((Game*)pGame, (Unit*)pUnit, PARAM(4));
        return;
    }
    if (bCombat && CH(0))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    IDLE(PARAM(4));
''',extra=FREE+MIN2+'__forceinline @G@ GetSk(D2MonStatsTxt* pTxt, int nIndex) { return pTxt->nSkill[nIndex]; }\n',axes=dict(IF=['__forceinline'],GO=GO,S1=['pMonStatsTxt->nSkill[1]','nSkill','GetSk(pMonStatsTxt, 1)'],L1=['const short nSkill = pMonStatsTxt->nSkill[1];','const int nSkill = pMonStatsTxt->nSkill[1];','const short& nSkill = pMonStatsTxt->nSkill[1];','const unsigned short nSkill = pMonStatsTxt->nSkill[1];'],G=['short','int']),needs='event game attack wait2 refresh target kill server',limit=1500)
