import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
import aip,os
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
PCB='''struct D2PlayerCountBonusStrc
{
    int nHP;                                // 0x00
    int nExperience;                        // 0x04
    int nMonsterSkillBonus;                 // 0x08
    int nDifficulty;                        // 0x0C
    int nPlayerCount;                       // 0x10
    D2PlayerCountBonusStrc() {}
};
void sub_00000001403AB170(D2GameStrc* pGame, D2PlayerCountBonusStrc* pPlayerCountBonus, D2ActiveRoomStrc* pRoom, D2UnitStrc* pUnit);   // 0x00000001403AB170
'''
RUN3='''inline void AITACTICS_RunToTargetUnitWithSteps(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps)
{
    sub_000000014042C800(pGame, pUnit, pTarget, 15, 0, 0, nSteps, 0);
}
'''
RB=[]
for a in ('    D2_ASSERT(pUnit);\n',''):
    for e in ('    unsigned long long nSeed = pUnit->pSeed.nHighSeed + 0x6AC690C5ull * pUnit->pSeed.nLowSeed;\n','    unsigned long long nSeed = 0x6AC690C5ull * pUnit->pSeed.nLowSeed + pUnit->pSeed.nHighSeed;\n','    unsigned long long nSeed = pUnit->pSeed.nHighSeed;\n    nSeed += 0x6AC690C5ull * pUnit->pSeed.nLowSeed;\n','    unsigned long long nSeed = pUnit->pSeed.nLowSeed;\n    nSeed *= 0x6AC690C5ull;\n    nSeed += pUnit->pSeed.nHighSeed;\n'):
        for st in ST:
            RB.append('inline int AI_RollPercentageB(D2UnitStrc* pUnit)\n{\n'+a+e+st.replace('pSeed->','pUnit->pSeed.')+'    return (unsigned int)nSeed % 100;\n}\n')
if os.environ.get('RBX'):
    RB=[]
    for x in RPX:
        b=x.split('inline int AI_RollPercentage')[0].replace('AI_RollUnitSeed','AI_RollUnitSeedB')+'inline int AI_RollPercentageB(D2UnitStrc* pUnit)\n{\n    return AI_RollUnitSeedB(pUnit) % 100;\n}\n'
        RB.append(b)
HD=['''    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(2))
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            IDLE(PARAM(1));
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(0))
''','''    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(2))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
    }
    else if (AI_RollPercentage(pUnit) < PARAM(0))
''']
TL=['''    {
        int nMode;
        unsigned char nSteps;
        unsigned short nFlags;
        if (AI_RollPercentage(pUnit) < PARAM(4))
        {
            AITACTICS_SetAiParam(pUnit, 13, PARAM(3), 0);
            nMode = 15;
            nSteps = 3;
            nFlags = 0;
        }
        else
        {
            nMode = 2;
            nSteps = 1;
            nFlags = 7;
        }
        sub_000000014042C800(pGame, pUnit, pTarget, nMode, 0, 0, nSteps, nFlags);
        return;
    }
    IDLE(PARAM(1));''','''    {
        const bool bRun = AI_RollPercentage(pUnit) < PARAM(4);
        if (bRun)
            AITACTICS_SetAiParam(pUnit, 13, PARAM(3), 0);
        sub_000000014042C800(pGame, pUnit, pTarget, bRun ? 15 : 2, 0, 0, bRun ? 3 : 1, bRun ? 0 : 7);
        return;
    }
    IDLE(PARAM(1));''','''    {
        if (AI_RollPercentage(pUnit) < PARAM(4))
        {
            AITACTICS_SetAiParam(pUnit, 13, PARAM(3), 0);
            AITACTICS_RunToTargetUnitWithSteps(pGame, pUnit, pTarget, 3);
        }
        else
        {
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        }
        return;
    }
    IDLE(PARAM(1));''']
