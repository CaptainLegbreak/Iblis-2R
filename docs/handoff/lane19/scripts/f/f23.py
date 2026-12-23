import sys; sys.path.insert(0,'/home/claude/s')
import os,aip
_a=sys.argv; sys.argv=['f15.py','NONE']
exec(open('/home/claude/s/f/f15.py').read())
sys.argv=_a; W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
ROOM='''struct D2LevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
'''
TOWN='''inline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    switch (pRoom->data->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    default:
        return 0;
    }
}
'''
IF=['inline','__forceinline']
STR='''            if (AI_RollPercentage(pUnit) < 20)
                AITACTICS_WalkCloseToUnit(pGame, pUnit, 5);
            else
                IDLE(10);
'''
S2='''    if (AI_RollPercentage(pUnit) < 20)
        AITACTICS_WalkCloseToUnit(pGame, pUnit, 5);
    else
        IDLE(10);
'''
TT=['''        if (pTarget)
        {
            if (bInMeleeRange)
            {
                if (AI_RollPercentage(pUnit) < 80)
                {
                    @AT@
                }
                else
                {
                    IDLE(10);
                }
            }
            else if (AI_RollPercentage(pUnit) < 30)
            {
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
            }
            else
            {
                IDLE(10);
            }
            return;
        }
    }
'''+S2,'''        if (pTarget)
        {
            if (bInMeleeRange)
            {
                if (AI_RollPercentage(pUnit) < 80)
                {
                    @AT@
                    return;
                }
            }
            else if (AI_RollPercentage(pUnit) < 30)
            {
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
                return;
            }
            IDLE(10);
            return;
        }
    }
'''+S2,'''        if (pTarget)
        {
            if (bInMeleeRange)
            {
                if (AI_RollPercentage(pUnit) < 80)
                {
                    @AT@
                    return;
                }
                IDLE(10);
                return;
            }
            if (AI_RollPercentage(pUnit) < 30)
            {
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
                return;
            }
            IDLE(10);
            return;
        }
    }
'''+S2,'''        if (pTarget)
        {
            if (bInMeleeRange)
            {
                if (AI_RollPercentage(pUnit) < 80)
                {
                    @AT@
                    return;
                }
            }
            else if (AI_RollPercentage(pUnit) < 30)
            {
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
                return;
            }
        }
        else if (AI_RollPercentage(pUnit) < 20)
        {
            AITACTICS_WalkCloseToUnit(pGame, pUnit, 5);
            return;
        }
    }
    else if (AI_RollPercentage(pUnit) < 20)
    {
        AITACTICS_WalkCloseToUnit(pGame, pUnit, 5);
        return;
    }
    IDLE(10);
''']
TT+=['''        if (pTarget)
        {
            if (bInMeleeRange)
            {
                if (AI_RollPercentage(pUnit) < 80)
                {
                    @AT@
                    return;
                }
                goto idle;
            }
            if (AI_RollPercentage(pUnit) < 30)
            {
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
                return;
            }
            goto idle;
        }
    }
    if (AI_RollPercentage(pUnit) < 20)
    {
        AITACTICS_WalkCloseToUnit(pGame, pUnit, 5);
        return;
    }
idle:
    IDLE(10);
''','''        if (pTarget)
        {
            if (bInMeleeRange ? AI_RollPercentage(pUnit) >= 80 : AI_RollPercentage(pUnit) >= 30)
            {
                IDLE(10);
                return;
            }
            if (bInMeleeRange)
            {
                @AT@
                return;
            }
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
            return;
        }
    }
'''+S2]
TT=[TT[4],TT[3],TT[1]]
TT=[t.replace('AI_RollPercentage(pUnit) < 80','@R80@ < 80').replace('AI_RollPercentage(pUnit) < 30','@R30@ < 30').replace('AI_RollPercentage(pUnit) < 20','@LAST@ < 20') for t in TT]
RF=['(int)(SEED_Roll(pSeed) % 100)','(int)SEED_RollLimitedRandomNumber(pSeed, 100)','(int)(SEED_Roll(&pUnit->pSeed) % 100)','(int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100)','AI_RollPercentage(pUnit)','AI_RollPercentage2(pUnit)']
SL=[]
for st in ST:
    for e in R[:3]:
        for rt in ('unsigned int','int'):
            SL.append('inline unsigned int SEED_Roll(D2SeedStrc* pSeed)\n{\n'+e+st+'    return (unsigned int)nSeed;\n}\ninline '+rt+' SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)\n{\n    if (nMax <= 0)\n        return 0;\n    if ((nMax - 1) & nMax)\n        return SEED_Roll(pSeed) % (unsigned int)nMax;\n    return SEED_Roll(pSeed) & (nMax - 1);\n}\n')
