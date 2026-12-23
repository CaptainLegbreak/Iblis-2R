import sys; sys.path.insert(0,'/home/claude/s')
_c41=sys.argv; sys.argv=['f40.py','NONE']
exec(open('/home/claude/s/f/f40.py').read())
sys.argv=_c41; W=sys.argv[1:]
ARGS='''struct D2AiFindArgsStrc
{
    D2UnitStrc* pResult;                    // 0x00
    D2UnitStrc* pSecond;                    // 0x08
    char unk0x10[0x18 - 0x10];
    int nDistance;                          // 0x18
    int nSecondDistance;                    // 0x1C
    int nMaxDistance;                       // 0x20
    char unk0x24[0x30 - 0x24];
    int nLifePercent;                       // 0x30
    int nCount;                             // 0x34
    int nLife;                              // 0x38
    char unk0x3C[0x68 - 0x3C];
};
'''
F('1404A19D0','AITHINK_Fn049_ZakarumPriest: when hurt jumps past its target; heals its own kind, strikes in combat, and casts blizzard or lightning.',['CTAMKN','CTANMK','CTAMNK','CTAKMN'],'''
    const int nLife = sub_0000000140281450(pUnit);
    if (bCombat || AIUTIL_IsGettingHit(pUnit))
    {
        if (pMonStatsTxt->nSkill[2] >= 0 && nLife < 33 && pGame->frame > pAiControl->dwAiParam[0])
        {
            pAiControl->dwAiParam[0] = pGame->frame + 4 * PARAM(4);
            const int nX = CLIENTS_GetUnitX(pUnit);
            const int nY = CLIENTS_GetUnitY(pUnit);
            int nTargetX = CLIENTS_GetUnitX(pTarget);
            int nTargetY = CLIENTS_GetUnitY(pTarget);
            const int nShift = bCombat ? 2 : 0;
            nTargetX += (nTargetX - nX) << nShift;
            nTargetY += (nTargetY - nY) << nShift;
            if (sub_0000000140493780(pGame, pUnit, pMonStatsTxt->nSkill[2], nullptr, nTargetX, nTargetY))
            {
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[2], pMonStatsTxt->nSkill[2], nullptr, nTargetX, nTargetY);
                return;
            }
        }
        if (bCombat && CH(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
    }
    D2AiFindArgsStrc tArgs;
    tArgs.pResult = nullptr;
    tArgs.nCount = 0;
    tArgs.nLife = 0x7FFFFFFF;
    tArgs.nMaxDistance = PARAM(5) * PARAM(5);
    sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_00000001404A1820, 1);
    if (pMonStatsTxt->nSkill[0] >= 0 && tArgs.pResult && @CHF@ < 25)
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], tArgs.pResult, 0, 0);
        return;
    }
    if (!sub_0000000140282EB0((Unit*)pUnit, (Unit*)pTarget, 4))
    {
        if (CH(3))
        {
            if (pMonStatsTxt->nSkill[3] >= 0 && pGame->frame > pAiControl->dwAiParam[1] && CH(1))
            {
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[3], pMonStatsTxt->nSkill[3], pTarget, 0, 0);
                pAiControl->dwAiParam[1] = pGame->frame + PARAM(4);
                return;
            }
            if (pMonStatsTxt->nSkill[1] >= 0 && pGame->frame > pAiControl->dwAiParam[2] && CH(2))
            {
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pTarget, 0, 0);
                pAiControl->dwAiParam[2] = pGame->frame + 20;
                return;
            }
        }
    }
    else if (CH(0) && pMonStatsTxt->nSkill[3] >= 0 && pGame->frame > pAiControl->dwAiParam[1] && CH(1))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[3], pMonStatsTxt->nSkill[3], pTarget, 0, 0);
        pAiControl->dwAiParam[1] = pGame->frame + PARAM(4);
        return;
    }
    if (@CHF@ < 30)
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
    else
        IDLE(20);
''',extra=ARGS+'''int sub_00000001404A1820(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs);   // 0x00000001404A1820
struct Unit;
int sub_0000000140282EB0(Unit*, Unit*, int);   // 0x0000000140282EB0
''',needs='life hit place attack findcb unitxy game',limit=800)
STAT='''struct StatList;
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
@SI@ int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = (StatList*)pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, (nStat << 16) + nLayer, pRecord);
}
'''
QH2='''typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0
int sub_000000014040F770(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData);   // 0x000000014040F770
// iblis: differs the iterator hands every callback a third argument, which this one leaves unused
int sub_000000014040F7F0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData);   // 0x000000014040F7F0
// iblis: differs the iterator hands every callback a third argument, which this one leaves unused
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuest)
            return pQuestData;
    }
    return nullptr;
}
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}
inline D2UnitStrc* SUNIT_GetPlayerFor(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (pUnit->dwUnitType == 0)
        return pUnit;
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (!pOwner || pOwner->dwUnitType != 0)
        return nullptr;
    return pOwner;
}
inline void ACT2Q5_OnSummonerActivated(D2GameStrc* pGame, D2UnitStrc* pTarget)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 12);
    if (!pQuestData || pQuestData->bNotIntro != 1)
        return;
    if (!pQuestData->b21)
        pQuestData->b21 = 1;
    if (!pQuestData->fLastState)
        QUESTS_StateDebug(pQuestData, 1);
    if (pQuestData->nState >= 2)
        return;
@QO@    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014040F770);
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014040F7F0);
    D2UnitStrc* pPlayer = SUNIT_GetPlayerFor(pTarget);
    if (pPlayer && pPlayer->dwClassId == 7)
    {
        pPlayer->nSoundId = 0x41;
        pPlayer->pSoundSync = pPlayer;
        sub_00000001402AA2B0(pPlayer);
        pPlayer->dwFlags |= 0x400;
    }
}
'''
def US(m,k,t,xy=1): return 'AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[%d], pMonStatsTxt->nSkill[%d], %s, %s);'%(k,k,t,'nX, nY' if xy else '0, 0')
if W and W[0]=='1404A41A0':
    f24=open('/home/claude/s/f/f24.py').read()
    print([l for l in f24.splitlines() if 'bNotIntro' in l][:3],[l for l in f24.splitlines() if 'pLastQuest' in l][:2])
    if 'bNotIntro;' not in Q['game']:
        Q['game']='''struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x08 - 0x04];
    struct D2GameStrc* pGame;               // 0x08
    char unk0x10;                           // 0x10
    unsigned char bNotIntro;                // 0x11
    char unk0x12;                           // 0x12
    unsigned char nState;                   // 0x13
    unsigned char fLastState;               // 0x14
    char unk0x15[0x1C - 0x15];
    unsigned char nStatusFlags;             // 0x1C
    char unk0x1D[0x21 - 0x1D];
    unsigned char b21;                   // 0x21
    char unk0x22[0x310 - 0x22];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
'''+Q['game'].replace('    int frame;                              // 0x170\n','    int frame;                              // 0x170\n    char unk0x174[0x21D8 - 0x174];\n    D2QuestInfoStrc* pQuestControl;         // 0x21D8\n')
    Q['unit']=Q['unit'].replace('    char unk0x90[0x100 - 0x90];','    char unk0x90[0xB2 - 0x90];\n    unsigned short nSoundId;                  // 0xB2\n    char unk0xB4[0xB8 - 0xB4];\n    D2UnitStrc* pSoundSync;                     // 0xB8\n    char unk0xC0[0x100 - 0xC0];')
