import sys; sys.path.insert(0,'/home/claude/s')
_c43=sys.argv; sys.argv=['f42.py','NONE']
exec(open('/home/claude/s/f/f42.py').read())
sys.argv=_c43; W=sys.argv[1:]
if W and W[0] in('1404ACF60','1404AD3A0'):
    Q['states']='''struct D2StatListStrc
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x1C
    char unk0x20[0x68 - 0x20];
    D2StatListStrc* pPrevious;              // 0x68
    char unk0x70[0xD0 - 0x70];
    D2StatListStrc* first;            // 0xD0
};
'''
STF='''@SI@ D2StatListStrc* STATLIST_GetStatListFromUnitAndFlag(D2UnitStrc* pUnit, int nFlag)
{
    D2_ASSERT(pUnit);
@SL@}
'''
SLX=['    D2StatListStrc* pStats = pUnit->stats;\n    if (!pStats || pStats->nFlags >= 0)\n        return nullptr;\n    for (D2StatListStrc* pStatList = pStats->first; pStatList; pStatList = pStatList->pPrevious)\n    {\n        if (pStatList->nFlags & nFlag)\n            return pStatList;\n    }\n    return nullptr;\n', '    D2StatListStrc* pStats = pUnit->stats;\n    if (!pStats || pStats->nFlags >= 0)\n        return nullptr;\n    D2StatListStrc* pStatList = pStats->first;\n    while (pStatList)\n    {\n        if (pStatList->nFlags & nFlag)\n            break;\n        pStatList = pStatList->pPrevious;\n    }\n    return pStatList;\n', '    D2StatListStrc* pStats = pUnit->stats;\n    D2StatListStrc* pResult = nullptr;\n    if (pStats && pStats->nFlags < 0)\n    {\n        for (D2StatListStrc* pStatList = pStats->first; pStatList; pStatList = pStatList->pPrevious)\n        {\n            if (pStatList->nFlags & nFlag)\n            {\n                pResult = pStatList;\n                break;\n            }\n        }\n    }\n    return pResult;\n', '    D2StatListStrc* pStats = pUnit->stats;\n    if (pStats && pStats->nFlags < 0)\n    {\n        for (D2StatListStrc* pStatList = pStats->first; pStatList; pStatList = pStatList->pPrevious)\n        {\n            if (pStatList->nFlags & nFlag)\n                return pStatList;\n        }\n    }\n    return nullptr;\n', '    D2StatListStrc* pStats = pUnit->stats;\n    if (!pStats || pStats->nFlags >= 0)\n        return nullptr;\n    D2StatListStrc* pStatList = pStats->first;\n    if (!pStatList)\n        return nullptr;\n    while (!(pStatList->nFlags & nFlag))\n    {\n        pStatList = pStatList->pPrevious;\n        if (!pStatList)\n            return nullptr;\n    }\n    return pStatList;\n', '    D2StatListStrc* pStats = pUnit->stats;\n    if (!pStats)\n        return nullptr;\n    if (pStats->nFlags >= 0)\n        return nullptr;\n    D2StatListStrc* pStatList = pStats->first;\n    for (;;)\n    {\n        if (!pStatList)\n            return nullptr;\n        if (pStatList->nFlags & nFlag)\n            return pStatList;\n        pStatList = pStatList->pPrevious;\n    }\n']
ML='''int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
// iblis: differs the unit under the type name this unit uses
int STATLIST_GetMaxManaFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256270
// iblis: differs the unit under the type name this unit uses
'''
CURSE='''    if (@PT@!STATLIST_GetStatListFromUnitAndFlag(pTarget, 0x20) && nDistance < PARAM(3) && CH(2))
    {
        if (pMonStatsTxt->nSkill[0] > 0 && sub_0000000140281450(pTarget) >= PARAM(6))
        {
            '''+US(0,0,'pTarget',0)+'''
            return;
        }
        if (pMonStatsTxt->nSkill[1] > 0 && sub_0000000140281450(pUnit) <= PARAM(7))
        {
            '''+US(0,1,'pTarget',0)+'''
            return;
        }
        if (pMonStatsTxt->nSkill[2] > 0)
        {
            if (STATLIST_GetMaxLifeFromUnit(pTarget) > STATLIST_GetMaxManaFromUnit(pTarget) || pTarget->dwUnitType != 0)
            {
                '''+US(0,2,'pTarget',0)+'''
                return;
            }
        }
        if (pMonStatsTxt->nSkill[3] > 0 && pTarget->dwUnitType == 0)
        {
            '''+US(0,3,'pTarget',0)+'''
            return;
        }
    }
'''
aip.LOC['v']='    int nDistance = pAiTickParam->nTargetDistance;\n    int nSeenDistance = nDistance;\n'
aip.LOC['u']='    int nDistance = pAiTickParam->nTargetDistance;\n    int nSeenDistance = pAiTickParam->nTargetDistance;\n'
SEL=dict(SD=['nDistance'])
F('1404ACF60','AITHINK_Fn118_Succubus: curses a near target by how it and she are faring, strikes in combat, and otherwise casts at what she can see or follows.',['YCTAM','CYTAM','YTCAM','CTYAM'],CURSE.replace('    if (@PT@!STATLIST_GetStatListFromUnitAndFlag(pTarget, 0x20)','@CC@',1)+'''
    if (bCombat)
    {
        if (CH(0))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            IDLE(PARAM(4));
        return;
    }
    if (pMonStatsTxt->nSkill[4] > 0 && PARAM(7) > 0)
    {
        D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &nDistance, nullptr);
        if (pSeen && CH(7))
        {
            '''+US(0,4,'pSeen',0)+'''
            return;
        }
    }
    if (CH(1))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    IDLE(PARAM(5));
''',axes=dict(SI=['__forceinline'],SL=SLX,CC=['    D2StatListStrc* pCurse = STATLIST_GetStatListFromUnitAndFlag(pTarget, 0x20);\n'+aip.LOC['N']+'    if (!pCurse',aip.LOC['N']+'    if (!STATLIST_GetStatListFromUnitAndFlag(pTarget, 0x20)']),PRE=(ML,),needs='states selcol life attack walkf useskill',extra=STF,limit=800)
F('1404AD3A0','AITHINK_Fn119_SuccubusWitch: curses a near target, keeps away from it, and casts or shoots at what she can see.',['vCTAMN','vCTANM','CvTAMN','uCTAMN','CTvAMN','vCTMAN','YCTAMN'],CURSE.replace('@PT@','pTarget && ')+'''
@BD@''',PRE=(ML,),okx=lambda c:c['DV']==c['DR']==(c['ORD']==6),axes=dict(SI=['__forceinline'],DV=['nSeenDistance','nDistance'],DR=['        nDistance = nSeenDistance;\n',''],SL=SLX,BD=['''    if (bCombat)
    {
        if (CH(2) && AITACTICS_WalkAwayFromTargetUnit(pGame, pUnit, pTarget, (unsigned char)PARAM(3), 1))
            return;
        if (CH(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
    }
    else
    {
    if (pMonStatsTxt->nSkill[4] >= 0 && PARAM(7) > 0 && CH(4))
    {
        D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &@DV@, nullptr);
        if (pSeen && CH(7))
        {
            '''+US(0,4,'pSeen',0)+'''
            return;
        }
@DR@    }
    if (nDistance < PARAM(3) && CH(2) && AITACTICS_WalkAwayFromTargetUnit(pGame, pUnit, pTarget, (unsigned char)PARAM(3), 1))
        return;
    if (pMonStatsTxt->nSkill[4] < 0)
    {
        D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &@DV@, nullptr);
        if (pSeen && CH(4))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 9, pSeen);
            return;
        }
    }
    if (CH(1))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    if (@CHF@ < 50 && AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 6, 1))
        return;
    }
    IDLE(PARAM(5));
''','''    if (bCombat)
    {
        if (CH(2) && AITACTICS_WalkAwayFromTargetUnit(pGame, pUnit, pTarget, (unsigned char)PARAM(3), 1))
            return;
        if (CH(0))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            IDLE(PARAM(5));
        return;
    }
    if (pMonStatsTxt->nSkill[4] >= 0 && PARAM(7) > 0 && CH(4))
    {
        D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &@DV@, nullptr);
        if (pSeen && CH(7))
        {
            '''+US(0,4,'pSeen',0)+'''
            return;
        }
    }
    if (nDistance < PARAM(3) && CH(2) && AITACTICS_WalkAwayFromTargetUnit(pGame, pUnit, pTarget, (unsigned char)PARAM(3), 1))
        return;
    if (pMonStatsTxt->nSkill[4] < 0)
    {
        D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &@DV@, nullptr);
        if (pSeen && CH(4))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 9, pSeen);
            return;
        }
    }
    if (CH(1))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    if (@CHF@ < 50 && AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 6, 1))
        return;
    IDLE(PARAM(5));
''']),needs='states selcol life attack walkf useskill',extra=STF+'int AITACTICS_WalkAwayFromTargetUnit(void* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nMaxDistance, int bDeleteEvent);   // 0x000000014042CD00\n',limit=800)
CLAMP='''#define AI_MIN(a, b) ((a) < (b) ? (a) : (b))
#define AI_MAX(a, b) ((a) > (b) ? (a) : (b))
inline int AI_Clamp(int nValue, int nLow, int nHigh)
{
@CL@
}
'''
SB='''int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x0000000140255080
void sub_00000001404AC2E0();   // 0x00000001404AC2E0
void sub_00000001404AC4B0(D2UnitStrc* pFound, D2UnitStrc* pUnit);   // 0x00000001404AC4B0
int sub_00000001404134B0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001404134B0
struct Record_1401B7560
{
    char unk0x00[0x1C8];
    int nMinimum;                           // 0x1C8
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
inline int SKILLDESC_GetSkillParamFive(unsigned char nVersion, int nSkill)
{
    Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, nSkill);
    if (!pRecord)
        return 0;
    return pRecord->nMinimum;
}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_00000001403772D0(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}
inline int MONSTERS_IsDead(D2UnitStrc* pUnit)
{
    return pUnit->dwUnitType == 1 && (pUnit->mode == 0 || pUnit->mode == 12);
}
'''
if W and W[0]=='1404AC7D0':
    Q['unit']=Q['unit'].replace('    char unk0xE0[0x100 - 0xE0];','    char unk0xE0[0xE8 - 0xE0];\n    int nOwnerType;                        // 0xE8\n    int nOwnerId;                        // 0xEC\n    char unk0xF0[0x100 - 0xF0];')
    if 'nOwnerType' not in Q['unit']: Q['unit']=Q['unit'].replace('    char unk0x90[0x100 - 0x90];','    char unk0x90[0xE8 - 0x90];\n    int nOwnerType;                        // 0xE8\n    int nOwnerId;                        // 0xEC\n    char unk0xF0[0x100 - 0xF0];')
    if 'nOwnerType' not in Q['unit']: print(Q['unit'])
    Q['findcb']=Q['findcb'].replace('void sub','D2UnitStrc* sub')+'// iblis: differs the search returns the unit that its callback stopped at, which this caller reads\n'
