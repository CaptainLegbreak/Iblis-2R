import sys; sys.path.insert(0,'/home/claude/s')
_c44=sys.argv; sys.argv=['f43.py','NONE']
exec(open('/home/claude/s/f/f43.py').read())
sys.argv=_c44; W=sys.argv[1:]
if W and W[0]=='1404A6390' and 'nTypeFlags' in Q['unit']: pass
SHAM2='''struct D2FetishShamanArgsStrc
{
    D2UnitStrc* pClosestDeadTarget;         // 0x00
    D2UnitStrc* pClosestAliveTarget;        // 0x08
    char unk0x10[0x18 - 0x10];
    int nDeadDistance;                      // 0x18
    int nAliveDistance;                     // 0x1C
    int nMaxDistance;                       // 0x20
    char unk0x24[0x28 - 0x24];
    int nHealCapability;                    // 0x28
    char unk0x2C[0x34 - 0x2C];
    int nAliveTargets;                      // 0x34
    char unk0x38[0x68 - 0x38];
};
int sub_00000001404A6140(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2FetishShamanArgsStrc* pArgs);   // 0x00000001404A6140
bool sub_0000000140280D90(D2UnitStrc* pUnit);   // 0x0000000140280D90
void sub_0000000140494AD0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, void* pContext, void* pfnCallback);   // 0x0000000140494AD0
int sub_000000014042C2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, unsigned long long pTarget);   // 0x000000014042C2B0
inline void AIUTIL_FindBossTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback)
{
    sub_0000000140494AD0(pGame, pUnit, nullptr, pContext, pfnCallback);
}
inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitId : -1;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}
'''+FARTGT
F('1404A6390','AITHINK_Fn065_FetishShaman: burns a target within its skill level and sets its band on it, raises its dead, and otherwise circles.',['DTAMN','DTANM','DTMAN'],'''
    D2SkillStrc* pSkill;
    int nSkillLevel;
    if (pMonStatsTxt->nSkill[0] < 0 || !(pSkill = SKILLS_GetSkillById(pUnit, pMonStatsTxt->nSkill[0], -1)) || (nSkillLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1)) <= 0)
        nSkillLevel = 1;
    if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < nSkillLevel && !STATES_CheckState(pUnit, 12))
    {
        AiCommand tCommand;
        tCommand.nCommand = 1;
        tCommand.y = UNITS_GetUnitId(pTarget);
        tCommand.nTargetType = UNITS_GetUnitType(pTarget);
        sub_00000001403399D0(pGame, pUnit, &tCommand);
        '''+US(0,0,'pTarget',0)+'''
        return;
    }
    if (STATES_CheckState(pUnit, 12))
        sub_000000014029D1C0(pUnit, 12, 0);
    D2FetishShamanArgsStrc tArgs;
@FA@
    if (sub_0000000140280D90(pUnit))
    {
        tArgs.nHealCapability = tArgs.nHealCapability ? tArgs.nHealCapability : 1;
        AIUTIL_FindBossTarget(pGame, pUnit, &tArgs, (void*)sub_00000001404A6140);
    }
    else
        sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_00000001404A6140, 1);
    D2UnitStrc* pDeadTarget = tArgs.pClosestDeadTarget;
    if (pDeadTarget && CH(0) && sub_0000000140493780(pGame, pUnit, pMonStatsTxt->nSkill[2], pDeadTarget, 0, 0))
    {
        AiCommand tCommand;
        tCommand.nCommand = 10;
        tCommand.y = pDeadTarget->dwUnitId;
        tCommand.nTargetType = 1;
        sub_00000001403399D0(pGame, pUnit, &tCommand);
        if (tArgs.nDeadDistance > PARAM(2))
            sub_000000014042D400(pGame, pUnit, pDeadTarget, 10, 0);
        else
            sub_000000014042C2B0(pGame, pUnit, pMonStatsTxt->nSkill[2], (unsigned long long)pDeadTarget);
        return;
    }
    if (CH(3))
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
        return;
    }
    IDLE(10);
''',extra=SHAM2+'void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0\n',PRE=(H_STATE,MEGA),axes=dict(FA=[''.join('    tArgs.%s;\n'%x for x in o) for o in (
 ('pClosestDeadTarget = nullptr','nDeadDistance = 0x7FFFFFFF','nMaxDistance = PARAM(4) * PARAM(4)','pClosestAliveTarget = nullptr','nAliveDistance = 0x7FFFFFFF','nAliveTargets = 0','nHealCapability = PARAM(1)'),
 ('pClosestDeadTarget = nullptr','pClosestAliveTarget = nullptr','nDeadDistance = 0x7FFFFFFF','nAliveDistance = 0x7FFFFFFF','nMaxDistance = PARAM(4) * PARAM(4)','nHealCapability = PARAM(1)','nAliveTargets = 0'),
 ('nDeadDistance = 0x7FFFFFFF','pClosestDeadTarget = nullptr','pClosestAliveTarget = nullptr','nAliveDistance = 0x7FFFFFFF','nMaxDistance = PARAM(4) * PARAM(4)','nHealCapability = PARAM(1)','nAliveTargets = 0'))]),needs='useskill skillrec states tables command cmdset findcb place game',limit=800)
