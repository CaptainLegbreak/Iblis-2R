import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
F('1404931F0','Attacks or uses its skill beside its target, otherwise walks up at a set chance, and thinks again after a set time.',['TAMN','TANM','TMNA','TNAM'],'''
    if (pTarget && pAiTickParam->bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
        {
            if (pMonStatsTxt->nSkill[0] >= 0 && AI_RollPercentage(pUnit) < PARAM(2))
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            else
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        }
        else
        {
            IDLE(PARAM(2));
        }
    }
    else if (AI_RollPercentage(pUnit) < PARAM(1))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
    }
    sub_000000014042C680((Game*)pGame, (Unit*)pUnit, PARAM(3));
''')
F('140490130','Attacks beside its target, otherwise uses its skill in reach or walks up, each at its chance, or stalls.',['TDAMN','TADMN','TAMND','TANMD','TAMDN','TDANM'],'''
    @S@
''',axes=dict(S=['''if (pAiTickParam->bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
    }
    else
    {
        if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < PARAM(2) && AI_RollPercentage(pUnit) < PARAM(3))
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            return;
        }
        if (AI_RollPercentage(pUnit) < PARAM(1))
        {
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
            return;
        }
    }
    IDLE(15);''','''if (pAiTickParam->bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        IDLE(15);
        return;
    }
    if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < PARAM(2) && AI_RollPercentage(pUnit) < PARAM(3))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(1))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    IDLE(15);''']),needs='idle')