F('1404AC7D0','AITHINK_Fn115_SiegeBeast: takes a rider on when it has lost its own, stamps or strikes in combat, and otherwise stamps, charges or closes in.',['DCTAM','DCATM','DTCAM'],'''
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pUnit);
@N1@    if (MONSTERS_IsDead(pUnit))
        return;
@N2@    if (!pOwner && STATLIST_GetUnitAlignment(pUnit) == 0)
    {
        D2AiFindArgsStrc tArgs;
        tArgs.nMaxDistance = PARAM(0) * PARAM(0);
        D2UnitStrc* pTower = sub_0000000140414A50(pGame, pUnit, &tArgs, (void*)sub_00000001404AC2E0, 1);
        if (pTower)
            sub_00000001404AC4B0(pTower, pUnit);
    }
    if (bCombat)
    {
        if (pMonStatsTxt->nSkill[0] >= 0 && CH(2))
        {
            '''+US(0,0,'nullptr',0)+'''
            return;
        }
        if (CH(1))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            IDLE(PARAM(3));
        return;
    }
    if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < SKILLDESC_GetSkillParamFive(pGame->nVersion, pMonStatsTxt->nSkill[0]) && CH(4))
    {
        '''+US(0,0,'nullptr',0)+'''
        return;
    }
    if (sub_00000001404134B0(pUnit, pTarget) && CH(5))
        AITACTICS_SetAiParam(pUnit, 0, @CV@, 0);
    sub_000000014042D620(pGame, pUnit, pTarget, 2, 12, 0);
''',extra=ARGS+CLAMP+SB,axes=dict(CV=['AI_Clamp(PARAM(6), 0, 127)','AI_MIN(AI_MAX(PARAM(6), 0), 127)','AI_MAX(AI_MIN(PARAM(6), 127), 0)','PARAM(6) <= 0 ? 0 : PARAM(6) >= 127 ? 127 : PARAM(6)','PARAM(6) > 0 ? PARAM(6) < 127 ? PARAM(6) : 127 : 0'],N1=[aip.LOC['N'],''],N2=['',aip.LOC['N']],CL=['    return AI_MIN(AI_MAX(nValue, nLow), nHigh);','    return AI_MAX(AI_MIN(nValue, nHigh), nLow);','    return nValue <= nLow ? nLow : nValue >= nHigh ? nHigh : nValue;','    if (nValue <= nLow)\n        return nLow;\n    if (nValue >= nHigh)\n        return nHigh;\n    return nValue;','    return nValue > nLow ? nValue < nHigh ? nValue : nHigh : nLow;']),okx=lambda c:c['N1']==c['N2'],needs='findcb attack server escape game useskill aiparam',limit=800)
MEGA='''int sub_0000000140292180(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x0000000140292180
// iblis: differs the unit and its skill record under the type names this unit uses
inline D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, short nSkillId, int nOwnerGUID)
{
    if (nSkillId < 0 || !pUnit->pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == nOwnerGUID)
            return pSkill;
    }
    return nullptr;
}
'''+H_SKILL[H_SKILL.index('inline int SKILLS_GetSkillLevel'):].replace('bBonus && pSkill->nOwnerGUID == -1','bBonus')
F('1404AB190','AITHINK_Fn089_Megademon: breathes on a target within its skill level or in combat, strikes, circles, and walks up out of combat.',['DCMTAKN','DCMTKAN','DCTAKMN','DCMTANK'],'''
@LV@    const int bInferno = STATES_CheckState(pUnit, 12);
    if (pMonStatsTxt->nSkill[0] >= 0 && !bCombat && nDistance < nSkillLevel && !bInferno)
    {
        if (pGame->frame > pAiControl->dwAiParam[0] && CH(0))
        {
            pAiControl->dwAiParam[0] = pGame->frame + PARAM(5);
            '''+US(0,0,'pTarget',0)+'''
            return;
        }
    }
    else
    {
        if (bInferno)
            sub_000000014029D1C0(pUnit, 12, 0);
        if (bCombat)
        {
            if (pMonStatsTxt->nSkill[0] >= 0 && pGame->frame > pAiControl->dwAiParam[0] && CH(1))
            {
                pAiControl->dwAiParam[0] = pGame->frame + PARAM(5);
                '''+US(0,0,'pTarget',0)+'''
                return;
            }
            if (CH(2))
            {
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                return;
            }
            if (CH(4))
            {
                AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
                return;
            }
            IDLE(5);
            return;
        }
    }
    if (CH(3))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    IDLE(10);
''',extra='void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0\n',axes=dict(SR=['return StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31));','return (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;'],LV=['    D2SkillStrc* pSkill;\n    int nSkillLevel;\n    if (pMonStatsTxt->nSkill[0] < 0 || !(pSkill = SKILLS_GetSkillById(pUnit, pMonStatsTxt->nSkill[0], -1)) || (nSkillLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1)) <= 0)\n        nSkillLevel = 1;\n','    int nSkillLevel = 0;\n    if (pMonStatsTxt->nSkill[0] >= 0)\n    {\n        D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, pMonStatsTxt->nSkill[0], -1);\n        if (pSkill)\n            nSkillLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);\n    }\n    if (nSkillLevel <= 0)\n        nSkillLevel = 1;\n','    int nSkillLevel = 1;\n    if (pMonStatsTxt->nSkill[0] >= 0)\n    {\n        D2SkillStrc* pSkill = SKILLS_GetSkillById(pUnit, pMonStatsTxt->nSkill[0], -1);\n        if (pSkill)\n            nSkillLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);\n        if (nSkillLevel <= 0)\n            nSkillLevel = 1;\n    }\n']),PRE=(H_STATE.replace('return (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;','@SR@'),MEGA),needs='attack walkf game useskill skillrec states tables',limit=800)