F('1404A41A0','AITHINK_Fn053_Summoner: starts its quest, backs off from a near target, and casts at whichever of fire and cold the target resists less.',['DTAMNK','DTAMKN','DTANMK','DTAKMN'],'''
    if (!pAiControl->dwAiParam[0])
    {
        ACT2Q5_OnSummonerActivated(pGame, pTarget);
        pAiControl->dwAiParam[0] = 1;
    }
    if (nDistance < 5 && CH(5))
        AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 6, 0);
@BC@
    const int nX = CLIENTS_GetUnitX(pTarget);
    const int nY = CLIENTS_GetUnitY(pTarget);
    if (CH(0))
    {
        if (pMonStatsTxt->nSkill[4] >= 0 && CH(1))
        {
            '''+US(0,4,'pTarget')+'''
            return;
        }
        int nSeenDistance;
        D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &nSeenDistance, nullptr);
        if (@CHF@ > PARAM(2))
            bUseCold = !bUseCold;
        if (bUseCold)
        {
            if (pMonStatsTxt->nSkill[1] >= 0 && pGame->frame > pAiControl->dwAiParam[1] && nDistance < PARAM(6))
            {
                pAiControl->dwAiParam[1] = pGame->frame + PARAM(3);
                '''+US(0,1,'pTarget')+'''
                return;
            }
            if (pMonStatsTxt->nSkill[0] >= 0 && pSeen && nDistance < PARAM(7))
            {
                '''+US(0,0,'pSeen')+'''
                return;
            }
        }
        if (pMonStatsTxt->nSkill[3] >= 0 && pGame->frame > pAiControl->dwAiParam[2])
        {
            pAiControl->dwAiParam[2] = pGame->frame + PARAM(4);
            '''+US(0,3,'pTarget')+'''
            return;
        }
        if (pMonStatsTxt->nSkill[2] >= 0 && pSeen && nDistance < PARAM(7))
        {
            '''+US(0,2,'pSeen')+'''
            return;
        }
        if (!bUseCold && pMonStatsTxt->nSkill[1] >= 0 && pGame->frame > pAiControl->dwAiParam[1] && nDistance < PARAM(6))
        {
            pAiControl->dwAiParam[1] = pGame->frame + PARAM(3);
            '''+US(0,1,'pTarget')+'''
            return;
        }
        if (pMonStatsTxt->nSkill[4] >= 0)
        {
            '''+US(0,4,'pTarget')+'''
            return;
        }
    }
    AITACTICS_WalkCloseToUnit(pGame, pUnit, 4);
''',extra=STAT+QH2,axes=dict(SI=['__forceinline'],QO=['    pQuestData->nState = 2;\n    pQuestData->nStatusFlags = 0;\n','    pQuestData->nStatusFlags = 0;\n    pQuestData->nState = 2;\n','    pQuestData->nStatusFlags = 0;\n    D2GameStrc* pQuestGame = pQuestData->pGame;\n    pQuestData->nState = 2;\n'],BC=['    int bUseCold = STATLIST_UnitGetStatValue(pTarget, 39, 0) >= STATLIST_UnitGetStatValue(pTarget, 43, 0);','    const int nFire = STATLIST_UnitGetStatValue(pTarget, 39, 0);\n    const int nCold = STATLIST_UnitGetStatValue(pTarget, 43, 0);\n    int bUseCold = nFire >= nCold;']),needs='selcol walkaway walkclose server unitxy useskill',limit=800)
F('1404A3B80','AITHINK_Fn052_FrogDemon: sinks when its target is far, comes up when it is near or time is up, and there spits, bites and strolls.',['DCTANMK','DCTAMNK','DCTANKM','DCTAKMN'],'''
    if (pAiControl->dwAiParam[2] == 0)
    {
        if (pMonStatsTxt->nSkill[0] >= 0 && nDistance > 12)
        {
            '''+US(0,0,'pTarget',0)+'''
            AITACTICS_Idle(pGame, pUnit, 8);
            pAiControl->dwAiParam[2] = 1;
            sub_000000014049A5E0(pGame, pUnit);
            return;
        }
        if (pMonStatsTxt->nSkill[1] >= 0 && sub_000000014049A820(pGame, pUnit))
        {
            '''+US(0,1,'pUnit',0)+'''
            pAiControl->dwAiParam[2] = 2;
            return;
        }
        const int nY = CLIENTS_GetUnitY(pUnit);
        const int nX = CLIENTS_GetUnitX(pUnit);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        if (!sub_00000001402AB0A0(pRoom, nX, nY, 0xC01))
            pAiControl->dwAiParam[2] = 2;
        IDLE(12);
        return;
    }
    if (pAiControl->dwAiParam[2] == 1)
    {
        if (pMonStatsTxt->nSkill[1] >= 0 && nDistance < PARAM(7) && sub_000000014049A820(pGame, pUnit))
        {
            '''+US(0,1,'pUnit',0)+'''
            pAiControl->dwAiParam[2] = 2;
            return;
        }
        if (pMonStatsTxt->nSkill[1] >= 0 && nDistance < 20 && pAiControl->dwAiParam[1] > 64 && sub_000000014049A820(pGame, pUnit))
        {
            '''+US(0,1,'pUnit',0)+'''
            pAiControl->dwAiParam[2] = 2;
            return;
        }
        sub_000000014049A5E0(pGame, pUnit);
        AITACTICS_Idle(pGame, pUnit, 24);
        ++pAiControl->dwAiParam[1];
        pAiControl->dwAiParam[2] = 1;
        return;
    }
    if (!pTarget)
    {
        AITACTICS_Idle(pGame, pUnit, 32);
        return;
    }
    if (bCombat)
    {
        if (CH(1))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        else if (CH(0))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else if (CH(2))
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
        else
            sub_000000014042C680((Game*)pGame, (Unit*)pUnit, PARAM(6));
        return;
    }
    if (nDistance < PARAM(5))
    {
        if (CH(4))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        else if (CH(3))
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
        else
            sub_000000014042C680((Game*)pGame, (Unit*)pUnit, PARAM(6));
        return;
    }
    if (CH(3))
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
        return;
    }
    AITACTICS_WalkToTargetUnitWithSteps(pGame, pUnit, pTarget, 4);
''',extra=FREE+'''void sub_000000014049A5E0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014049A5E0
int sub_000000014049A820(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014049A820
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
''',axes=dict(IF=['__forceinline']),needs='event game room attack wait2 walkfn unitxy useskill',limit=800)
SKR='''struct Record_1401B7560
{
    char unk0x00[0xA2];
    short nAuraState;                 // 0xA2
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nState);   // 0x000000014029D380
int sub_00000001404A8760(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs);   // 0x00000001404A8760
int sub_0000000140413030(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140413030
@SI@ int AITHINK_GetSquaredDistance(D2UnitStrc* pUnit, D2UnitStrc* pOther)
{
    const int nY = CLIENTS_GetUnitY(pOther);
    const int nX = CLIENTS_GetUnitX(pOther);
    return sub_0000000140413030(pUnit, nX, nY);
}
inline int MONSTERS_GetComponent(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return 0;
    return pUnit->pMonsterData->nComponent10;
}
'''
if W and W[0]=='1404A8910':
    Q['unit']=Q['unit'].replace('    char unk0x00[0x1A];\n','    char unk0x00[0x12];\n    unsigned char nComponent10;             // 0x12\n    char unk0x13[0x1A - 0x13];\n')