MEPH='''struct Unit;
int sub_0000000140282EB0(Unit*, Unit*, int);   // 0x0000000140282EB0
int sub_000000014042D400(void* pGame, void* pSource, D2UnitStrc* pUnit, unsigned char nFlag, unsigned short nArg5);   // 0x000000014042D400
D2UnitStrc* sub_00000001404A2210(D2GameStrc* pGame, D2UnitStrc* pUnit, D2MonStatsTxt* pMonStatsTxt, D2UnitStrc* pTarget, unsigned char nDifficulty);   // 0x00000001404A2210
inline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}
'''
MBODY='''
    const int nLife = sub_0000000140281450(pUnit);
    int nInjury = (100 - nLife) / 5;
    if (nInjury < 0)
        nInjury = 0;
    int nState = pAiControl->dwAiParam[2];
@XO@    switch (nState)
    {
    case 0:
        nState = 4;
        IDLE(5);
        break;
    case 1:
        nState = 0;
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        if (AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 8, 1))
            break;
@C1@    case 2:
        if (--pAiControl->dwAiParam[0] == 0)
            nState = 0;
        if (pAiControl->dwAiParam[1])
        {
            ++pAiControl->dwAiParam[1];
            pTarget = sub_00000001404A2210(pGame, pUnit, pMonStatsTxt, pTarget, nDifficulty);
            int nCount = 0;
            for (int i = 0; i < 8; ++i)
            {
                if (pMonStatsTxt->nSkill[i] < 0)
                    break;
                ++nCount;
            }
            if (nCount > 0)
            {
                const int nPercent = 100 / nCount;
                const int nRoll = @CHF@;
                int bBlocked = 0;
                if (nDifficulty > 0 && pTarget && sub_0000000140282EB0((Unit*)pUnit, (Unit*)pTarget, 4))
                    bBlocked = 1;
                if (nDifficulty > 0 && (bBlocked || nDistance > 30))
                    '''+US(0,5,'pTarget',0)+'''
                else if (nDistance < 15 && nRoll < nPercent && nDifficulty > 0)
                    '''+US(0,4,'pTarget',0)+'''
                else if (nRoll < 2 * nPercent)
                    '''+US(0,3,'pTarget',0)+'''
                else if (nRoll < 3 * nPercent)
                    '''+US(0,1,'pTarget',0)+'''
                else
                    '''+US(0,0,'pTarget',0)+'''
            }
            else
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 6);
            if (@CHF@ < 50 - nInjury)
                pAiControl->dwAiParam[1] = 0;
        }
        else
        {
            pAiControl->dwAiParam[1] = 2;
            if (!AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 1))
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 12);
        }
        break;
    case 3:
        nState = 0;
        if (@CHF@ < nInjury + 80)
        {
            if (@CHF@ < 80 - nInjury)
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            else
                '''+US(0,2,'pTarget',0)+'''
        }
        else
        {
            AITACTICS_SetAiParam(pUnit, 0, 50, 0);
            if (!AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 1))
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 12);
        }
        break;
    case 4:
        nState = 0;
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        if (!sub_000000014042D400(pGame, pUnit, pTarget, 6, 0))
        {
            D2GAME_EVENTS_Delete(pGame, pUnit, 2);
            if (!sub_000000014042D620(pGame, pUnit, pTarget, 2, 12, 6))
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 12);
        }
        break;
    default:
    Fallback:
        nState = 0;
        if (@CHF@ < 65)
        {
            if (@CHF@ < 65 || nDistance > 5)
                AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
            else
            {
                AITACTICS_SetAiParam(pUnit, 0, 0, 4);
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
            }
        }
        else
            IDLE(10);
        break;
    }
    pAiControl->dwAiParam[2] = nState;
'''
C1X=['','        if (bCombat)\n        {\n            %s\n            break;\n        }\n'%US(0,2,'pTarget',0)]
MAX_={'XO': ['    if (bCombat)\n    {\n        nState = 3;\n        if (@CHF@ <= PARAM(0))\n        {\n            nState = 2;\n            pAiControl->dwAiParam[0] = @R33@;\n        }\n    }\n    else\n    {\n        if (nDistance <= 20)\n        {\n            if (nState == 0)\n            {\n                if (nLife <= 20 && nDistance < 5 && @CHF@ < 40)\n                    nState = 1;\n                else if (@CHF@ < nInjury + 50)\n                {\n                    nState = 2;\n                    pAiControl->dwAiParam[0] = @R33@;\n                }\n                else\n                    goto Fallback;\n            }\n        }\n        else\n            nState = 4;\n    }\n', '    if (bCombat && @CHF@ > PARAM(0))\n        nState = 3;\n    else if (bCombat)\n    {\n        nState = 2;\n        pAiControl->dwAiParam[0] = @R33@;\n    }\n    else if (nDistance > 20)\n        nState = 4;\n    else\n    {\n        if (nState == 0)\n        {\n            if (nLife <= 20 && nDistance < 5 && @CHF@ < 40)\n                nState = 1;\n            else if (@CHF@ < nInjury + 50)\n            {\n                nState = 2;\n                pAiControl->dwAiParam[0] = @R33@;\n            }\n            else\n                goto Fallback;\n        }\n    }\n', '    if (bCombat && @CHF@ <= PARAM(0))\n    {\n        nState = 2;\n        pAiControl->dwAiParam[0] = @R33@;\n    }\n    else if (bCombat)\n        nState = 3;\n    else if (nDistance > 20)\n        nState = 4;\n    else\n    {\n        if (nState == 0)\n        {\n            if (nLife <= 20 && nDistance < 5 && @CHF@ < 40)\n                nState = 1;\n            else if (@CHF@ < nInjury + 50)\n            {\n                nState = 2;\n                pAiControl->dwAiParam[0] = @R33@;\n            }\n            else\n                goto Fallback;\n        }\n    }\n', '    if (bCombat && @CHF@ > PARAM(0))\n        nState = 3;\n    else if (bCombat)\n    {\n        nState = 2;\n        pAiControl->dwAiParam[0] = @R33@;\n    }\n    else if (nDistance > 20)\n        nState = 4;\n    else\n    {\n        if (nState == 0)\n        {\n            if (nLife <= 20 && nDistance < 5 && @CHF@ < 40)\n                nState = 1;\n            else if (@CHF@ < nInjury + 50)\n            {\n                nState = 2;\n                pAiControl->dwAiParam[0] = @R33@;\n            }\n            else\n                goto Fallback;\n        }\n    }\n', '    if (bCombat && @CHF@ <= PARAM(0))\n    {\n        nState = 2;\n        pAiControl->dwAiParam[0] = @R33@;\n    }\n    else if (bCombat)\n        nState = 3;\n    else if (nDistance > 20)\n        nState = 4;\n    else\n    {\n        if (nState == 0)\n        {\n            if (nLife <= 20 && nDistance < 5 && @CHF@ < 40)\n                nState = 1;\n            else if (@CHF@ < nInjury + 50)\n            {\n                nState = 2;\n                pAiControl->dwAiParam[0] = @R33@;\n            }\n            else\n                goto Fallback;\n        }\n    }\n', '    if (bCombat)\n    {\n        if (@CHF@ > PARAM(0))\n            nState = 3;\n        else\n        {\n            nState = 2;\n            pAiControl->dwAiParam[0] = @R33@;\n        }\n    }\n    else\n    {\n        nState = pAiControl->dwAiParam[2];\n        if (nDistance > 20)\n            nState = 4;\n        else if (nState == 0)\n        {\n            if (nLife <= 20 && nDistance < 5 && @CHF@ < 40)\n                nState = 1;\n            else if (@CHF@ < nInjury + 50)\n            {\n                nState = 2;\n                pAiControl->dwAiParam[0] = @R33@;\n            }\n            else\n                goto Fallback;\n        }\n    }\n', '    if (bCombat)\n    {\n        if (@CHF@ <= PARAM(0))\n        {\n            nState = 2;\n            pAiControl->dwAiParam[0] = @R33@;\n        }\n        else\n            nState = 3;\n    }\n    else\n    {\n        nState = pAiControl->dwAiParam[2];\n        if (nDistance > 20)\n            nState = 4;\n        else if (nState == 0)\n        {\n            if (nLife <= 20 && nDistance < 5 && @CHF@ < 40)\n                nState = 1;\n            else if (@CHF@ < nInjury + 50)\n            {\n                nState = 2;\n                pAiControl->dwAiParam[0] = @R33@;\n            }\n            else\n                goto Fallback;\n        }\n    }\n']}
R33H="""inline int SEED_RollRange(D2SeedStrc* pSeed, int nMin, int nMax)
{
    return nMin < nMax ? nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin) : nMin;
}
inline int SEED_RollRange2(D2SeedStrc* pSeed, int nMin, int nMax)
{
    if (nMax <= nMin)
        return nMin;
    return nMin + SEED_RollLimitedRandomNumber(pSeed, nMax - nMin);
}
"""
MAX_['R33']=['SEED_RollRange(pSeed, 3, 6)','SEED_RollRange2(pSeed, 3, 6)','SEED_RollRange(&pUnit->pSeed, 3, 6)','SEED_RollRange2(&pUnit->pSeed, 3, 6)']
F('1404A2390','AITHINK_Fn050_Mephisto: goes by a state that it keeps: rests, backs off, casts for a while by how many skills it has, strikes, or chases.',['DCTANKM','DCTAKMN','DCTKMAN','DCTAMNK'],MBODY,extra=R33H+MEPH,okx=lambda c:c['PS']==1 or c['R33'] in(2,3),axes=dict(MAX_,C1=C1X[:1]),needs='life walkclose walkaway attack walkf game useskill escape event',limit=800)