if not W or '1404B7880' in W:
    aip.Q['room']=ROOM
    F('1404B7880','A town fighter: outside town attacks or walks to a target it finds, by its third AI parameters; otherwise strolls near where it stands.',[''],'''
    if (!pUnit || pUnit->mode != 1)
    {
        AITACTICS_IdleInNeutralMode(pGame, pUnit, 5);
        return;
    }
@PS@@LO@    if (!DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit)))
    {
        int nDistance;
        int bInMeleeRange;
        D2UnitStrc* pTarget = sub_0000000140414D20(pGame, pUnit, pAiTickParam->pAiControl, &nDistance, &bInMeleeRange, nDifficulty);
@TT@''',axes=dict(TT=TT,SL=SL,PS=['    D2SeedStrc* pSeed = &pUnit->pSeed;\n','    D2SeedStrc* const pSeed = &pUnit->pSeed;\n'],LAST=RF,R80=RF,R30=RF,LO=[LOC['N'],LOC['N']+LOC['M']],IF=IF,AT=['''if (pUnit->dwFlags & 0x200)
                    {
                        const int nMode = @MS@->wAiParam[2][nDifficulty];
                        const int nSkill = @MS@->wAiParam[1][nDifficulty];
                        if (nSkill > 0)
                            AITACTICS_UseSkill(pGame, pUnit, @MS@->nSkillMode[nSkill - 1], @MS@->nSkill[nSkill - 1], pTarget, 0, 0);
                        else
                            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, nMode, pTarget);
                    }
                    else
                    {
                        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                    }''','''if (pUnit->dwFlags & 0x200)
                    {
                        const int nSkill = @MS@->wAiParam[1][nDifficulty];
                        const int nMode = @MS@->wAiParam[2][nDifficulty];
                        if (nSkill > 0)
                            AITACTICS_UseSkill(pGame, pUnit, @MS@->nSkillMode[nSkill - 1], @MS@->nSkill[nSkill - 1], pTarget, 0, 0);
                        else
                            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, nMode, pTarget);
                    }
                    else
                    {
                        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                    }''','''if (pUnit->dwFlags & 0x200)
                    {
                        D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
                        const short nSkill = pMonStatsTxt->wAiParam[1][nDifficulty];
                        const int nMode = pMonStatsTxt->wAiParam[2][nDifficulty];
                        if (nSkill > 0)
                        {
                            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[nSkill - 1], pMonStatsTxt->nSkill[nSkill - 1], pTarget, 0, 0);
                            return;
                        }
                        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, nMode, pTarget);
                    }
                    else
                    {
                        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                    }''','''int nMode = 4;
                    if (pUnit->dwFlags & 0x200)
                    {
                        const int nSkill = @MS@->wAiParam[1][nDifficulty];
                        nMode = @MS@->wAiParam[2][nDifficulty];
                        if (nSkill > 0)
                        {
                            AITACTICS_UseSkill(pGame, pUnit, @MS@->nSkillMode[nSkill - 1], @MS@->nSkill[nSkill - 1], pTarget, 0, 0);
                            return;
                        }
                    }
                    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, nMode, pTarget);''','''if (pUnit->dwFlags & 0x200)
                    {
                        const short nSkill = @MS@->wAiParam[1][nDifficulty];
                        const int nMode = @MS@->wAiParam[2][nDifficulty];
                        if (nSkill > 0)
                            AITACTICS_UseSkill(pGame, pUnit, @MS@->nSkillMode[nSkill - 1], @MS@->nSkill[nSkill - 1], pTarget, 0, 0);
                        else
                            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, nMode, pTarget);
                    }
                    else
                    {
                        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                    }''','''if (pUnit->dwFlags & 0x200)
                    {
                        const short nSkill = @MS@->wAiParam[1][nDifficulty];
                        const int nMode = @MS@->wAiParam[2][nDifficulty];
                        if (nSkill > 0)
                        {
                            AITACTICS_UseSkill(pGame, pUnit, @MS@->nSkillMode[nSkill - 1], @MS@->nSkill[nSkill - 1], pTarget, 0, 0);
                            return;
                        }
                        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, nMode, pTarget);
                        return;
                    }
                    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);'''],MS=['pMonStatsTxt','pAiTickParam->pMonstatsTxt']),okx=lambda c:(c['MS']==1)==(c['LO']==0) and c['LO']==0 and c['IF']==0 and c['TT']==0 and c['PS']==0 and c['SL'] in (0,6) and c['R80']==c['R30']==c['LAST']==0,
 rp=[0,2,4,9,14],extra='@SL@inline int AI_RollPercentage2(D2UnitStrc* pUnit)\n{\n    return SEED_Roll(&pUnit->pSeed) % 100;\n}\n'+TOWN+FREE+'D2UnitStrc* sub_0000000140414D20(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pTargetArgs, int* pDistance, void* pSearchArgs, unsigned char nFlags);   // 0x0000000140414D20\n',needs='event game attack walkf useskill mode walkclose')
RLB=[]
for a in ('    D2_ASSERT(pUnit);\n',''):
    for st in ST:
        RLB.append('inline unsigned int AI_RollUnitSeedB(D2UnitStrc* pUnit)\n{\n'+(R[0]+st).replace('pSeed->','pUnit->pSeed.')+'    return (unsigned int)nSeed;\n}\ninline unsigned int AI_RollLimitedB(D2UnitStrc* pUnit, int nMax)\n{\n'+a+'    if (nMax <= 0)\n        return 0;\n    if ((nMax - 1) & nMax)\n        return AI_RollUnitSeedB(pUnit) % (unsigned int)nMax;\n    return AI_RollUnitSeedB(pUnit) & (nMax - 1);\n}\n')