for _k in ('unit','mode','hit'): Q[_k]=Q[_k].replace('dwMode','mode')
Q['tables']=Q['tables'].replace('inline D2DataTablesStrc* DATATBLS','__forceinline D2DataTablesStrc* DATATBLS')
Q['unitxy']=Q['unitxy'].replace('inline int CLIENTS','__forceinline int CLIENTS')
Q['unit']=Q['unit'].replace('    char unk0x90[0x100 - 0x90];','    char unk0x90[0xD8 - 0x90];\n    D2GameStrc* pUnkD8;                     // 0xD8\n    char unk0xE0[0x100 - 0xE0];')
Q['skillrec']=Q['skillrec'].replace('    char unk0x10[0x38 - 0x10];','    char unk0x10[0x2C - 0x10];\n    int nTargetType;                        // 0x2C\n    char unk0x30[0x38 - 0x30];')
Q['skill']+='struct Skill;\nSkill* sub_000000014028FD60(Unit*, int);   // 0x000000014028FD60\n'
FIND='''inline D2SkillStrc* SKILLS_GetOwnSkill(D2UnitStrc* pUnit, int nSkillId)
{
@FO@
}
inline D2SkillStrc* SKILLS_FindOwnSkill(D2UnitStrc* pUnit, int nSkillId)
{
    D2SkillStrc* pSkill = SKILLS_GetOwnSkill(pUnit, nSkillId);
    if (pSkill)
        return pSkill;
    return nullptr;
}
inline D2SkillStrc* SKILLS_GetOrAdd(D2UnitStrc* pUnit, int nSkillId)
{
    D2SkillStrc* pSkill = SKILLS_GetOwnSkill(pUnit, nSkillId);
    if (pSkill)
        return pSkill;
    return (D2SkillStrc*)sub_000000014028FD60((Unit*)pUnit, nSkillId);
}
inline void SKILLS_SetOwnLevel(D2UnitStrc* pUnit, int nSkillId, int nLevel)
{
    D2SkillStrc* pSkill = SKILLS_GetOwnSkill(pUnit, nSkillId);
    if (!pSkill)
    {
        pSkill = (D2SkillStrc*)sub_000000014028FD60((Unit*)pUnit, nSkillId);
        if (!pSkill)
            return;
    }
    pSkill->nSkillLevel = nLevel;
}
inline void SKILLS_SetOwnLevel2(D2UnitStrc* pUnit, int nSkillId, int nLevel)
{
    D2SkillStrc* pSkill = SKILLS_GetOwnSkill(pUnit, nSkillId);
    if (pSkill)
    {
        pSkill->nSkillLevel = nLevel;
        return;
    }
    pSkill = (D2SkillStrc*)sub_000000014028FD60((Unit*)pUnit, nSkillId);
    if (pSkill)
        pSkill->nSkillLevel = nLevel;
}
'''
F('140492200','Gives the unit its summoning skill at a set level, casts it below itself, and notes when it may do so again.',[''],'''@AA@
@CA@
    sub_000000014028F470((Unit*)pUnit, 286, 0);
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromSkillId(pUnit, 286);
    D2_ASSERT(pSkill);
    pSkill->nTargetType = nValue;
    @GG@
    const int nY = CLIENTS_GetUnitY(pUnit) + 13;
    const int nX = CLIENTS_GetUnitX(pUnit);
    AITACTICS_UseSkill(pGame, pUnit, 10, 286, nullptr, nX, nY);
    ++pAiTickParam->pAiControl->dwAiParam[0];
    pAiTickParam->pAiControl->dwAiParam[2] = pGame->frame + 100;
    pAiTickParam->pAiControl->dwAiParam[1] |= 2;
    pAiTickParam->pAiControl->dwAiParam[1] &= ~1;
''',sig='void sub_%016X(D2UnitStrc* pUnit, int nValue, D2AiTickParamStrc* pAiTickParam)',needs='game unitxy skillrec assert useskill skill',PRE=(FIND,H_SKILL),extra='''void sub_000000014028F470(Unit*, int, int);   // 0x000000014028F470
''',axes=dict(ORD=[''],CA=['''    D2SkillStrc* pOwnSkill = SKILLS_FindOwnSkill(pUnit, 286);
    if (!pOwnSkill)
        pOwnSkill = (D2SkillStrc*)sub_000000014028FD60((Unit*)pUnit, 286);
    if (pOwnSkill)
        pOwnSkill->nSkillLevel = 1;''','    D2SkillStrc* pOwnSkill = SKILLS_GetOwnSkill(pUnit, 286);\n    if (!pOwnSkill)\n        pOwnSkill = (D2SkillStrc*)sub_000000014028FD60((Unit*)pUnit, 286);\n    if (pOwnSkill)\n        pOwnSkill->nSkillLevel = 1;','''    D2SkillStrc* pOwnSkill = SKILLS_GetOwnSkill(pUnit, 286);
    if (pOwnSkill || (pOwnSkill = (D2SkillStrc*)sub_000000014028FD60((Unit*)pUnit, 286)) != nullptr)
        pOwnSkill->nSkillLevel = 1;''','''    SKILLS_SetOwnLevel(pUnit, 286, 1);''','''    SKILLS_SetOwnLevel2(pUnit, 286, 1);''','''    if (D2SkillStrc* pOwnSkill = SKILLS_GetOrAdd(pUnit, 286))
        pOwnSkill->nSkillLevel = 1;''','''    D2SkillStrc* pOwnSkill = nullptr;
    if (pUnit->pSkills)
    {
        for (pOwnSkill = pUnit->pSkills->pFirstSkill; pOwnSkill; pOwnSkill = pOwnSkill->pNextSkill)
        {
            if (pOwnSkill->pSkillsTxt->nSkillId == 286 && pOwnSkill->nOwnerGUID == -1)
                break;
        }
    }
    if (!pOwnSkill)
        pOwnSkill = (D2SkillStrc*)sub_000000014028FD60((Unit*)pUnit, 286);
    if (pOwnSkill)
        pOwnSkill->nSkillLevel = 1;'''],AA=['    D2_ASSERT(pUnit);',''],GG=['D2GameStrc* pGame = pUnit->pUnkD8;'],FO=['''    D2SkillStrc* pOwnSkill = nullptr;
    if (pUnit->pSkills)
    {
        for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        {
            if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1)
            {
                pOwnSkill = pSkill;
                break;
            }
        }
    }
    return pOwnSkill;''','''    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    while (true)
    {
        if (!pSkill)
            return nullptr;
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1)
            break;
        pSkill = pSkill->pNextSkill;
    }
    return pSkill;''','''    if (!pUnit->pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId != nSkillId || pSkill->nOwnerGUID != -1)
            continue;
        return pSkill;
    }
    return nullptr;''','''    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1)
            break;
    }
    return pSkill;''','''    D2SkillStrc* pSkill = pUnit->pSkills ? pUnit->pSkills->pFirstSkill : nullptr;
    while (pSkill && (pSkill->pSkillsTxt->nSkillId != nSkillId || pSkill->nOwnerGUID != -1))
        pSkill = pSkill->pNextSkill;
    return pSkill;''','''    if (pUnit->pSkills)
    {
        D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
        while (pSkill)
        {
            if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1)
                return pSkill;
            pSkill = pSkill->pNextSkill;
        }
    }
    return nullptr;''','''    if (!pUnit->pSkills)
        return nullptr;
    for (D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1)
            return pSkill;
    }
    return nullptr;''','''    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    while (pSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1)
            break;
        pSkill = pSkill->pNextSkill;
    }
    return pSkill;''']))