UBER="""struct D2UbersArgsStrc
{
    unsigned char bUberMephisto;            // 0x00
    unsigned char bUberDiablo;              // 0x01
    unsigned char bUberBaal;                // 0x02
    int nDiabloMinions;                     // 0x04
    int nBaalMinions;                       // 0x08
    int nDiabloSpawners;                    // 0x0C
    int nOthers;                            // 0x10
    int nDistance;                          // 0x14
    char unk0x18[0x68 - 0x18];
};
int sub_00000001404155A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UbersArgsStrc* pArgs);   // 0x00000001404155A0
D2UnitStrc* sub_00000001404A2E60(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001404A2E60
// iblis: differs the game under the type name this unit uses
void sub_00000001404A2CA0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pSource);   // 0x00000001404A2CA0
"""
PREU="""    const int nLife = sub_0000000140281450(pUnit);
    int nInjury = (100 - nLife) / 5;
    if (nInjury < 0)
        nInjury = 0;
    int nState = pAiControl->dwAiParam[2];
    D2UbersArgsStrc tArgs;
    tArgs.bUberMephisto = 0;
    tArgs.bUberDiablo = 0;
    tArgs.bUberBaal = 0;
    tArgs.nDiabloMinions = 0;
    tArgs.nBaalMinions = 0;
    tArgs.nDiabloSpawners = 0;
    tArgs.nOthers = 0;
    tArgs.nDistance = 0x7FFFFFFF;
    sub_0000000140414A50(pGame, pTarget ? pTarget : pUnit, &tArgs, (void*)sub_00000001404155A0, 1);
    int bOthers = tArgs.bUberDiablo || tArgs.bUberBaal;
    if (!bOthers && pTarget)
    {
        D2UbersArgsStrc tOwnArgs;
        tOwnArgs.bUberMephisto = 0;
        tOwnArgs.bUberDiablo = 0;
        tOwnArgs.bUberBaal = 0;
        tOwnArgs.nDiabloMinions = 0;
        tOwnArgs.nBaalMinions = 0;
        tOwnArgs.nDiabloSpawners = 0;
        tOwnArgs.nOthers = 0;
        sub_0000000140414A50(pGame, pUnit, &tOwnArgs, (void*)sub_00000001404155A0, 1);
        bOthers = tOwnArgs.bUberDiablo || tOwnArgs.bUberBaal;
    }
    if (!bOthers && tArgs.nBaalMinions < 30 || tArgs.nBaalMinions < 15)
        sub_00000001404A2CA0(pGame, pUnit, sub_00000001404A2E60(pGame, pUnit));
"""
_c=MBODY[:MBODY.index('@XO@')]
F('1404A30D0','AITHINK_Fn148_UberMephisto: as Mephisto, and calls up minions while its brothers are away or few are about.',['DCTANMK','DTCANMK','DCTANKM','DTANMKC','DTANKMC','CDTANMK','TDCANMK','DTACNMK','DZTANMK','DTANMKZ','KDCTANM','DKCTANM','DCKTANM','DTKANMC'],PREU+MBODY[len(_c):],extra=R33H+MEPH+UBER,okx=lambda c:c['PS']==1 or c['R33'] in(2,3),axes=dict(MAX_,C1=C1X[:1]),needs='findcb life walkclose walkaway attack walkf game useskill escape event',limit=800)
HP="""struct Record_1400DD730
{
    char unk0x00[0xBC];
    int nRangeCalc;                         // 0xBC
};
Record_1400DD730* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
int MISSILE_EvaluateMissileFormula(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x00000001402C1B20
inline D2DifficultyLevelsTxt* DATATBLS_GetDifficultyLevelsTxtRecord(unsigned char nVersion, unsigned char nDifficulty)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    @IX@
    if (nIndex >= pDataTables->nDifficultyLevelsTxtRecordCount - 1)
        nIndex = pDataTables->nDifficultyLevelsTxtRecordCount - 1;
    return &pDataTables->pDifficultyLevelsTxt[nIndex];
}
inline int MISSILE_GetRangeForMonster(unsigned char nVersion, unsigned char nDifficulty, D2UnitStrc* pUnit, Record_1400DD730* pRecord, @MI@)
{
    D2DifficultyLevelsTxt* pLevels = DATATBLS_GetDifficultyLevelsTxtRecord(nVersion, nDifficulty);
@LX@
}
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
extern const D2CoordStrc g_aHighPriestSkillOffsets[4];   // 0x0000000141734150
struct D2AiFindArgsStrc;
void sub_00000001404AA440();   // 0x00000001404AA440
// iblis: differs only its address is taken here
"""
if W and W[0]=='1404AA540':
    Q['mon']=Q['mon'].replace('    char unk0x00[0x90];\n    short wAiParam','    char unk0x00[0x70];\n    short wMissiles[8];                     // 0x70\n    char unk0x80[0x90 - 0x80];\n    short wAiParam')
    if 'wMissiles' not in Q['mon']: print(Q['mon'][:600])
    Q['tables']='''struct D2DifficultyLevelsTxt
{
    char unk0x00[0x0C];
    int nMonsterSkillBonus;                 // 0x0C
    char unk0x10[0x84 - 0x10];
};
'''+Q['tables'].replace('    int* pLimit_1500;                       // 0x1500\n','    int* pLimit_1500;                       // 0x1500\n    char unk0x1508[0x1518 - 0x1508];\n    D2DifficultyLevelsTxt* pDifficultyLevelsTxt; // 0x1518\n    int nDifficultyLevelsTxtRecordCount;    // 0x1520\n')
F('1404AA540','AITHINK_Fn085_HighPriest: in turns strikes, heals its own, rains blows on its target from afar, shoots and moves about.',['DCTAMNK','CDTAMNK','CDTANMK'],"""
    if (!pAiControl->dwAiParam[0])
    {
        if (bCombat)
        {
            if (CH(0))
            {
                pAiControl->dwAiParam[0] = 1;
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                return;
            }
            AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 6, 1);
            return;
        }
        if (pMonStatsTxt->nSkill[1] >= 0 && pGame->frame > pAiControl->dwAiParam[1] && CH(1))
        {
            D2AiFindArgsStrc tArgs;
            tArgs.pResult = nullptr;
@HA@            sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_00000001404AA440, 1);
            if (tArgs.pResult)
            {
                pAiControl->dwAiParam[1] = PARAM(2) + pGame->frame;
                """+US(0,1,'tArgs.pResult',0)+"""
                return;
            }
        }
        if (pMonStatsTxt->nSkill[0] >= 0 && pGame->frame > pAiControl->dwAiParam[1] && nDistance < PARAM(7) && CH(3))
        {
            const int nIndex = AI_RollUnitSeed(pUnit) & 3;
            const int nX = CLIENTS_GetUnitX(pTarget) + g_aHighPriestSkillOffsets[nIndex].nX;
            const int nY = CLIENTS_GetUnitY(pTarget) + g_aHighPriestSkillOffsets[nIndex].nY;
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, nX, nY);
            pAiControl->dwAiParam[1] = pGame->frame + 100;
            return;
        }
        if (PARAM(4) > 0 && pMonStatsTxt->wMissiles[2] > 0)
        {
            Record_1400DD730* pMissilesTxtRecord = sub_00000001400DD730(pGame->nVersion, pMonStatsTxt->wMissiles[2]);
            if (pMissilesTxtRecord && nDistance < MISSILE_GetRangeForMonster(pGame->nVersion, nDifficulty, pUnit, pMissilesTxtRecord, @MA@) - 2 && CH(4))
            {
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 8, pTarget);
                return;
            }
        }
        if (@CHF@ < 80)
        {
            if (nDistance > PARAM(7))
            {
                AITACTICS_WalkToTargetUnitWithSteps(pGame, pUnit, pTarget, 6);
                return;
            }
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
            return;
        }
    }
    pAiControl->dwAiParam[0] = 1;
    if (bCombat)
    {
        if (CH(6))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 8, pTarget);
            return;
        }
        if (CH(5))
        {
            AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 6, 1);
            pAiControl->dwAiParam[0] = 0;
            return;
        }
        if (@CHF@ < 90)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        IDLE(10);
        return;
    }
    if (nDistance < 6 && CH(6))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 8, pTarget);
        return;
    }
    if (CH(5))
    {
        pAiControl->dwAiParam[0] = 0;
        IDLE(10);
        return;
    }
    if (@CHF@ < 70)
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    AITACTICS_WalkCloseToUnit(pGame, pUnit, 12);
""",extra=ARGS+HP,okx=lambda c:c['MI']==c['MA']==c['MR'],axes=dict(HA=['            tArgs.nLife = 75;\n            tArgs.nMaxDistance = 2500;\n','            tArgs.nMaxDistance = 2500;\n            tArgs.nLife = 75;\n'],IX=['int nIndex = 0;\n    if (nDifficulty)\n        nIndex = nDifficulty;','int nIndex = !nDifficulty ? 0 : nDifficulty;','int nIndex = nDifficulty > 0 ? nDifficulty : 0;'],MI=['D2MonStatsTxt* pMonStatsTxt','int nMissileId'],MR=['pMonStatsTxt->wMissiles[2]','nMissileId'],MA=['pMonStatsTxt','pMonStatsTxt->wMissiles[2]'],LX=['    return MISSILE_EvaluateMissileFormula(nVersion, nullptr, pUnit, pRecord->nRangeCalc, @MR@, (pLevels ? pLevels->nMonsterSkillBonus : 0) + 1);','    const int nLevel = (pLevels ? pLevels->nMonsterSkillBonus : 0) + 1;\n    return MISSILE_EvaluateMissileFormula(nVersion, nullptr, pUnit, pRecord->nRangeCalc, @MR@, nLevel);','    int nLevel = pLevels ? pLevels->nMonsterSkillBonus : 0;\n    ++nLevel;\n    return MISSILE_EvaluateMissileFormula(nVersion, nullptr, pUnit, pRecord->nRangeCalc, @MR@, nLevel);']),needs='findcb walkfn walkclose walkaway attack walkf unitxy game useskill tables',limit=800)
