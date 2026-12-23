import sys; sys.path.insert(0,'/home/claude/s')
_c42=sys.argv; sys.argv=['f41.py','NONE']
exec(open('/home/claude/s/f/f41.py').read())
sys.argv=_c42; W=sys.argv[1:]
_30=open('/home/claude/s/f/f30.py').read()
def _ex(n):
    i=_30.index(n+"='''")+len(n)+4; return _30[i:_30.index("'''",i)]
LISTS=_ex('LISTS'); GETU=_ex('GETU').replace('@GU@','__forceinline'); OWN=_ex('OWN')
SQD=SKR[SKR.index('int sub_0000000140413030'):SKR.index('inline int MONSTERS_GetComponent')]
if W and W[0] in('1404A7A90',):
    Q['game']=Q['game'].replace('    int frame;                              // 0x170\n','    int frame;                              // 0x170\n    char unk0x174[0x2230 - 0x174];\n'+LISTS)
    if 'struct D2UnitStrc;' not in Q['game']: Q['game']='struct D2UnitStrc;\n'+Q['game']
    if 'pListNext' not in Q['unit']: Q['unit']=Q['unit'].replace('    char unk0x150[0x1BD - 0x150];','    char unk0x150[0x158 - 0x150];\n    struct D2UnitStrc* pListNext;           // 0x158\n    char unk0x160[0x1BD - 0x160];')
RST='''            pAiControl->dwAiParam[0] = 0;
            pAiControl->dwAiParam[1] = 0;
            pAiControl->dwAiParam[2] = 0;
'''
F('1404A7A90','AITHINK_Fn071_Regurgitator: finds a corpse near by, walks to it, eats it and spits it at its target; without one claws and closes in.',['CTANKM','CTANMK','CTAKMN'],'''
    D2UnitStrc* pCorpse;
    @SW@
    if (nState == 5)
    {
        AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 16, 1);
        pAiControl->dwAiParam[0] = 0;
        return;
    }
    if (nState == 2)
    {
        pCorpse = SUNIT_GetServerUnit(pGame, 1, pAiControl->dwAiParam[1]);
        if (pCorpse && pCorpse->mode == 12)
        {
            if (AITHINK_GetSquaredDistance(pUnit, pCorpse) > 4)
            {
                if (pAiControl->dwAiParam[2] < 6)
                {
                    AITACTICS_WalkToTargetUnitWithSteps(pGame, pUnit, pCorpse, 1);
                    ++pAiControl->dwAiParam[2];
                }
                else
                {
'''+RST.replace('            ','                    ')+'''                    AITACTICS_WalkCloseToUnit(pGame, pUnit, 8);
                    return;
                }
            }
            pAiControl->dwAiParam[0] = 3;
            IDLE(8);
            return;
        }
'''+RST.replace('            ','        ')+'''        AITACTICS_WalkCloseToUnit(pGame, pUnit, 8);
        return;
    }
    if (nState == 3)
    {
        pCorpse = SUNIT_GetServerUnit(pGame, 1, pAiControl->dwAiParam[1]);
        if (pMonStatsTxt->nSkill[0] >= 0 && pCorpse && pCorpse->mode == 12)
        {
            '''+US(0,0,'pCorpse',0)+'''
            pAiControl->dwAiParam[0] = 4;
            return;
        }
'''+RST.replace('            ','        ')+'''        AITACTICS_WalkCloseToUnit(pGame, pUnit, 8);
        return;
    }
    if (nState == 4)
    {
        if (!bCombat)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            pAiControl->dwAiParam[0] = 5;
            return;
        }
        AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 8, 1);
        return;
    }
    D2AiFindArgsStrc tArgs;
    tArgs.pResult = nullptr;
    tArgs.nDistance = PARAM(5) * PARAM(5);
    sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_00000001404A7920, 1);
    pCorpse = tArgs.pResult;
    if (pAiControl->dwAiParam[0] == 1)
    {
        if (pCorpse)
        {
            pAiControl->dwAiParam[1] = pCorpse->dwUnitId;
            if (AITHINK_GetSquaredDistance(pUnit, pCorpse) > 2)
            {
                AITACTICS_WalkToTargetUnitWithSteps(pGame, pUnit, pCorpse, 1);
                pAiControl->dwAiParam[0] = 2;
                pAiControl->dwAiParam[2] = 0;
                return;
            }
            IDLE(8);
            pAiControl->dwAiParam[0] = 3;
            pAiControl->dwAiParam[2] = 0;
            return;
        }
        if (@C20@ < 20)
        {
'''+RST+'''            return;
        }
        AITACTICS_WalkCloseToUnit(pGame, pUnit, 8);
        return;
    }
    if (pCorpse)
    {
        if (AITHINK_GetSquaredDistance(pUnit, pCorpse) < 9 && CH(1))
        {
            GOTO
        }
        if (CH(4))
        {
            GOTO
        }
    }
    if (bCombat)
    {
        if (CH(0))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            IDLE(15);
        return;
    }
    if (CH(2))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    if (pCorpse && CH(3))
    {
        GOTO
    }
    IDLE(8);
'''.replace('GOTO','''AITACTICS_WalkToTargetUnitWithSteps(pGame, pUnit, pCorpse, 1);
            pAiControl->dwAiParam[0] = 2;
            pAiControl->dwAiParam[1] = pCorpse->dwUnitId;
            pAiControl->dwAiParam[2] = 0;
            return;'''),extra=ARGS+GETU+SQD+'int sub_00000001404A7920(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs);   // 0x00000001404A7920\n',axes=dict(SI=['__forceinline'],C20=['(int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100)','AI_RollPercentage(pUnit)','AI_RollUnitSeed(pUnit) % 100','(int)(AI_RollUnitSeed(pUnit) % 100)','(int)(AI_RollSeed(&pUnit->pSeed) % 100)','SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100)'],SW=['const int nState = pAiControl->dwAiParam[0];','int& nState = pAiControl->dwAiParam[0];']),needs='findcb walkaway walkclose walkfn walkf attack unitxy game useskill',limit=800)
