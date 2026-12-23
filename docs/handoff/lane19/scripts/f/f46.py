import sys; sys.path.insert(0,'/home/claude/s')
_c46=sys.argv; sys.argv=['f45.py','NONE']
exec(open('/home/claude/s/f/f45.py').read())
sys.argv=_c46; W=sys.argv[1:]
def RPV():
    """roll forms that differ in where the seed is stored and what is returned"""
    o=[]
    N=['unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;']
    hi='pSeed->nHighSeed = (unsigned int)(nSeed >> 32);'; lo='pSeed->nLowSeed = (unsigned int)nSeed;'
    V=[hi+lo+'return (unsigned int)nSeed @M@;', hi+lo+'return pSeed->nLowSeed @M@;', lo+hi+'return pSeed->nLowSeed @M@;',
       hi+'unsigned int nRoll = (unsigned int)nSeed @M@;'+lo+'return nRoll;','unsigned int nRoll = (unsigned int)nSeed @M@;'+hi+lo+'return nRoll;','unsigned int nRoll = (unsigned int)nSeed @M@;'+lo+hi+'return nRoll;',
       hi+'const unsigned int nLow = (unsigned int)nSeed;'+lo+'return nLow @M@;', hi+'return (pSeed->nLowSeed = (unsigned int)nSeed) @M@;',
       'D2SeedStrc tSeed; tSeed.nHighSeed = (unsigned int)(nSeed >> 32); tSeed.nLowSeed = (unsigned int)nSeed; pSeed->nHighSeed = tSeed.nHighSeed; pSeed->nLowSeed = tSeed.nLowSeed; return pSeed->nLowSeed @M@;',
       hi+lo+'return (unsigned int)(nSeed & 0xFFFFFFFF) @M@;', hi+lo+'int nLow = (int)nSeed; return (unsigned int)nLow @M@;']
    base='inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n    D2SeedStrc* pSeed = &pUnit->pSeed;\n    '+N[0]+hi+lo+'return (unsigned int)nSeed;\n}\n'
    for v in V:
        w=N[0]+v
        o.append(base+'inline int AI_RollPercentage(D2UnitStrc* pUnit)\n{\n    D2SeedStrc* pSeed = &pUnit->pSeed;\n    '+w.replace('@M@','% 100')+'\n}\n')
        o.append(base+'inline unsigned int SEED_RollMod(D2SeedStrc* pSeed, int nMax)\n{\n    if (nMax <= 0)\n        return 0;\n    if ((nMax - 1) & nMax)\n    {\n    '+w.replace('@M@','% nMax')+'\n    }\n    '+w.replace('@M@','& (nMax - 1)')+'\n}\ninline int AI_RollPercentage(D2UnitStrc* pUnit)\n{\n    return SEED_RollMod(&pUnit->pSeed, 100);\n}\n')
        o.append(base+'inline unsigned int SEED_RollMod(D2SeedStrc* pSeed, int nMax)\n{\n    if (nMax <= 0)\n        return 0;\n    '+w.replace('@M@','% nMax')+'\n}\ninline int AI_RollPercentage(D2UnitStrc* pUnit)\n{\n    return SEED_RollMod(&pUnit->pSeed, 100);\n}\n')
    return o
if os.environ.get('RPV'): aip.RPY[:]=RPV(); os.environ['RPY']='1'
def nAIdel():
    Q['mon']=Q['mon'].replace('    char unk0x00[0x90];\n    short wAiParam','    char unk0x00[0x8A];\n    unsigned char nAIdel[3];                // 0x8A\n    char unk0x8D[0x90 - 0x8D];\n    short wAiParam')
