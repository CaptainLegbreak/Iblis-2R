import sys; sys.path.insert(0,'/home/claude/s')
_c47=sys.argv; sys.argv=['f46.py','NONE']
exec(open('/home/claude/s/f/f46.py').read())
sys.argv=_c47; W=sys.argv[1:]
QUESTST='''struct D2QuestDataStrc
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
    char unk0x1D[0x20 - 0x1D];
    char aQuestDataEx[0x11];                // 0x20
    unsigned char bStatusIterated;          // 0x31
    char unk0x32[0x270 - 0x32];
    void* pCallback[4];                     // 0x270
    char unk0x290[0x310 - 0x290];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
'''
ITER='''typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0
'''
GETQ=QH2[QH2.index('inline D2QuestDataStrc* QUESTS_GetQuestData'):QH2.index('inline D2UnitStrc* AIGENERAL_GetMinionOwner')].replace('inline D2Quest','@GQ@ D2Quest')
def quests(): Q['game']=QUESTST+Q['game'].replace('    int frame;                              // 0x170\n','    int frame;                              // 0x170\n    char unk0x174[0x21D8 - 0x174];\n    D2QuestInfoStrc* pQuestControl;         // 0x21D8\n')
FA='''struct D2AiFindArgsStrc
{
    D2UnitStrc* pResult;                    // 0x00
    D2UnitStrc* pSecond;                    // 0x08
    char unk0x10[0x18 - 0x10];
    int nDistance;                          // 0x18
    int nSecondDistance;                    // 0x1C
    int nMaxDistance;                       // 0x20
    char unk0x24[0x28 - 0x24];
%s    int nCount;                             // 0x34
    int nLife;                              // 0x38
    char unk0x3C[0x68 - 0x3C];
};
'''
USES='''struct Record_14006CAE0;
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
@IU@ int AIUTIL_CheckIfMonsterUsesSkill(D2UnitStrc* pUnit, @SK@ nSkillId)
{
    if (pUnit->dwUnitType != 1)
        return 0;
    D2MonStatsTxt* pMonStatsTxt = (D2MonStatsTxt*)sub_000000014006CAE0(pUnit->nVersion, pUnit->dwClassId);
    if (!pMonStatsTxt)
        return 0;
    for (int i = 0; i < 8; ++i)
    {
        if (pMonStatsTxt->nSkill[i] == nSkillId)
            return 1;
    }
    return 0;
}
'''
if W and W[0]=='1404ADDC0':
    quests()
    Q['unit']=Q['unit'].replace('    char unk0x90[0x100 - 0x90];','    char unk0x90[0xF0 - 0x90];\n    int nLastAttackerType;                                // 0xF0\n    int nLastAttackerId;                                // 0xF4\n    char unk0xF8[0x100 - 0xF8];').replace('    char unk0x1C[0x38 - 0x1C];','    char unk0x1C[0x2A - 0x1C];\n    short nBaseClassId;                     // 0x2A\n    char unk0x2C[0x38 - 0x2C];')