F('1404A8910','AITHINK_Fn074_OblivionKnight: curses a near target or hides behind its knights; from afar curses and casts its bolts and spirits.',['DTANMK','DTAMNK','DTANKM'],'''
    D2AiFindArgsStrc tArgs;
@AO@    sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_00000001404A8760, 1);
    D2UnitStrc* pKnight = tArgs.pResult;
    if (nDistance < PARAM(0))
    {
        if (pMonStatsTxt->nSkill[3] > 0)
        {
            Record_1401B7560* pRecord = sub_000000014006CD90(pGame->nVersion, pMonStatsTxt->nSkill[3]);
            if (pRecord && pRecord->nAuraState > 0 && !sub_000000014029D380(pTarget, pRecord->nAuraState))
            {
                '''+US(0,3,'pTarget',0)+'''
                pAiControl->dwAiParam[0] = pGame->frame + PARAM(2);
                return;
            }
        }
        if (pKnight && AITHINK_GetSquaredDistance(pKnight, pTarget) > nDistance * nDistance && sub_000000014042C800(pGame, pUnit, pKnight, 2, 0, 0, 1, 4))
            return;
        AITACTICS_SetAiParam(pUnit, 2, 50, 0);
        if (AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 10, 1))
            return;
        if (pMonStatsTxt->nSkill[2] >= 0)
        {
            '''+US(0,2,'pTarget',0)+'''
            return;
        }
    }
    int nSeenDistance;
    D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &nSeenDistance, nullptr);
    if (pSeen && nSeenDistance < PARAM(1))
    {
        if (pMonStatsTxt->nSkill[5] > 0 && pGame->frame > pAiControl->dwAiParam[0] && CH(3))
        {
            '''+US(0,5,'pTarget',0)+'''
            pAiControl->dwAiParam[0] = pGame->frame + PARAM(2);
            return;
        }
        if (CH(4))
        {
            if (pMonStatsTxt->nSkill[2] >= 0 && CH(5))
            {
                '''+US(0,2,'pSeen',0)+'''
                return;
            }
            if (pMonStatsTxt->nSkill[0] >= 0 && MONSTERS_GetComponent(pUnit) < 4)
            {
                '''+US(0,0,'pSeen',0)+'''
                return;
            }
        }
    }
    if (nDistance > PARAM(7) && CH(6))
    {
        sub_000000014042D400(pGame, pUnit, pTarget, 6, 0);
        return;
    }
    if (@CHF@ < 70)
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
        return;
    }
    IDLE(10);
''',extra=ARGS+FARTGT+SKR,axes=dict(SI=['__forceinline'],AO=[''.join('    tArgs.%s;\n'%x for x in o) for o in (
  ('pResult = nullptr', 'pSecond = nullptr', 'nDistance = 0x7FFFFFFF', 'nSecondDistance = 0x7FFFFFFF', 'nMaxDistance = 2500'),
 ('pResult = nullptr', 'pSecond = nullptr', 'nDistance = 0x7FFFFFFF', 'nMaxDistance = 2500', 'nSecondDistance = 0x7FFFFFFF'),
 ('pResult = nullptr', 'pSecond = nullptr', 'nSecondDistance = 0x7FFFFFFF', 'nDistance = 0x7FFFFFFF', 'nMaxDistance = 2500'),
 ('pResult = nullptr', 'pSecond = nullptr', 'nSecondDistance = 0x7FFFFFFF', 'nMaxDistance = 2500', 'nDistance = 0x7FFFFFFF'),
 ('pResult = nullptr', 'pSecond = nullptr', 'nMaxDistance = 2500', 'nDistance = 0x7FFFFFFF', 'nSecondDistance = 0x7FFFFFFF'),
 ('pResult = nullptr', 'pSecond = nullptr', 'nMaxDistance = 2500', 'nSecondDistance = 0x7FFFFFFF', 'nDistance = 0x7FFFFFFF'),
 ('pSecond = nullptr', 'pResult = nullptr', 'nDistance = 0x7FFFFFFF', 'nSecondDistance = 0x7FFFFFFF', 'nMaxDistance = 2500'),
 ('pSecond = nullptr', 'pResult = nullptr', 'nSecondDistance = 0x7FFFFFFF', 'nDistance = 0x7FFFFFFF', 'nMaxDistance = 2500'))]),needs='findcb selcol walkaway unitxy game useskill',limit=800)