if W and W[0]=='1404A4C40': nAIdel()
F('1404A4C40','AITHINK: keeps its aura up, casts at its feet when the way to the target is blocked, and otherwise throws its first skill, strikes or closes in.',['DTCAKMN','DCTAKMN','DCTANKM','DCATNKM'],'''
    const int nX = CLIENTS_GetUnitX(pTarget);
    const int nY = CLIENTS_GetUnitY(pTarget);
    if (pMonStatsTxt->nSkill[1] >= 0)
    {
        Record_1401B7560* pRecord = sub_000000014006CD90(pGame->nVersion, pMonStatsTxt->nSkill[1]);
        if (pRecord && pRecord->nAuraState >= 0 && !sub_000000014029D380(pUnit, pRecord->nAuraState))
        {
            '''+US(0,1,'nullptr',0)+'''
            return;
        }
    }
    if (sub_0000000140282EB0((Unit*)pUnit, (Unit*)pTarget, 6))
    {
        '''+US(0,2,'nullptr',1)+'''
        return;
    }
    if (pAiControl->dwAiParam[1])
    {
        IDLE(pAiControl->dwAiParam[1]);
        pAiControl->dwAiParam[1] = 0;
        return;
    }
    if (!bCombat)
    {
        if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < 10 && pAiControl->dwAiParam[2] <= 0 && CH(2))
        {
            '''+US(0,0,'pTarget',1)+'''
            pAiControl->dwAiParam[1] = PARAM(4);
            pAiControl->dwAiParam[2] = PARAM(5);
            return;
        }
        if (pAiControl->dwAiParam[2] > 0 || CH(1))
        {
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
            return;
        }
        if (nDistance > 10)
        {
            sub_000000014042D620(pGame, pUnit, pTarget, 2, 6, 9);
            return;
        }
        IDLE(pMonStatsTxt->nAIdel[nDifficulty]);
        return;
    }
    if (pAiControl->dwAiParam[2] > 0 || CH(0))
    {
        if (pAiControl->dwAiParam[2] > 0)
            --pAiControl->dwAiParam[2];
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    pAiControl->dwAiParam[2] = 0;
    if (pMonStatsTxt->nSkill[0] >= 0 && CH(3))
    {
        '''+US(0,0,'pTarget',1)+'''
        pAiControl->dwAiParam[1] = PARAM(4);
        pAiControl->dwAiParam[2] = PARAM(5);
        return;
    }
    IDLE(pMonStatsTxt->nAIdel[nDifficulty]);
''',extra=SKA[:SKA.index('inline int MONSTERS_GetComponent')]+'int sub_0000000140282EB0(Unit* pUnit, Unit* pTarget, int nMask);   // 0x0000000140282EB0\n',needs='attack walkf game useskill unitxy escape',limit=800)
F('140498A50','AITHINK_Fn017_SandLeaper: leaps at a target close by and lights its leap; strikes in combat, now and then out of it, and otherwise closes in or waits.',['DCTAKMN','DCTANKM','DCTAMKN','DCTAMNK'],'''
@S5@    if (bCombat)
    {
        if (CH(2))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        else
            IDLE(PARAM(4));
        return;
    }
    if (nDistance < PARAM(6) && CH(3))
    {
        if (pAiTickParam->pAiControl->dwAiParam[1] < pGame->frame)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            pAiTickParam->pAiControl->dwAiParam[1] = pGame->frame + PARAM(7);
        }
        else
            IDLE(PARAM(4));
        return;
    }
    if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < PARAM(1) && CH(0) && sub_0000000140493780(pGame, pUnit, pMonStatsTxt->nSkill[0], pTarget, CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget)))
    {
        '''+US(0,0,'pTarget',0)+'''
@E5@        pAiTickParam->pAiControl->dwAiParam[0] = 1;
        return;
    }
    if (@CHF@ < 50)
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    IDLE(PARAM(4));
''',extra=SR[SR.index('void sub_000000014029D1C0'):SR.index('int sub_0000000140496170')],axes=dict(S5=['    if (pAiTickParam->pAiControl->dwAiParam[0] && PARAM(5))\n        sub_000000014029D1C0(pUnit, PARAM(5) != 2 ? 90 : 91, 0);\n','    if (pAiTickParam->pAiControl->dwAiParam[0])\n    {\n        const short nLeap = PARAM(5);\n        if (nLeap)\n        {\n            if (nLeap != 2)\n                sub_000000014029D1C0(pUnit, 90, 0);\n            else\n                sub_000000014029D1C0(pUnit, 91, 0);\n        }\n    }\n','    if (pAiTickParam->pAiControl->dwAiParam[0] && PARAM(5))\n    {\n        if (PARAM(5) != 2)\n            sub_000000014029D1C0(pUnit, 90, 0);\n        else\n            sub_000000014029D1C0(pUnit, 91, 0);\n    }\n','    if (pAiTickParam->pAiControl->dwAiParam[0] && PARAM(5))\n    {\n        int nState = 91;\n        if (PARAM(5) != 2)\n            nState = 90;\n        sub_000000014029D1C0(pUnit, nState, 0);\n    }\n','    if (pAiTickParam->pAiControl->dwAiParam[0] && PARAM(5))\n    {\n        int nState;\n        if (PARAM(5) == 2)\n            nState = 91;\n        else\n            nState = 90;\n        sub_000000014029D1C0(pUnit, nState, 0);\n    }\n','    if (pAiTickParam->pAiControl->dwAiParam[0] && PARAM(5))\n    {\n        int nState = 90;\n        if (PARAM(5) == 2)\n            nState = 91;\n        sub_000000014029D1C0(pUnit, nState, 0);\n    }\n','    if (pAiTickParam->pAiControl->dwAiParam[0])\n    {\n        const short nLeap = PARAM(5);\n        if (nLeap)\n        {\n            int nState = 90;\n            if (nLeap == 2)\n                nState = 91;\n            sub_000000014029D1C0(pUnit, nState, 0);\n        }\n    }\n','    if (pAiTickParam->pAiControl->dwAiParam[0])\n    {\n        const short nLeap = PARAM(5);\n        if (nLeap)\n            sub_000000014029D1C0(pUnit, nLeap == 2 ? 91 : 90, 0);\n    }\n','    if (pAiTickParam->pAiControl->dwAiParam[0] && PARAM(5))\n    {\n        if (PARAM(5) == 2)\n            sub_000000014029D1C0(pUnit, 91, 0);\n        else\n            sub_000000014029D1C0(pUnit, 90, 0);\n    }\n','    if (pAiTickParam->pAiControl->dwAiParam[0] && PARAM(5))\n        sub_000000014029D1C0(pUnit, PARAM(5) == 2 ? 91 : 90, 0);\n','    if (pAiTickParam->pAiControl->dwAiParam[0])\n    {\n        switch (PARAM(5))\n        {\n        case 0:\n            break;\n        case 2:\n            sub_000000014029D1C0(pUnit, 91, 0);\n            break;\n        default:\n            sub_000000014029D1C0(pUnit, 90, 0);\n            break;\n        }\n    }\n'],
 E5=['        if (PARAM(5))\n        {\n            if (PARAM(5) == 2)\n                EnableState(pUnit, 91);\n            else\n                EnableState(pUnit, 90);\n        }\n','        if (PARAM(5) == 2)\n            EnableState(pUnit, 91);\n        else if (PARAM(5))\n            EnableState(pUnit, 90);\n','        if (PARAM(5))\n            EnableState(pUnit, PARAM(5) == 2 ? 91 : 90);\n','        switch (PARAM(5))\n        {\n        case 0:\n            break;\n        case 2:\n            EnableState(pUnit, 91);\n            break;\n        default:\n            EnableState(pUnit, 90);\n            break;\n        }\n']),
 PRE=(H_ENABLE0,H_STATE[:H_STATE.index('__forceinline int STATES_CheckState')],H_ENABLE),needs='attack walkf useskill states tables game place unitxy',limit=800)