DEADX='''inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (pUnit->dwFlags & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}
inline D2UnitStrc* UNITS_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
@OW@
}
void sub_000000014023CB20(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x000000014023CB20
struct RemovedIdentity
{
    int nUnitType;
    int nUnitId;
};
inline void RecordRemoved(D2ActiveRoomStrc* pRoom, RemovedIdentity tIdentity)
{
    sub_000000014023CB20(pRoom, tIdentity.nUnitType, tIdentity.nUnitId);
}
void sub_000000014027E980(D2UnitStrc* pUnit);   // 0x000000014027E980
void sub_00000001402AA400(D2UnitStrc* pUnit);   // 0x00000001402AA400
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
@RL@'''
if not W or '140492F80' in W:
    aip.Q['unit']=aip.Q['unit'].replace('    char unk0x90[0x100 - 0x90];','    char unk0x90[0xE8 - 0x90];\n    int dwOwnerType;                        // 0xE8\n    int dwOwnerGUID;                        // 0xEC\n    char unk0xF0[0x100 - 0xF0];')
    F('140492F80','A summoned monster that dies with its owner or when its time is up; until then it attacks beside its target at a chance or stalls.',[''],'''
    D2UnitStrc* pOwner = UNITS_GetOwner(pGame, pUnit);
    if (!pOwner || UNITS_IsDead(pOwner))
    {
        SUNITDMG_KillMonster(pGame, pUnit, nullptr, 1);
        return;
    }
@LO@
@DU@
    if (UNITS_IsDead(pUnit))
    {
        EVENT_FreeThinkEvents(pGame, pUnit);
@CB@
        sub_000000014027E980(pUnit);
        sub_00000001402AA400(pUnit);
        Remove(pGame, pUnit);
        return;
    }
    if (pGame->frame > pAiTickParam->pAiControl->dwAiParam[2])
    {
        SUNITDMG_KillMonster(pGame, pUnit, nullptr, 1);
        return;
    }
@EN@
'''.replace('    if (!pAiControl->dw','    if (!pAiControl->dw'),axes=dict(LO=[''.join(LOC[c] for c in o) for o in ('TMCN','TMNC','TCMN')],EN=['''    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        IDLE(PARAM(1));
        return;
    }
    IDLE(PARAM(1));''','''    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            IDLE(PARAM(1));
    }
    else
    {
        IDLE(PARAM(1));
    }''','''    if (!bCombat)
    {
        IDLE(PARAM(1));
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(0))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    IDLE(PARAM(1));''','''    if (bCombat && AI_RollPercentage(pUnit) < PARAM(0))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    IDLE(PARAM(1));''','''    if (bCombat && AI_RollPercentage(pUnit) < PARAM(0))
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
    else
        IDLE(PARAM(1));''','''    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
    }
    IDLE(PARAM(1));''','''    if (!bCombat || AI_RollPercentage(pUnit) >= PARAM(0))
    {
        IDLE(PARAM(1));
        return;
    }
    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);'''],BC=['bCombat'],DU=['''    if (!pAiTickParam->pAiControl->dwAiParam[2])
    {
        const int nDuration = PARAM(2);
        pAiTickParam->pAiControl->dwAiParam[2] = pGame->frame + 25 * (nDuration + (int)AI_RollLimitedB(pUnit, nDuration));
    }''','''    if (!pAiTickParam->pAiControl->dwAiParam[2])
    {
        const int nDuration = PARAM(2);
        pAiTickParam->pAiControl->dwAiParam[2] = pGame->frame + ((int)AI_RollLimitedB(pUnit, nDuration) + nDuration) * 25;
    }'''],CB=['''        RecordRemoved(UNITS_GetRoom(pUnit), RemovedIdentity { pUnit->dwUnitType, pUnit->dwUnitId });''','''        const RemovedIdentity tIdentity = { pUnit->dwUnitType, pUnit->dwUnitId };
        RecordRemoved(UNITS_GetRoom(pUnit), tIdentity);''','''        const int nUnitId = pUnit->dwUnitId;
        const int nUnitType = pUnit->dwUnitType;
        sub_000000014023CB20(UNITS_GetRoom(pUnit), nUnitType, nUnitId);''','''        const int nUnitType = pUnit->dwUnitType;
        const int nUnitId = pUnit->dwUnitId;
        sub_000000014023CB20(UNITS_GetRoom(pUnit), nUnitType, nUnitId);'''],IF=IF[:1],RL=RLB,OW=['    if (!pUnit || !(pUnit->secondaryFlags & 0x400))\n        return nullptr;\n    return sub_00000001403772D0(pGame, pUnit->dwOwnerType, pUnit->dwOwnerGUID);']),extra=DEADX+FREE,needs='event game attack mode server kill room',limit=1600)
