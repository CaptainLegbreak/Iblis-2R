import sys; sys.path.insert(0,'/home/claude/s')
import aip
from aip import *
aip.R=['    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;\n','    unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;\n']
import itertools as it
W='{A}{E}{S}{Q}'
E=['    unsigned long long nSeed = 0x6AC690C5ull * pUnit->pSeed.nLowSeed + pUnit->pSeed.nHighSeed;\n','    unsigned long long nSeed = pUnit->pSeed.nHighSeed + 0x6AC690C5ull * pUnit->pSeed.nLowSeed;\n',
 '    unsigned long long nSeed = pUnit->pSeed.nLowSeed * 0x6AC690C5ull + pUnit->pSeed.nHighSeed;\n',
 '    const unsigned int nHigh = pUnit->pSeed.nHighSeed;\n    unsigned long long nSeed = 0x6AC690C5ull * pUnit->pSeed.nLowSeed + nHigh;\n',
 '    unsigned long long nSeed = 0x6AC690C5ull * pUnit->pSeed.nLowSeed;\n    nSeed += pUnit->pSeed.nHighSeed;\n',
 '    const D2SeedStrc tSeed = pUnit->pSeed;\n    unsigned long long nSeed = 0x6AC690C5ull * tSeed.nLowSeed + tSeed.nHighSeed;\n',
 '    D2SeedStrc& tSeed = pUnit->pSeed;\n    unsigned long long nSeed = 0x6AC690C5ull * tSeed.nLowSeed + tSeed.nHighSeed;\n']
SS=['    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;\n    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);\n','    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);\n    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;\n']
QQ=['    return (unsigned int)nSeed % 100;\n','    return pUnit->pSeed.nLowSeed % 100;\n']
AA=['    D2_ASSERT(pUnit);\n','']
aip.R=aip.R[:1]; aip.ST=aip.ST[:1]

def rf(n,e,s_,g): return ('inline @RT@ Roll%s(D2SeedStrc* pSeed)\n{\n'%n+e.replace('pUnit->pSeed.','pSeed->')+s_.replace('pUnit->pSeed.','pSeed->')+'    return nSeed;\n}\ninline int Pct%s(D2UnitStrc* pUnit)\n{\n'%n+('    D2_ASSERT(pUnit);\n    return (unsigned int)Roll%s(&pUnit->pSeed) %% 100;\n'%n if g==0 else '    return (unsigned int)Roll%s(GetSeed(pUnit)) %% 100;\n'%n)+'}\n')
RA=[rf('A',e,s_,g) for g in (0,1) for s_ in SS for e in E[:4]]; RB=[rf('B',e,s_,g) for g in (0,1) for s_ in SS for e in E[:4]]
aip.RP=['inline D2SeedStrc* GetSeed(D2UnitStrc* pUnit)\n{\n    D2_ASSERT(pUnit);\n    return &pUnit->pSeed;\n}\n@RA@@RB@inline int AI_RollPercentage(D2UnitStrc*);\n']
A1='''        if (PctA(pUnit) < PARAM(2))
        {
            if (Pct@SEC@(pUnit) < PARAM(3))
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            else
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        }
        else
            IDLE(PARAM(1));
'''
A2='''        if (PctB(pUnit) < PARAM(0))
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        else
            IDLE(PARAM(1));
'''
def cook(t): return re.sub(r'\bIDLE\(',r'sub_000000014042C5B0(pGame, pUnit, ',re.sub(r'\bPARAM\((\d)\)',r'pMonStatsTxt->wAiParam[\1][nDifficulty]',t))
alts=['    if (@CB@)\n    {\n'+A1+'    }\n    else\n    {\n'+A2+'    }\n','    if (@CB@)\n    {\n'+A1+'        return;\n    }\n'+A2,'    if (!@CB@)\n    {\n'+A2+'        return;\n    }\n'+A1,
 # roll taken into a local in each arm
 '    if (@CB@)\n    {\n        const int nRoll = AI_RollPercentage(pUnit);\n'+A1.replace('AI_RollPercentage(pUnit)','nRoll',1)+'    }\n    else\n    {\n        const int nRoll = AI_RollPercentage(pUnit);\n'+A2.replace('AI_RollPercentage(pUnit)','nRoll',1)+'    }\n',
 '    int nRoll;\n    if (@CB@)\n        nRoll = AI_RollPercentage(pUnit);\n    else\n        nRoll = AI_RollPercentage(pUnit);\n    if (@CB@)\n    {\n'+A1.replace('AI_RollPercentage(pUnit)','nRoll',1)+'    }\n    else\n    {\n'+A2.replace('AI_RollPercentage(pUnit)','nRoll',1)+'    }\n']
FN('140494E60','AITHINK_Fn002_Skeleton: in combat attacks in one of two modes at its chance or stalls; out of combat walks to its target\nat its chance or stalls.',['TAMN','TAMNC','TMNA'],'@BB@',axes=dict(Z=['AI_Roll'],BB=[cook(alts[1])],SEC=['A','B'],RT=['unsigned long long','unsigned int'],RA=RA,RB=RB,CB=['pAiTickParam->bCombat','(pAiTickParam->bCombat != 0)']),needs='attack walkf idle',limit=5000)
