import sys; sys.path.insert(0,'/home/claude/s')
import os,aip
_a=sys.argv; sys.argv=['f15.py','NONE']
exec(open('/home/claude/s/f/f15.py').read())
sys.argv=_a; W=sys.argv[1:]
Q['event']=Q['event'].replace('''    char unk0x01[0x38 - 0x01];
''','''    char unk0x01[0x04 - 0x01];
    int nFrame;                             // 0x04
    char unk0x08[0x38 - 0x08];
''')
# CH(n): a roll against an AI parameter; its form is the axis CHF, rolled through a seed pointer that is a local (PS) or not
CHF=['(int)(AI_RollSeed(&pUnit->pSeed) % 100)','(int)(AI_RollSeed(pSeed) % 100)','AI_RollPercentage(pUnit)','(int)SEED_RollLimitedRandomNumber(pSeed, 100)']
def F(va,c,order,body,**k):
    if W and va not in W: return
    body=re.sub(r'\bCH\((\d)\)',r'@CHF@ < PARAM(\1)',body); ax=k.setdefault('axes',{})
    for a in ax: ax[a]=[re.sub(r'\bCH\((\d)\)',r'@CHF@ < PARAM(\1)',x) for x in ax[a]]
    ax['CHF']=[c_ for i,c_ in enumerate(CHF)]; ax['PS']=['','    D2SeedStrc* pSeed = &pUnit->pSeed;\n']
    if '@PS@' not in body: body='@PS@'+body.lstrip('\n')
    o0=k.pop('okx',None); k['okx']=lambda c:(c['CHF'] in (1,3))==(c['PS']==1) and (o0 is None or o0(c))
    k['extra']=aip.RLIM+k.get('extra','')
    FN(va,c,order,body,**k)
EVF='''__forceinline int EVENT_GetEventFrame(D2UnitStrc* pUnit, int nType)
{
@EF@
}
'''
EF=['''    int nFrame = 0;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pEvent->pNext)
    {
        if (pEvent->type == nType && pEvent->nFrame > 0 && (pEvent->nFrame < nFrame || !nFrame))
            nFrame = pEvent->nFrame;
    }
    return nFrame;''','''    int nFrame = 0;
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == nType && pEvent->nFrame > 0 && (pEvent->nFrame < nFrame || !nFrame))
            nFrame = pEvent->nFrame;
        pEvent = pNext;
    }
    return nFrame;''']