Q['mon']=Q['mon'].replace('''    struct AiCommand* pCommands;            // 0x50
''','''    struct AiCommand* pCommands;            // 0x50
    char unk0x58[0x80 - 0x58];
    int nSpawnMonsterId;                    // 0x80
''')
F('1404B4350','Hatches a monster at its own place from time to time, a set number of times, and then dies.',['TDMKN','TDKMN','TDMNK'],'''
    if (pTarget)
    {
        if ((pAiControl->nSpawnMonsterId == -1 && !sub_00000001404B4090(pGame, pUnit, &pAiControl->nSpawnMonsterId)) @DC@)
        {
            if (pUnit)
                pUnit->dwFlags |= 0x20000;
            AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
            return;
        }
        if (nDistance <= 20)
        {
            @PG@
        }
    }
    IDLE(20);
''',needs='game unitxy assert room tables canspawn',PRE=(),extra='''bool sub_00000001404B4090(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pMonsterId);   // 0x00000001404B4090
int sub_000000014042C2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, unsigned long long pTarget);   // 0x000000014042C2B0
''',axes=dict(DC=[''],PG=['''if (pAiControl->dwAiParam[1] >= PARAM(2))
            {
                if (pUnit)
                    pUnit->dwFlags |= 0x20000;
                AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
                return;
            }
            @AB@
            if (nElapsed >= PARAM(0))
            {
                pAiControl->dwAiParam[0] = pGame->frame;
                const int nY = CLIENTS_GetUnitY(pUnit);
                const int nX = CLIENTS_GetUnitX(pUnit);
                if (MONSTERSPAWN_CanSpawnMonster(pGame->nVersion, 528, UNITS_GetRoom(pUnit), nX, nY))
                {
                    ++pAiControl->dwAiParam[1];
                    sub_000000014042C2B0(pGame, pUnit, 167, (unsigned long long)pTarget);
                    return;
                }
            }'''],AB=['int nElapsed = pGame->frame - pAiControl->dwAiParam[0];\n            if (nElapsed < 0)\n                nElapsed = -nElapsed;','const int nFrames = pGame->frame - pAiControl->dwAiParam[0];\n            const int nElapsed = nFrames >= 0 ? nFrames : -nFrames;','const int nFrames = pGame->frame - pAiControl->dwAiParam[0];\n            const int nElapsed = nFrames < 0 ? -nFrames : nFrames;','const int nElapsed = pGame->frame - pAiControl->dwAiParam[0] >= 0 ? pGame->frame - pAiControl->dwAiParam[0] : pAiControl->dwAiParam[0] - pGame->frame;'],DUMMY=['']))