F('1404ADDC0','AITHINK_Fn120_Overseer: rallies its band when struck, strikes in combat, heals or whips its minions, and keeps its distance while it has any.',['DCTAMKN','DCTANMK','DCTAMNK','DCTANKM'],'''
    ACT5Q1_OnSiegeBossActivated(pGame, pUnit);
    D2UnitStrc* pMinion = AITACTICS_GetTargetMinion(pGame, pUnit);
    if (pMonStatsTxt->nSkill[0] >= 0 && AIUTIL_IsGettingHit(pUnit) && pGame->frame > pAiControl->dwAiParam[0] && pMinion && AIUTIL_CheckIfMonsterUsesSkill(pUnit, pMonStatsTxt->nSkill[0]))
    {
        '''+US(0,0,'pMinion',0)+'''
        pAiControl->dwAiParam[0] = pGame->frame + PARAM(0);
        return;
    }
    if (bCombat && CH(5))
    {
        if (CH(6))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        else
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    D2AiFindArgsStrc tArgs;
@AG@    sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_00000001404ADB40, 1);
    D2UnitStrc* pHealTarget = tArgs.pResult;
    D2UnitStrc* pDistantTarget = tArgs.pSecond;
    const int nMinions = tArgs.nCount;
    if (pMonStatsTxt->nSkill[1] >= 0 && pHealTarget && CH(1) && AIUTIL_CheckIfMonsterUsesSkill(pUnit, pMonStatsTxt->nSkill[1]))
    {
        '''+US(0,1,'pHealTarget',0)+'''
        return;
    }
    if (pMonStatsTxt->nSkill[2] && pDistantTarget && CH(2) && STATLIST_GetUnitAlignment(pUnit) != 2 && AIUTIL_CheckIfMonsterUsesSkill(pUnit, pMonStatsTxt->nSkill[2]))
    {
        '''+US(0,2,'pDistantTarget',0)+'''
        return;
    }
    if (nMinions)
    {
        if (nDistance < PARAM(3) - PARAM(4))
        {
            sub_000000014042CD00(pGame, pUnit, pTarget, (unsigned char)PARAM(3) - nDistance, 0);
            return;
        }
        if (nDistance > PARAM(4) + PARAM(3))
        {
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
            return;
        }
        if (@CHF@ < 50)
        {
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 5, 0);
            return;
        }
        IDLE(10);
        return;
    }
    if (@CHF@ < 60)
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    IDLE(10);
''',extra=FA%'''    int nMaxSecondDistance;                 // 0x28
    char unk0x2C[0x30 - 0x2C];
    int nLifePercent;                       // 0x30
'''+ITER+USES+'''int sub_00000001403863E0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403863E0
// iblis: differs the iterator hands every callback a third argument, which this one leaves unused
int sub_0000000140379B10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bCheckHostile);   // 0x0000000140379B10
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
int sub_000000014042CD00(void* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps, int nFlag);   // 0x000000014042CD00
int sub_00000001404ADB40(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs);   // 0x00000001404ADB40
'''+GETQ+'''inline int MONSTERUNIQUE_GetBossHcIdx(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return -1;
    return pUnit->pMonsterData->nBaseClassId;
}
inline void ACT5Q1_OnSiegeBossActivated(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 31);
    if (!pQuestData || !pQuestData->bNotIntro || pQuestData->nState >= 2 || MONSTERUNIQUE_GetBossHcIdx(pUnit) != 42)
        return;
@QO@    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403863E0);
}
inline D2UnitStrc* SUNIT_GetLastAttacker(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!(pUnit->secondaryFlags & 0x20000))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->nLastAttackerType, pUnit->nLastAttackerId);
}
@IU@ D2UnitStrc* AITACTICS_GetTargetMinion(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = SUNIT_GetLastAttacker(pGame, pUnit);
    if (!pTarget)
        return nullptr;
    switch (pTarget->dwUnitType)
    {
    case 0:
        if (pTarget->mode == 0 || pTarget->mode == 17)
            return nullptr;
        return pTarget;
    case 1:
        if (pTarget->mode == 0 || pTarget->mode == 12)
            return nullptr;
        return sub_0000000140379B10(pGame, pUnit, pTarget, true) ? pTarget : nullptr;
    default:
        return nullptr;
    }
}
''',axes=dict(AG=['    tArgs.nMaxDistance = 576;\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nLifePercent = 50;\n    tArgs.nCount = 0;\n    tArgs.nMaxSecondDistance = 400;\n', '    tArgs.nMaxDistance = 576;\n    tArgs.nLifePercent = 50;\n    tArgs.nCount = 0;\n    tArgs.nMaxSecondDistance = 400;\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nMaxDistance = 576;\n    tArgs.nLifePercent = 50;\n    tArgs.nCount = 0;\n    tArgs.nMaxSecondDistance = 400;\n', '    tArgs.nLifePercent = 50;\n    tArgs.nCount = 0;\n    tArgs.nMaxDistance = 576;\n    tArgs.nMaxSecondDistance = 400;\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n', '    tArgs.nMaxDistance = 576;\n    tArgs.nMaxSecondDistance = 400;\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nLifePercent = 50;\n    tArgs.nCount = 0;\n', '    tArgs.nMaxDistance = 576;\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nMaxSecondDistance = 400;\n    tArgs.nLifePercent = 50;\n    tArgs.nCount = 0;\n', '    tArgs.nMaxDistance = 576;\n    tArgs.nLifePercent = 50;\n    tArgs.nMaxSecondDistance = 400;\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nCount = 0;\n', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nMaxDistance = 576;\n    tArgs.nMaxSecondDistance = 400;\n    tArgs.nLifePercent = 50;\n    tArgs.nCount = 0;\n', '    tArgs.nMaxDistance = 576;\n    tArgs.nLifePercent = 50;\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nCount = 0;\n    tArgs.nMaxSecondDistance = 400;\n', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nCount = 0;\n    tArgs.nLifePercent = 50;\n    tArgs.nMaxDistance = 576;\n    tArgs.nMaxSecondDistance = 400;\n', '    tArgs.nCount = 0;\n    tArgs.nLifePercent = 50;\n    tArgs.nMaxSecondDistance = 400;\n    tArgs.nMaxDistance = 576;\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nMaxDistance = 576;\n    tArgs.nCount = 0;\n    tArgs.nMaxSecondDistance = 400;\n    tArgs.nLifePercent = 50;\n', '    tArgs.nMaxDistance = 576;\n    tArgs.nMaxSecondDistance = 400;\n    tArgs.nLifePercent = 50;\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nCount = 0;\n', '    tArgs.nLifePercent = 50;\n    tArgs.nMaxDistance = 576;\n    tArgs.nMaxSecondDistance = 400;\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nCount = 0;\n'],GQ=['inline'],IU=['inline','__forceinline'],SK=['short','int'],QO=['    pQuestData->nStatusFlags = 0;\n    pQuestData->nState = 2;\n','    pQuestData->nState = 2;\n    pQuestData->nStatusFlags = 0;\n']),needs='attack walkf useskill randpath findcb hit server game',limit=800)
if W and W[0]=='140499FB0':
    quests()
    Q['room']='''struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x18
};
'''+Q['room'].replace('struct D2ActiveRoomStrc;\n','')
F('140499FB0','AITHINK_Fn022_GreaterMummy: strikes in combat; otherwise heals or raises the undead around it, breathes at a far target, and closes in slowly. Radament also starts his quest.',['VTAMN','VTANM','TVAMN','TVANM'],'''
    if (@C0@)
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    if (nDistance < 5 && CH(0))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        return;
    }
@XX@    D2AiFindArgsStrc tArgs;
@AO@
    if (pUnit->dwClassId == MONSTERS_ValidateMonsterId(pGame->nVersion, 229))
    {
        ACT2Q1_OnRadamentActivated(pGame, pUnit);
@UD@        if (!nDifficulty)
            tArgs.bBosses = true;
    }
    sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_0000000140499D00, 1);
    @AT@pActionTarget = tArgs.pSecond;
    if (pMonStatsTxt->nSkill[1] >= 0 && pActionTarget && CH(2))
    {
        sub_000000014027EC60(pUnit, pActionTarget);
        '''+US(0,1,'pActionTarget',0)+'''
        return;
    }
    @AU@ = tArgs.pResult;
    if (@AV@ && CH(1) && sub_0000000140493780(pGame, pUnit, pMonStatsTxt->nSkill[0], @AV@, 0, 0))
    {
        sub_000000014027EC60(pUnit, @AV@);
        sub_000000014042C2B0(pGame, pUnit, pMonStatsTxt->nSkill[0], (unsigned long long)@AV@);
        return;
    }
    if (pMonStatsTxt->nSkill[2] >= 0 && CH(3))
    {
        D2UnitStrc* pNearTarget = sub_0000000140415470(pGame, pUnit, &nDistance, nullptr);
        if (pNearTarget)
        {
            '''+US(0,2,'pNearTarget',0)+'''
            return;
        }
    }
    if (tArgs.nLife <= 0)
    {
        AITACTICS_SetAiParam(pUnit, 0, 50, 0);
        sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 3, 0);
        return;
    }
    if (@CHF@ < 50)
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
    else
        IDLE(6);
''',extra=FA%'''    bool bAnyUndead;                        // 0x28
    char unk0x29[0x30 - 0x29];
    bool bBosses;                           // 0x30
    char unk0x31[0x34 - 0x31];
'''+ITER+'''int sub_0000000140499D00(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs);   // 0x0000000140499D00
int sub_0000000140408E30(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x0000000140408E30
// iblis: differs the iterator hands every callback a third argument, which this one leaves unused
int sub_0000000140408FC0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x0000000140408FC0
// iblis: differs the iterator hands every callback a third argument, which this one leaves unused
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0
void sub_000000014027EC60(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014027EC60
int sub_000000014042C2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, unsigned long long pTarget);   // 0x000000014042C2B0
'''+GETQ+'''inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->pDrlgRoom->pLevel->nLevelId;
}
struct D2Act2Quest1Strc
{
    char unk0x00[0x11];
    unsigned char bStatusIterated;          // 0x11
};
inline void ACT2Q1_OnRadamentActivated(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 8);
    if (!pQuestData || pQuestData->bNotIntro != 1 || (pQuestData->fLastState >= 3 && pQuestData->nState >= 2))
        return;
    if (DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit)) != 49)
        return;
    pQuestData->pCallback[2] = nullptr;
    bool bStepped = false;
    if (pQuestData->fLastState < 3)
    {
        bStepped = true;
        QUESTS_StateDebug(pQuestData, 3);
    }
    if (pQuestData->nState < 2)
    {
        pQuestData->nStatusFlags = 0;
@IT@        bStepped = true;
    }
    if (bStepped)
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140408FC0);
}
''',okx=lambda c:c['AT']==c['AU']==c['AV'],axes=dict(GQ=['inline'],AT=['D2UnitStrc* ','D2UnitStrc* '],AU=['pActionTarget','D2UnitStrc* pReviveTarget'],AV=['pActionTarget','pReviveTarget'],
XX=['','    D2_ASSERT(pUnit);\n','    do\n    {\n    } while (0);\n','    D2_ASSERT(pGame);\n','    D2_ASSERT(pMonStatsTxt);\n','    if (!pUnit)\n        return;\n','    if (!pTarget)\n        return;\n','    if (nDistance < 5)\n        nDistance = nDistance;\n','    const unsigned char nVersion = pGame->nVersion;\n','    D2SeedStrc* pTickSeed = &pUnit->pSeed;\n    D2_ASSERT(pTickSeed);\n'],C0=['pAiTickParam->bCombat && AI_RollPercentage(pUnit) < PARAM(0)','pAiTickParam->bCombat && PARAM(0) > AI_RollPercentage(pUnit)','pAiTickParam->bCombat && (int)(AI_RollUnitSeed(pUnit) % 100) < PARAM(0)','pAiTickParam->bCombat && (int)(AI_RollSeed(&pUnit->pSeed) % 100) < PARAM(0)','pAiTickParam->bCombat && (int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100) < PARAM(0)','pAiTickParam->bCombat && PARAM(0) > (int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100)','pAiTickParam->bCombat && (int)(AI_RollUnitSeed(pUnit) % 100) < pAiTickParam->pMonstatsTxt->wAiParam[0][pAiTickParam->nDifficulty]','pAiTickParam->bCombat && AI_RollPercentage(pUnit) < pAiTickParam->pMonstatsTxt->wAiParam[0][nDifficulty]'],UD=['        tArgs.nMaxDistance = (PARAM(4) + 10) * (PARAM(4) + 10);\n        tArgs.bAnyUndead = true;\n','        tArgs.bAnyUndead = true;\n        tArgs.nMaxDistance = (PARAM(4) + 10) * (PARAM(4) + 10);\n'],AO=['    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    const int nRange = PARAM(4);\n    tArgs.nMaxDistance = nRange * nRange;\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;', '    const int nRange = PARAM(4);\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nMaxDistance = nRange * nRange;\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;', '    const int nRange = PARAM(4);\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;\n    tArgs.nMaxDistance = nRange * nRange;', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    const int nRange = PARAM(4);\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;\n    tArgs.nMaxDistance = nRange * nRange;', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nMaxDistance = PARAM(4) * PARAM(4);\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    tArgs.nMaxDistance = PARAM(4) * PARAM(4);\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;\n    tArgs.nMaxDistance = PARAM(4) * PARAM(4);', '    tArgs.nMaxDistance = PARAM(4) * PARAM(4);\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nLife = 0;\n    tArgs.nCount = 0;\n    tArgs.nMaxDistance = PARAM(4) * PARAM(4);\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;', '    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nMaxDistance = PARAM(4) * PARAM(4);\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    const int nRange = PARAM(4);\n    tArgs.nMaxDistance = nRange * nRange;\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;', '    tArgs.pSecond = nullptr;\n    tArgs.pResult = nullptr;\n    const int nRange = PARAM(4);\n    tArgs.nMaxDistance = nRange * nRange;\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;', '    tArgs.pSecond = nullptr;\n    tArgs.pResult = nullptr;\n    tArgs.nMaxDistance = PARAM(4) * PARAM(4);\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;', '    tArgs.nLife = 0;\n    tArgs.nCount = 0;\n    const int nRange = PARAM(4);\n    tArgs.nMaxDistance = nRange * nRange;\n    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    const int nRange = PARAM(4);\n    tArgs.nMaxDistance = nRange * nRange;\n    tArgs.bAnyUndead = false;\n    tArgs.bBosses = false;\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    const int nRange = PARAM(4);\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    tArgs.bBosses = false;\n    tArgs.bAnyUndead = false;\n    tArgs.nMaxDistance = nRange * nRange;', '    tArgs.pResult = nullptr;\n    tArgs.pSecond = nullptr;\n    tArgs.nCount = 0;\n    tArgs.nLife = 0;\n    const int nRange = PARAM(4);\n    tArgs.nMaxDistance = nRange * nRange;\n    tArgs.bBosses = false;\n    tArgs.bAnyUndead = false;'],
 IT=['        D2Act2Quest1Strc* pQuestDataEx = (D2Act2Quest1Strc*)pQuestData->aQuestDataEx;\n        bool bIterate = false;\n        if (!pQuestDataEx->bStatusIterated)\n        {\n            pQuestDataEx->bStatusIterated = 1;\n            bIterate = true;\n        }\n        pQuestData->nState = 2;\n        if (bIterate)\n            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140408E30);\n','        D2Act2Quest1Strc* pQuestDataEx = (D2Act2Quest1Strc*)pQuestData->aQuestDataEx;\n        if (!pQuestDataEx->bStatusIterated)\n        {\n            pQuestDataEx->bStatusIterated = 1;\n            pQuestData->nState = 2;\n            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140408E30);\n        }\n        else\n            pQuestData->nState = 2;\n','        if (pQuestData->bStatusIterated)\n            pQuestData->nState = 2;\n        else\n        {\n            pQuestData->bStatusIterated = 1;\n            pQuestData->nState = 2;\n            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140408E30);\n        }\n','        const bool bIterate = !pQuestData->bStatusIterated;\n        if (bIterate)\n            pQuestData->bStatusIterated = 1;\n        pQuestData->nState = 2;\n        if (bIterate)\n            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140408E30);\n','        if (!pQuestData->bStatusIterated)\n        {\n            pQuestData->bStatusIterated = 1;\n            D2GameStrc* pQuestGame = pQuestData->pGame;\n            pQuestData->nState = 2;\n            SUNIT_IterateUnitsOfType(pQuestGame, 0, nullptr, sub_0000000140408E30);\n        }\n        else\n            pQuestData->nState = 2;\n','        int bIterate = 0;\n        if (!pQuestData->bStatusIterated)\n        {\n            pQuestData->bStatusIterated = 1;\n            bIterate = 1;\n        }\n        pQuestData->nState = 2;\n        if (bIterate)\n            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140408E30);\n','''        bool bIterate = false;
        if (!pQuestData->bStatusIterated)
        {
            pQuestData->bStatusIterated = 1;
            bIterate = true;
        }
        pQuestData->nState = 2;
        if (bIterate)
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140408E30);
''','''        if (!pQuestData->bStatusIterated)
        {
            pQuestData->bStatusIterated = 1;
            pQuestData->nState = 2;
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_0000000140408E30);
        }
        else
            pQuestData->nState = 2;
''']),needs='attack idle walk randpath aiparam useskill findcb selcol place room tables game',limit=800)
SETST='''void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
'''
EVD='''__forceinline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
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
@IF@ void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    D2GAME_EVENTS_Delete(pGame, pUnit, 2);
    EVENT_SetEvent((Game*)pGame, (Unit*)pUnit, 2, pGame->frame + nFrames, 0, 0, 0);
}
'''
F('14049DFE0','AITHINK_Fn029_BatDemon: roosts and mends until something comes close, then dives, strikes, breaks off when hurt and returns to its roost.',['DCTANMK','DCTANKM','DCTAKNM','DCTAMNK'],'''
    const int nLife = sub_0000000140281450(pUnit);
    const int nAiState = pAiControl->dwAiParam[0];
@BD@''',extra=STAT+SETST+'int sub_000000014042CEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0\n'+EVD,axes=dict(BD=['    if (@Z0@)\n    {\n        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 10, nullptr);\n        AITACTICS_Idle(pGame, pUnit, 8);\n        pAiControl->dwAiParam[0] = 1;\n        pAiControl->dwAiParam[1] = 0;\n        const int nRegen = STATLIST_UnitGetStatValue(pUnit, 74, 0);\n        if (nRegen)\n        {\n            pAiControl->dwAiParam[2] = nRegen * PARAM(4) / 8;\n            STATLIST_SetUnitStat(pUnit, 74, nRegen + pAiControl->dwAiParam[2], 0);\n        }\n        else\n            pAiControl->dwAiParam[2] = 0;\n        return;\n    }\n    if (nAiState == 1)\n    {\n        if (pAiControl->dwAiParam[1] > 1 && (bCombat || nDistance < 7 || AIUTIL_IsGettingHit(pUnit) || nDistance < 14 && nLife > 50))\n        {\n            if (pAiControl->dwAiParam[2])\n                STATLIST_SetUnitStat(pUnit, 74, STATLIST_UnitGetStatValue(pUnit, 74, 0) - pAiControl->dwAiParam[2], 0);\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 9, nullptr);\n            AITACTICS_Idle(pGame, pUnit, 6);\n            pAiControl->dwAiParam[0] = 3;\n            return;\n        }\n        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 11, nullptr);\n@ID@\n        ++pAiControl->dwAiParam[1];\n        return;\n    }\n    if (nAiState == 2)\n    {\n        if (nLife < PARAM(0) && AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 15, 0))\n            pAiControl->dwAiParam[0] = 4;\n        else if (@CHF@ < 33)\n        {\n            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);\n            pAiControl->dwAiParam[0] = 3;\n        }\n        else if (@CHF@ < 15)\n            sub_000000014042CEE0(pGame, pUnit, 6);\n        else\n            IDLE(10);\n        return;\n    }\n    if (nAiState == 3)\n    {\n        if (nLife < PARAM(0) && AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 15, 0))\n            pAiControl->dwAiParam[0] = 4;\n        else if (!bCombat)\n            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);\n        else if (pAiControl->dwAiParam[1] > 0)\n        {\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);\n            pAiControl->dwAiParam[1] = 0;\n        }\n        else if (AIUTIL_IsGettingHit(pUnit) && CH(1) && AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 12, 0))\n            pAiControl->dwAiParam[0] = 2;\n        else if (CH(2))\n        {\n            if (CH(3))\n                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);\n            else\n                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n        }\n        else\n            IDLE(10);\n        return;\n    }\n    if (nDistance < 15)\n    {\n        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);\n        pAiControl->dwAiParam[0] = 3;\n    }\n    else\n    {\n        pAiControl->dwAiParam[0] = 4;\n        IDLE(15);\n    }\n','    if (nAiState && nAiState != 4)\n    {\n        if (nAiState == 1)\n        {\n            if (pAiControl->dwAiParam[1] > 1 && (bCombat || nDistance < 7 || AIUTIL_IsGettingHit(pUnit) || nDistance < 14 && nLife > 50))\n            {\n                if (pAiControl->dwAiParam[2])\n                    STATLIST_SetUnitStat(pUnit, 74, STATLIST_UnitGetStatValue(pUnit, 74, 0) - pAiControl->dwAiParam[2], 0);\n                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 9, nullptr);\n                AITACTICS_Idle(pGame, pUnit, 6);\n                pAiControl->dwAiParam[0] = 3;\n                return;\n            }\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 11, nullptr);\n    @ID@\n            ++pAiControl->dwAiParam[1];\n            return;\n        }\n        if (nAiState == 2)\n        {\n            if (nLife < PARAM(0) && AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 15, 0))\n                pAiControl->dwAiParam[0] = 4;\n            else if (@CHF@ < 33)\n            {\n                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);\n                pAiControl->dwAiParam[0] = 3;\n            }\n            else if (@CHF@ < 15)\n                sub_000000014042CEE0(pGame, pUnit, 6);\n            else\n                IDLE(10);\n            return;\n        }\n        if (nAiState == 3)\n        {\n            if (nLife < PARAM(0) && AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 15, 0))\n                pAiControl->dwAiParam[0] = 4;\n            else if (!bCombat)\n                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);\n            else if (pAiControl->dwAiParam[1] > 0)\n            {\n                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);\n                pAiControl->dwAiParam[1] = 0;\n            }\n            else if (AIUTIL_IsGettingHit(pUnit) && CH(1) && AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 12, 0))\n                pAiControl->dwAiParam[0] = 2;\n            else if (CH(2))\n            {\n                if (CH(3))\n                    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);\n                else\n                    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n            }\n            else\n                IDLE(10);\n            return;\n        }\n        if (nDistance < 15)\n        {\n            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);\n            pAiControl->dwAiParam[0] = 3;\n        }\n        else\n        {\n            pAiControl->dwAiParam[0] = 4;\n            IDLE(15);\n        }\n    }\n    else\n    {\n        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 10, nullptr);\n        AITACTICS_Idle(pGame, pUnit, 8);\n        pAiControl->dwAiParam[0] = 1;\n        pAiControl->dwAiParam[1] = 0;\n        const int nRegen = STATLIST_UnitGetStatValue(pUnit, 74, 0);\n        if (nRegen)\n        {\n            pAiControl->dwAiParam[2] = nRegen * PARAM(4) / 8;\n            STATLIST_SetUnitStat(pUnit, 74, nRegen + pAiControl->dwAiParam[2], 0);\n        }\n        else\n            pAiControl->dwAiParam[2] = 0;\n    }\n','    if (nAiState && nAiState != 4)\n    {\n        if (nAiState == 1)\n        {\n            if (pAiControl->dwAiParam[1] > 1 && (bCombat || nDistance < 7 || AIUTIL_IsGettingHit(pUnit) || nDistance < 14 && nLife > 50))\n            {\n                if (pAiControl->dwAiParam[2])\n                    STATLIST_SetUnitStat(pUnit, 74, STATLIST_UnitGetStatValue(pUnit, 74, 0) - pAiControl->dwAiParam[2], 0);\n                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 9, nullptr);\n                AITACTICS_Idle(pGame, pUnit, 6);\n                pAiControl->dwAiParam[0] = 3;\n                return;\n            }\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 11, nullptr);\n    @ID@\n            ++pAiControl->dwAiParam[1];\n        }\n        else if (nAiState == 2)\n        {\n            if (nLife < PARAM(0) && AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 15, 0))\n                pAiControl->dwAiParam[0] = 4;\n            else if (@CHF@ < 33)\n            {\n                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);\n                pAiControl->dwAiParam[0] = 3;\n            }\n            else if (@CHF@ < 15)\n                sub_000000014042CEE0(pGame, pUnit, 6);\n            else\n                IDLE(10);\n        }\n        else if (nAiState == 3)\n        {\n            if (nLife < PARAM(0) && AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 15, 0))\n                pAiControl->dwAiParam[0] = 4;\n            else if (!bCombat)\n                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);\n            else if (pAiControl->dwAiParam[1] > 0)\n            {\n                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);\n                pAiControl->dwAiParam[1] = 0;\n            }\n            else if (AIUTIL_IsGettingHit(pUnit) && CH(1) && AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 12, 0))\n                pAiControl->dwAiParam[0] = 2;\n            else if (CH(2))\n            {\n                if (CH(3))\n                    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);\n                else\n                    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n            }\n            else\n                IDLE(10);\n        }\n        else if (nDistance < 15)\n        {\n            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);\n            pAiControl->dwAiParam[0] = 3;\n        }\n        else\n        {\n            pAiControl->dwAiParam[0] = 4;\n            IDLE(15);\n        }\n    }\n    else\n    {\n        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 10, nullptr);\n        AITACTICS_Idle(pGame, pUnit, 8);\n        pAiControl->dwAiParam[0] = 1;\n        pAiControl->dwAiParam[1] = 0;\n        const int nRegen = STATLIST_UnitGetStatValue(pUnit, 74, 0);\n        if (nRegen)\n        {\n            pAiControl->dwAiParam[2] = nRegen * PARAM(4) / 8;\n            STATLIST_SetUnitStat(pUnit, 74, nRegen + pAiControl->dwAiParam[2], 0);\n        }\n        else\n            pAiControl->dwAiParam[2] = 0;\n    }\n'],IF=['__forceinline'],SI=['inline','__forceinline'],Z0=['!nAiState || nAiState == 4','nAiState == 0 || nAiState == 4','!(nAiState & ~4)'],ID=['        if (!pAiControl->dwAiParam[1])\n            AITACTICS_Idle(pGame, pUnit, 10);\n        else\n            AITACTICS_Idle(pGame, pUnit, 15);','        AITACTICS_Idle(pGame, pUnit, pAiControl->dwAiParam[1] ? 15 : 10);']),needs='life attack hit walkf walkaway idle event game',limit=800)
if W and W[0]=='140496BF0':
    Q['mon']=Q['mon'].replace('    char unk0x00[0x90];\n    short wAiParam','    char unk0x00[0x68];\n    short nVelocity;                        // 0x68\n    short nRun;                             // 0x6A\n    char unk0x6C[0x90 - 0x6C];\n    short wAiParam')