if W and W[0]=='140499580': Q['mon']=Q['mon'].replace('    char unk0x58[0x60 - 0x58];','    struct AiCommand* pLastCommand;         // 0x58')
ACP=FALLEN[FALLEN.index('struct AiCommandParams'):FALLEN.index('inline D2UnitStrc* AIGENERAL_GetMinionOwner')] if 'inline D2UnitStrc* AIGENERAL_GetMinionOwner' in FALLEN else ''
F('140499580','AITHINK_Fn020_Scarab: orders its band at times; under the order it strikes with its skill or runs in; otherwise strikes, or closes in by turns.',['CTAMKN','CTAKMN','CTAMNK','CTANMK'],'''
@CC@    if (pCommand && pCommand->nCommand == 1)
    {
        if (bCombat && pMonStatsTxt->nSkill[0] >= 0)
        {
            AIGENERAL_FreeCurrentAiCommand(pGame, pUnit);
            '''+US(0,0,'pTarget',0)+'''
        }
        else
        {
            AITACTICS_SetAiParam(pUnit, 2, 100, 0);
            if (!AITACTICS_WalkToTargetUnit(pGame, pUnit, pTarget, 0))
                sub_0000000140339930(pGame, pUnit);
        }
        return;
    }
    if (bCombat)
    {
        if (CH(0))
        {
            if (pMonStatsTxt->nSkill[0] >= 0 && CH(3))
            {
                '''+US(0,0,'pTarget',0)+'''
                return;
            }
            if (CH(1))
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            else
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            return;
        }
        IDLE(PARAM(2));
        return;
    }
    if (!pAiControl->dwAiParam[0])
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 0, 0);
        pAiControl->dwAiParam[0] = 1;
        return;
    }
    AITACTICS_SetAiParam(pUnit, 2, 0, 4);
    AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
    if (@CHF@ > 10)
        pAiControl->dwAiParam[0] = 0;
''',extra=CMD+FALLEN[FALLEN.index('struct AiCommandParams'):]+'''struct HeapAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
__forceinline void AIGENERAL_FreeCurrentAiCommand(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData || !pUnit->pMonsterData->pAiControl)
        return;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    AiCommand* pCommand = pAiControl->pCommands;
    if (!pCommand)
        return;
    if (pCommand != pCommand->pNext)
    {
        if (pAiControl->pLastCommand == pCommand)
            pAiControl->pLastCommand = pCommand->pNext;
        pAiControl->pCommands = pCommand->pNext;
        pCommand->pPrev->pNext = pCommand->pNext;
        pCommand->pNext->pPrev = pCommand->pPrev;
    }
    else
    {
        pAiControl->pLastCommand = nullptr;
        pAiControl->pCommands = nullptr;
    }
    sub_00000001407D0100();
    reinterpret_cast<HeapAllocator*>((char*)&allocator)->Free(pCommand);
}
''',axes=dict(CC=['''    AiCommand* pCommand = AIGENERAL_GetCurrentAiCommandFromUnit(pUnit);
    AiCommand tCommand;
    if (!pCommand && pAiTickParam->nTargetDistance < 20 && AIGENERAL_GetMinionOwner(pUnit) == pUnit && CH(4))
    {
        tCommand.nCommand = 1;
        sub_00000001403399D0(pGame, pUnit, &tCommand);
        AIGENERAL_CopyAiCommand(pGame, pUnit, &tCommand);
        pCommand = &tCommand;
    }
''','''    AiCommand* pCommand = AIGENERAL_GetCurrentAiCommandFromUnit(pUnit);
    if (!pCommand && pAiTickParam->nTargetDistance < 20 && AIGENERAL_GetMinionOwner(pUnit) == pUnit && CH(4))
    {
        AiCommand tCommand;
        tCommand.nCommand = 1;
        sub_00000001403399D0(pGame, pUnit, &tCommand);
        AIGENERAL_CopyAiCommand(pGame, pUnit, &tCommand);
        pCommand = &tCommand;
    }
'''],**CMDX),needs='attack idle walk walkf randpath freecmd cmdset command server aiparam useskill game',limit=800)