if not W or '140496970' in W:
    aip.Q['room']+=PCB
    F('140496970','AITHINK_Fn010_CorruptRogue: runs up when its target is far off, attacks beside it, otherwise runs or walks up at a chance, or stalls.',['DCTAMN','DCTANM','ADCTMN','DCTMNA','DCTNMA'],'''
    D2PlayerCountBonusStrc tPlayerCountBonus;
    sub_00000001403AB170(pGame, &tPlayerCountBonus, UNITS_GetRoom(pUnit), pUnit);

    if (nDistance > 20 - 3 * tPlayerCountBonus.nDifficulty)
    {
        AITACTICS_SetAiParam(pUnit, 13, PARAM(3), 0);
        AITACTICS_RunToTargetUnitWithSteps(pGame, pUnit, pTarget, 3);
        return;
    }
@X@
''',axes=dict(X=[H+t for H in (HD[0].replace('AI_RollPercentage(','AI_RollPercentageB(',1),HD[0].replace('AI_RollPercentage(pUnit) < PARAM(0)','AI_RollPercentageB(pUnit) < PARAM(0)')) for t in TL[2:]],RB=RB),PRE=[RUN3],needs='room walkf',limit=1600,extra='@RB@')
QQ=['(int)(AI_RollSeed(pSeed) % 100)','(int)SEED_RollLimitedRandomNumber(pSeed, 100)','(int)(AI_RollSeed(&pUnit->pSeed) % 100)','(int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100)','AI_RollPct(pUnit)','AI_RollPctA(pUnit)','AI_RollPct2(pUnit)','AI_RollPct3(pUnit)']
PQ=''
for n,a,e in (('','','R'),('A','    D2_ASSERT(pUnit);\n','R')):
    PQ+='inline int AI_RollPct'+n+'(D2UnitStrc* pUnit)\n{\n'+a+(R[0]+ST[0]).replace('pSeed->','pUnit->pSeed.')+'    return (unsigned int)nSeed % 100;\n}\n'
PQ+='inline int AI_RollPct2(D2UnitStrc* pUnit)\n{\n    D2_ASSERT(pUnit);\n    return AI_RollSeed(&pUnit->pSeed) % 100;\n}\ninline int AI_RollPct3(D2UnitStrc* pUnit)\n{\n    D2_ASSERT(pUnit);\n    return SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100);\n}\n'
F('140494BE0','Beside its target attacks one of two ways or steps up to it at a chance, else stalls; away from it runs up, faster the less life it has.',['TAMN','ATMN','TANM','TMN','TMAN','TNM'],'''
    if (pAiTickParam->bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(2))
        {
            @M1@
            return;
        }
        if (@Q3@ < PARAM(2))
        {
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 4, 0);
            return;
        }
        IDLE(15);
        return;
    }
@V@
    AITACTICS_SetAiParam(pUnit, 0, nVelocity, 0);
    AITACTICS_SetAiParam(pUnit, 13, 0, 0);
    AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
''',axes=dict(Q2=QQ,Q3=QQ,M1=['AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, @Q2@ < PARAM(3) ? 4 : 5, pTarget);','if (@Q2@ < PARAM(3))\n                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);\n            else\n                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);'],V=['''    int nLife = sub_0000000140281450(pUnit);
    if (nLife < 40)
        nLife = 40;
    else if (nLife > 100)
        nLife = 100;
    const int nVelocity = 100 - nLife;''','''    const int nLife = sub_0000000140281450(pUnit);
    const int nVelocity = 100 - (nLife < 40 ? 40 : nLife > 100 ? 100 : nLife);''','''    int nLife = sub_0000000140281450(pUnit);
    if (nLife >= 40)
    {
        if (nLife > 100)
            nLife = 100;
    }
    else
    {
        nLife = 40;
    }
    const int nVelocity = 100 - nLife;''']),needs='walkf',limit=1600,okx=lambda c:c['Q2']==c['Q3'] or c['Q2']==0 or c['Q3']==0,extra=PQ)
