import sys; sys.path.insert(0,'/home/claude/s')
import aip
from aip import *
P0='pUnit->pSeed'
def EE(p): return ['    unsigned long long nSeed = 0x6AC690C5ull * %snLowSeed + %snHighSeed;\n'%(p,p),'    unsigned long long nSeed = %snHighSeed + 0x6AC690C5ull * %snLowSeed;\n'%(p,p),'    unsigned long long nSeed = %snLowSeed * 0x6AC690C5ull + %snHighSeed;\n'%(p,p),'    const unsigned int nHigh = %snHighSeed;\n    unsigned long long nSeed = 0x6AC690C5ull * %snLowSeed + nHigh;\n'%(p,p),'    const unsigned int nLow = %snLowSeed;\n    const unsigned int nHigh = %snHighSeed;\n    unsigned long long nSeed = 0x6AC690C5ull * nLow + nHigh;\n'%(p,p),'    unsigned long long nSeed = %snHighSeed;\n    nSeed += 0x6AC690C5ull * %snLowSeed;\n'%(p,p)]
def SS(p): return ['    %snLowSeed = (unsigned int)nSeed;\n    %snHighSeed = (unsigned int)(nSeed >> 32);\n'%(p,p),'    %snHighSeed = (unsigned int)(nSeed >> 32);\n    %snLowSeed = (unsigned int)nSeed;\n'%(p,p)]
RP=[]
for a in ('    D2_ASSERT(pUnit);\n',''):
  for i in range(6):
    for j in range(2):
      RP.append('inline @RT@ AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n'+a+EE('pUnit->pSeed.')[i]+SS('pUnit->pSeed.')[j]+'    return @RT@(nSeed);\n}\ninline @PT@ AI_RollPercentage(D2UnitStrc* pUnit)\n{\n    return (unsigned int)AI_RollUnitSeed(pUnit) % 100;\n}\n')
      RP.append('inline @RT@ AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n'+a+'    D2SeedStrc* pSeed = &pUnit->pSeed;\n'+EE('pSeed->')[i]+SS('pSeed->')[j]+'    return @RT@(nSeed);\n}\ninline @PT@ AI_RollPercentage(D2UnitStrc* pUnit)\n{\n    return (unsigned int)AI_RollUnitSeed(pUnit) % 100;\n}\n')
aip.RP=RP; aip.R=aip.R[:1]; aip.ST=aip.ST[:1]
G='''    if (pAiTickParam->bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(2))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        IDLE(PARAM(1));
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(0))
    {
        %s
        return;
    }
    IDLE(PARAM(1));
'''
G2='''    if (pAiTickParam->bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(2))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
    }
    else if (AI_RollPercentage(pUnit) < PARAM(0))
    {
        %s
        return;
    }
    IDLE(PARAM(1));
'''
def cook(t): return re.sub(r'\bIDLE\(',r'sub_000000014042C5B0(pGame, pUnit, ',re.sub(r'\bPARAM\((\d)\)',r'pMonStatsTxt->wAiParam[\1][nDifficulty]',t))
for va,c,x,e in (('1404976B0','AITHINK_Fn012_019_Goatman_Swarm: attacks in combat and walks to its target out of it, each at its chance, or stalls.','AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);',''),
  ('140496850','AITHINK_Fn009_Wraith: attacks in combat and flits about its target out of it, each at its chance, or stalls.','sub_000000014042D620(pGame, pUnit, pTarget, 2, 12, 0);','int sub_000000014042D620(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nMove, int nDirection);   // 0x000000014042D620\n')):
    FN(va,c,['TAMN','TMN'],'@BB@',extra=e,axes=dict(BB=[cook(G%x),cook(G2%x)],RT=['unsigned int'],PT=['int','unsigned int'][:1]),needs='attack idle walkf',limit=2000)