HULK='''            AITACTICS_UseSkill(pGame, pUnit, 5, pMonStatsTxt->nSkill[0], pTarget, 0, 0);
            const int nEventFrame = EVENT_GetEventFrame(pUnit, 1);
            if (nEventFrame > pGame->frame)
                sub_000000014042C680((Game*)pGame, (Unit*)pUnit, nEventFrame + PARAM(4) - pGame->frame);
'''
F('14049D070','AITHINK_Fn027_ThornHulk: pounds its target several times in a row at a chance, otherwise attacks one of two ways or steps up to it; away from it walks up.',['TAKNM','TAMKN','TKAMN','TAKMN'],'''
    if (!pAiTickParam->bCombat || !pTarget)
    {
        pAiControl->dwAiParam[0] = 0;
        AITACTICS_SetAiParam(pUnit, 13, 0, 0);
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    if (pAiControl->dwAiParam[0] > 0)
    {
'''+HULK.replace('\n    ','\n')[4:]+'''        --pAiControl->dwAiParam[0];
        if (pAiControl->dwAiParam[0] <= 0)
            pAiControl->dwAiParam[1] = 3;
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(0))
    {
@MA@
        return;
    }
    if (CH(2))
    {
        AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
        return;
    }
    IDLE(15);
''',axes=dict(EF=EF,MA=['''        if (pAiControl->dwAiParam[1] > 0 || !(CH(3)))
        {
            --pAiControl->dwAiParam[1];
            if (CH(1))
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            else
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        }
        else
        {
'''+HULK+'''            pAiControl->dwAiParam[0] = PARAM(5);
        }''','''        if (pAiControl->dwAiParam[1] <= 0 && CH(3))
        {
'''+HULK+'''            pAiControl->dwAiParam[0] = PARAM(5);
            return;
        }
        --pAiControl->dwAiParam[1];
        if (CH(1))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        else
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);''']),extra=EVF,needs='event game walkf wait2 attack',limit=1500)
QS='''struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char unk0x04[0x08 - 0x04];
    struct D2GameStrc* pGame;               // 0x008
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x011
    char unk0x12;                           // 0x012
    unsigned char nState;                   // 0x013
    char unk0x14[0x1C - 0x14];
    unsigned char nStatusFlags;             // 0x01C
    char unk0x1D[0x310 - 0x1D];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
'''
if not W or '1404A4860' in W:
    _g,_m=Q['game'],Q['mon']
    for g in ('game','gamef'): Q[g]=QS+'''struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x170 - 0x107];
    int frame;                              // 0x170
    char unk0x174[0x21D8 - 0x174];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
'''
    Q['mon']=Q['mon'].replace('    char unk0x00[0x90];\n    short wAiParam','    char unk0x00[0x8A];\n    unsigned char nAIdel[3];                // 0x8A\n    char unk0x8D[0x90 - 0x8D];\n    short wAiParam')
    SK='''AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, nX, nY);
                pAiControl->dwAiParam[1] = PARAM(4);
                pAiControl->dwAiParam[2] = PARAM(5);
'''
    F('1404A4860','AITHINK_Fn055_Izual: starts its quest, then swings at its target between novas, which it casts by chance in and out of melee.',['DCTANKM','DCTANMK','DCTAMNK'],'''
@PS@    const int nX = CLIENTS_GetUnitX(pTarget);
    const int nY = CLIENTS_GetUnitY(pTarget);
    if (!pAiControl->dwAiParam[0])
    {
        pAiControl->dwAiParam[0] = 1;
        ACT4Q1_OnIzualActivated(pGame);
    }
    if (pAiControl->dwAiParam[1])
    {
        IDLE(pAiControl->dwAiParam[1]);
        pAiControl->dwAiParam[1] = 0;
        return;
    }
    if (!bCombat)
    {
        if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < 10)
        {
            if (pAiControl->dwAiParam[2] > 0)
            {
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
                return;
            }
            if (CH(2))
            {
                '''+SK+'''                return;
            }
        }
        if (pAiControl->dwAiParam[2] <= 0 && !(CH(1)))
        {
            if (nDistance > 10)
                sub_000000014042D620(pGame, pUnit, pTarget, 2, 6, 9);
            else
                IDLE(pMonStatsTxt->nAIdel[nDifficulty]);
            return;
        }
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    if (pAiControl->dwAiParam[2] <= 0 && !(CH(0)))
    {
        pAiControl->dwAiParam[2] = 0;
        if (pMonStatsTxt->nSkill[0] < 0 || !(CH(3)))
        {
            IDLE(pMonStatsTxt->nAIdel[nDifficulty]);
        }
        else
        {
            '''+SK+'''        }
        return;
    }
    if (pAiControl->dwAiParam[2] > 0)
        --pAiControl->dwAiParam[2];
    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
''',extra='''typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0
int sub_00000001404318D0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001404318D0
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
inline void ACT4Q1_OnIzualActivated(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 22);
    if (!pQuestData || !pQuestData->bNotIntro || pQuestData->nState >= 2)
        return;
@QA@
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<UnitCallback_140378CE0>(sub_00000001404318D0));
}
''',axes=dict(QA=['    pQuestData->nState = 2;\n    pQuestData->nStatusFlags = 0;','    pQuestData->nStatusFlags = 0;\n    pQuestData->nState = 2;']),needs='walkf attack escape',limit=1500)
    Q['mon']=_m
TH='''        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], @K0@, pTarget, 0, 0);
        AITACTICS_Idle(pGame, pUnit, %d);
        pAiControl->dwAiParam[1] = pGame->frame + 25 * PARAM(2);
        pAiControl->dwAiParam[2] = 1;
        return;
'''
F('1404A55B0','AITHINK_Fn057_TentacleHead: goes under when nothing is near, comes up again after a while and attacks whatever it finds beside it.',['VCTAMNK','VCTANMK','VCTAMKN'],'''
@S0@    if (@K0@ >= 0 && !pAiControl->dwAiParam[2])
    {
'''+TH%8+'''    }
    if (@K0@ >= 0 && pAiControl->dwAiParam[2] == 2 && pGame->frame > pAiControl->dwAiParam[1])
    {
        if (nDistance > PARAM(5) || !bCombat && CH(1))
        {
    '''+(TH%20).replace('\n','\n    ').rstrip(' ')+'''        }
    }
    if (@K1@ >= 0 && pAiControl->dwAiParam[2] == 1 && pGame->frame > pAiControl->dwAiParam[1] && (bCombat || nDistance < PARAM(5)))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], @K1@, pUnit, 0, 0);
        pAiControl->dwAiParam[1] = pGame->frame + 25 * PARAM(3);
        pAiControl->dwAiParam[2] = 2;
        return;
    }
    if (pAiControl->dwAiParam[2] == 1)
    {
        sub_000000014042C680((Game*)pGame, (Unit*)pUnit, PARAM(4));
        return;
    }
    D2UnitStrc* pNewTarget = sub_0000000140415470(pGame, pUnit, &nDistance, nullptr);
    if (AI_RollPercentage(pUnit) < PARAM(0))
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pNewTarget);
        return;
    }
    IDLE(PARAM(4));
''',extra=FREE,axes=dict(IF=['__forceinline'],S0=['','    const short nSkill = pMonStatsTxt->nSkill[0];\n','    const int nSkill = pMonStatsTxt->nSkill[0];\n','    const short& nSkill = pMonStatsTxt->nSkill[0];\n'],K0=['pMonStatsTxt->nSkill[0]','nSkill'],K1=['pMonStatsTxt->nSkill[1]']),needs='event game attack wait2',limit=1500,okx=lambda c:(c['S0']>0)==(c['K0']==1))