F('140496BF0','AITHINK_Fn011_Baboon: runs from a hard fight, mends and comes back; otherwise strikes, circles and closes in at its own pace.',['CDTAMNK','CDTAMKN','DCTAMNK','CDTAKMN','CDTANMK','CTDAMNK'],'''
    const int nLife = sub_0000000140281450(pUnit);
@VE@    if (pAiControl->dwAiParam[0])
    {
        pAiControl->dwAiParam[1] = 0;
        --pAiControl->dwAiParam[0];
        if (!pAiControl->dwAiParam[0] || nLife > 75)
            STATLIST_SetUnitStat(pUnit, 74, STATLIST_UnitGetStatValue(pUnit, 74, 0) - pAiControl->dwAiParam[2], 0);
        if (!bCombat)
        {
            if (nLife > 75)
            {
                pAiControl->dwAiParam[0] = 0;
                AITACTICS_SetAiParam(pUnit, 13, nVelocity, 0);
                AITACTICS_WalkToTargetWithPathType13(pGame, pUnit, pTarget, 7);
                return;
            }
        }
        else if (@CHF@ < 33)
        {
            if (CH(3))
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            else
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            return;
        }
        if (nDistance >= 24 && !AIUTIL_IsGettingHit(pUnit))
        {
            if (@CHF@ < 33)
                AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
            IDLE(20);
            return;
        }
        AITACTICS_SetAiParam(pUnit, 2, nVelocity, 0);
        if (!AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 15, 1))
        {
            if (bCombat)
            {
                if (CH(3))
                    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                else
                    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
                return;
            }
            sub_000000014042CEE0(pGame, pUnit, 5);
        }
        return;
    }
    if (!bCombat)
    {
        AITACTICS_WalkToTargetWithPathType13(pGame, pUnit, pTarget, 7);
        return;
    }
    if (AIUTIL_IsGettingHit(pUnit))
    {
        if (nLife < PARAM(0) && @CHF@ < 50)
        {
            pAiControl->dwAiParam[0] = @R5@;
            const int nRegen = STATLIST_UnitGetStatValue(pUnit, 74, 0);
            if (nRegen)
            {
                pAiControl->dwAiParam[2] = nRegen * PARAM(4) / 8;
                STATLIST_SetUnitStat(pUnit, 74, nRegen + pAiControl->dwAiParam[2], 0);
            }
            else
                pAiControl->dwAiParam[2] = 0;
            AITACTICS_SetAiParam(pUnit, 2, nVelocity, 0);
            AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 15, 0);
            return;
        }
        if (pAiControl->dwAiParam[1] && @CHF@ < 20)
        {
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
            pAiControl->dwAiParam[1] = 0;
            return;
        }
    }
    if (!pAiControl->dwAiParam[1] || CH(2))
    {
        pAiControl->dwAiParam[1] = 1;
        if (CH(3))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        return;
    }
    if (CH(1))
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
        pAiControl->dwAiParam[1] = 0;
    }
    IDLE(15);
''',extra=STAT+SETST+'int sub_000000014042CEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0\n'+R33H+'''inline int AITACTICS_WalkToTargetWithPathType13(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    AITACTICS_SetAiParam(pUnit, 13, 0, 0);
    return sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
''',axes=dict(SI=['inline'],R5=['SEED_RollLimitedRandomNumber(&pUnit->pSeed, 5) + 2','SEED_RollRange(&pUnit->pSeed, 2, 7)'],VE=[
'''    int nVelocity = pMonStatsTxt->nVelocity > 0 ? 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity : 0;
    nVelocity = nVelocity >= 100 ? nVelocity - 100 : 0;
    if (nVelocity > 120)
        nVelocity = 120;
''','''    int nVelocity = 0;
    if (pMonStatsTxt->nVelocity > 0)
        nVelocity = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity;
    if (nVelocity < 100)
        nVelocity = 0;
    else
    {
        nVelocity -= 100;
        if (nVelocity > 120)
            nVelocity = 120;
    }
''','''    int nPercent = 0;
    if (pMonStatsTxt->nVelocity > 0)
        nPercent = 100 * pMonStatsTxt->nRun / pMonStatsTxt->nVelocity;
    int nVelocity = nPercent < 100 ? 0 : nPercent - 100;
    nVelocity = nVelocity > 120 ? 120 : nVelocity;
''']),needs='life attack hit walk walkaway randpath aiparam idle game',limit=800)