GXY='''@IV@ int GX(D2UnitStrc* pUnit)
{
    @GVX@
}
@IV@ int GY(D2UnitStrc* pUnit)
{
    @GVY@
}
'''
F('1404B6F40','Carries out the command that lays a unit down three steps away: notes the place once, kills the unit, and sets the next step.',[''],'''    AiCommand* pCommand = sub_0000000140339B40(pGame, pUnit, 3);
    @CC@
    @PL@
    @K@
    @ST9@
    sub_000000014042C5B0(pGame, pUnit, 1);
    return 1;
''',needs='gamef unitxy command cmdget attackxy idle',sig='int sub_%016X(D2GameStrc* pGame, D2UnitStrc* pUnit)',extra='''int sub_0000000140428490(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140428490
int sub_000000014038BB20(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014038BB20
int sub_0000000140428500(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140428500
int sub_000000014038BB80(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014038BB80
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
''',axes=dict(ORD=[''],PL=['pCommand->nTargetType = GX(pUnit) + 3;\n    pCommand->y = GY(pUnit) + 3;','const int nTargetX = GX(pUnit) + 3;\n    pCommand->nTargetType = nTargetX;\n    const int nTargetY = GY(pUnit) + 3;\n    pCommand->y = nTargetY;','pCommand->nTargetType = GX(pUnit);\n    pCommand->nTargetType += 3;\n    pCommand->y = GY(pUnit);\n    pCommand->y += 3;','pCommand->nTargetType = 3 + GX(pUnit);\n    pCommand->y = 3 + GY(pUnit);'],CC=['if (!pCommand || pCommand->nTargetType || pCommand->y)\n        return 0;','if (!pCommand)\n        return 0;\n    if (pCommand->nTargetType != 0 || pCommand->y != 0)\n        return 0;'],IV=['inline','__forceinline'],GVX=['switch (pUnit->dwUnitType)\n    {\n    case 2:\n    case 4:\n    case 5:\n        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;\n    default:\n        return pUnit->pPath ? pUnit->pPath->nXPos : 0;\n    }','switch (pUnit->dwUnitType)\n    {\n    case 2:\n    case 4:\n    case 5:\n        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;\n    }\n    D2PathStrc* pPath = pUnit->pPath;\n    if (!pPath)\n        return 0;\n    return pPath->nXPos;','const int nType = pUnit->dwUnitType;\n    if (nType == 2 || nType == 4 || nType == 5)\n        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;\n    if (pUnit->pPath)\n        return pUnit->pPath->nXPos;\n    return 0;','switch (pUnit->dwUnitType)\n    {\n    case 0:\n    case 1:\n    case 3:\n        return pUnit->pPath ? pUnit->pPath->nXPos : 0;\n    default:\n        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;\n    }'],GVY=['switch (pUnit->dwUnitType)\n    {\n    case 2:\n    case 4:\n    case 5:\n        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;\n    default:\n        return pUnit->pPath ? pUnit->pPath->nYPos : 0;\n    }','switch (pUnit->dwUnitType)\n    {\n    case 2:\n    case 4:\n    case 5:\n        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;\n    }\n    D2PathStrc* pPath = pUnit->pPath;\n    if (!pPath)\n        return 0;\n    return pPath->nYPos;','const int nType = pUnit->dwUnitType;\n    if (nType == 2 || nType == 4 || nType == 5)\n        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;\n    if (pUnit->pPath)\n        return pUnit->pPath->nYPos;\n    return 0;','switch (pUnit->dwUnitType)\n    {\n    case 0:\n    case 1:\n    case 3:\n        return pUnit->pPath ? pUnit->pPath->nYPos : 0;\n    default:\n        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;\n    }'],ST9=['pCommand->nKind = 1;\n    pCommand->nNext = 0;','pCommand->nNext = 0;\n    pCommand->nKind = 1;'],K=['''const int bOther = pUnit->dwClassId != 527;
    if (!(bOther ? sub_0000000140428490 : sub_000000014038BB20)(pGame, pUnit))
    {
        (bOther ? sub_0000000140428500 : sub_000000014038BB80)(pGame, pUnit);
        STATLIST_SetUnitStat(pUnit, 6, 0, 0);
        @XY@
    }''','''const int nClassId = pUnit->dwClassId;
    if (!(nClassId != 527 ? sub_0000000140428490 : sub_000000014038BB20)(pGame, pUnit))
    {
        (nClassId != 527 ? sub_0000000140428500 : sub_000000014038BB80)(pGame, pUnit);
        STATLIST_SetUnitStat(pUnit, 6, 0, 0);
        @XY@
    }''','''if (!(pUnit->dwClassId == 527 ? sub_000000014038BB20(pGame, pUnit) : sub_0000000140428490(pGame, pUnit)))
    {
        if (pUnit->dwClassId == 527)
            sub_000000014038BB80(pGame, pUnit);
        else
            sub_0000000140428500(pGame, pUnit);
        STATLIST_SetUnitStat(pUnit, 6, 0, 0);
        @XY@
    }''','''const int bSpecial = pUnit->dwClassId == 527;
    if (!(bSpecial ? sub_000000014038BB20 : sub_0000000140428490)(pGame, pUnit))
    {
        (bSpecial ? sub_000000014038BB80 : sub_0000000140428500)(pGame, pUnit);
        STATLIST_SetUnitStat(pUnit, 6, 0, 0);
        @XY@
    }'''],XY=['const int nY = GY(pUnit);\n        const int nX = GX(pUnit);\n        AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 12, nX, nY);']),PRE=(GXY,),okx=lambda c:c['GVX']==c['GVY'])
F('1404B4090','Picks what the unit is to hatch: a random kind of its area that may appear there, the first one that may, or a fixed one.',[''],'''@B@
''',sig='bool sub_%016X(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pMonsterId)',needs='game tables assert unit',extra='')  if 0 else None