SKA='''struct Record_1401B7560
{
    char unk0x00[0xA0];
    short nAuraState;                       // 0xA0
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
'''+SKR[SKR.index('inline int MONSTERS_GetComponent'):]
if W and W[0]=='1404A83D0':
    Q['unit']=Q['unit'].replace('    char unk0x00[0x1A];\n','    char unk0x00[0x12];\n    unsigned char nComponent10;             // 0x12\n    char unk0x13[0x1A - 0x13];\n')
SKA+='''__forceinline int SEED_RollMasked(D2SeedStrc* pSeed, unsigned int nMax)
{
    return AI_RollSeed(pSeed) & (nMax - 1);
}
'''
F('1404A83D0','AITHINK_Fn073_AbyssKnight: armours itself when hurt, strikes in combat, and otherwise casts, waits out its cast and closes in or circles.',['DCTAKMN','DCTAMKN','DCTANMK'],'''
    const int nLife = sub_0000000140281450(pUnit);
    if (pMonStatsTxt->nSkill[1] >= 0)
    {
        Record_1401B7560* pRecord = sub_000000014006CD90(pGame->nVersion, pMonStatsTxt->nSkill[1]);
        if (pRecord && pRecord->nAuraState >= 0 && !sub_000000014029D380(pUnit, pRecord->nAuraState) && nLife < PARAM(0) && CH(1))
        {
            '''+US(0,1,'nullptr',0)+'''
            return;
        }
    }
    if (bCombat)
    {
        if (CH(2))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            IDLE(PARAM(3));
        return;
    }
    if (nDistance < PARAM(4) && pAiControl->dwAiParam[0] <= 0)
        pAiControl->dwAiParam[0] = PARAM(5);
    if (pMonStatsTxt->nSkill[0] >= 0 && !pAiControl->dwAiParam[0] && MONSTERS_GetComponent(pUnit) < 4)
    {
        '''+US(0,0,'pTarget',0)+'''
        pAiControl->dwAiParam[0] = PARAM(5);
        return;
    }
    if (pAiControl->dwAiParam[0] > 0)
        --pAiControl->dwAiParam[0];
    if (CH(6))
    {
        @WT@
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    if (nDistance < PARAM(7))
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
        return;
    }
    IDLE(15);
''',extra=SKA,axes=dict(WT=['AITACTICS_SetAiParam(pUnit, 2, 0, AI_RollUnitSeed(pUnit) & 1 ? 7 : 6);','AITACTICS_SetAiParam(pUnit, 2, 0, 6 + ((AI_RollUnitSeed(pUnit) & 1) != 0));','AITACTICS_SetAiParam(pUnit, 2, 0, AI_RollUnitSeed(pUnit) % 2 ? 7 : 6);','AITACTICS_SetAiParam(pUnit, 2, 0, (AI_RollUnitSeed(pUnit) & 1) == 0 ? 6 : 7);','AITACTICS_SetAiParam(pUnit, 2, 0, SEED_RollMasked(&pUnit->pSeed, 2) + 6);']),needs='life attack walkf game useskill',limit=800)
F('1404A5C30','AITHINK_Fn064_SkeletonMage: keeps its distance from a target it can hit and shoots it; otherwise closes in or circles.',['YTANM','YTAMN','YTNAM'],'''
    D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &nDistance, nullptr);
    if (pSeen)
    {
        if (nDistance > PARAM(1) && CH(2))
        {
            AITACTICS_SetAiParam(pUnit, 0, 10, 0);
            AITACTICS_WalkToTargetSteps(pGame, pUnit, pSeen, (unsigned char)PARAM(1));
            return;
        }
        if (nDistance <= PARAM(3) && CH(4))
        {
            AITACTICS_SetAiParam(pUnit, 0, 25, 0);
            if (!AITACTICS_WalkAwayFromTarget(pGame, pUnit, pSeen, 5, 1))
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        if (nDistance < PARAM(5) && CH(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);
            return;
        }
    }
    if (nDistance > PARAM(1) && CH(2))
    {
        AITACTICS_SetAiParam(pUnit, 0, 10, 0);
        AITACTICS_WalkToTargetSteps(pGame, pUnit, pTarget, (unsigned char)PARAM(1));
        return;
    }
    if (CH(6))
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
        return;
    }
    IDLE(PARAM(7));
''',extra=STEPS,okx=lambda c:(c['SN']==0)==(c['S3']!=1),axes=dict(S3=S3,SI2=['__forceinline'],SN=SN),needs='selcol attack walkaway',limit=800)
