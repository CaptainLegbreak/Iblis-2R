import sys; sys.path.insert(0,'/home/claude/s')
import aip
from aip import *
aip.LOC=aip.LOC; 
E=['    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;\n','    unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;\n','    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed;\n    nSeed += pSeed->nHighSeed;\n']
aip.R=[E[0]]; aip.ST=[aip.ST[0]]
S2=['    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);\n    pSeed->nLowSeed = (unsigned int)nSeed;\n','    pSeed->nLowSeed = (unsigned int)nSeed;\n    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);\n','    *(unsigned long long*)pSeed = nSeed;\n']
aip.RP=['inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)\n{\n    D2_ASSERT(pUnit);\n    return &pUnit->pSeed;\n}\ninline @RT@ Roll64(D2SeedStrc* pSeed)\n{\n'+e+s+'    return nSeed;\n}\n@LI@' for e in E for s in S2]
LI=['inline int Pct(D2SeedStrc* pSeed)\n{\n    return (unsigned int)Roll64(pSeed) % 100;\n}\n','inline unsigned int Limited(D2SeedStrc* pSeed, int nMax)\n{\n    if (nMax <= 0)\n        return 0;\n    if (nMax & (nMax - 1))\n        return (unsigned int)Roll64(pSeed) % nMax;\n    return (unsigned int)Roll64(pSeed) & (nMax - 1);\n}\ninline int Pct(D2SeedStrc* pSeed)\n{\n    return Limited(pSeed, 100);\n}\n']
LI+=[x.replace('int Pct(D2SeedStrc* pSeed)','unsigned int Pct(D2SeedStrc* pSeed)') for x in LI]
T='    D2UnitStrc* pTarget = pAiTickParam->pTarget;\n';M='    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;\n';N='    @ND@ nDifficulty = pAiTickParam->nDifficulty;\n';S='    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);\n'
SEED=['pSeed','UNITS_GetSeed(pUnit)']
FN('140494E60','AITHINK_Fn002_Skeleton: in combat attacks in one of two modes at its chance or stalls; out of combat walks to its target\nat its chance or stalls.',['TAMN'],'''
    if (pAiTickParam->bCombat)
    {
        if ((int)Pct(@SD@) < PARAM(2))
        {
            if ((int)Pct(@SD@) < PARAM(3))
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            else
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
            return;
        }
        IDLE(PARAM(1));
        return;
    }
    if ((int)Pct(@SD@) < PARAM(0))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    IDLE(PARAM(1));
''',axes=dict(Z=['AI_Roll'],SD=SEED,LI=LI,RT=['unsigned long long','unsigned int'],ORD=[T+S+M+N,S+T+M+N,T+M+N+S,T+M+S+N,'    D2SeedStrc* pSeed;\n'+T+'    pSeed = UNITS_GetSeed(pUnit);\n'+M+N]))
