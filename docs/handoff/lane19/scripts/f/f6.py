import sys; sys.path.insert(0,'/home/claude/s')
import aip
from aip import *
P0='pUnit->pSeed'
def EE(p): return ['    unsigned long long nSeed = 0x6AC690C5ull * %snLowSeed + %snHighSeed;\n'%(p,p),'    unsigned long long nSeed = %snHighSeed + 0x6AC690C5ull * %snLowSeed;\n'%(p,p),'    unsigned long long nSeed = %snLowSeed * 0x6AC690C5ull + %snHighSeed;\n'%(p,p),'    const unsigned int nHigh = %snHighSeed;\n    unsigned long long nSeed = 0x6AC690C5ull * %snLowSeed + nHigh;\n'%(p,p),'    const unsigned int nLow = %snLowSeed;\n    const unsigned int nHigh = %snHighSeed;\n    unsigned long long nSeed = 0x6AC690C5ull * nLow + nHigh;\n'%(p,p),'    unsigned long long nSeed = %snHighSeed;\n    nSeed += 0x6AC690C5ull * %snLowSeed;\n'%(p,p)]
def SS(p): return ['    %snLowSeed = (unsigned int)nSeed;\n    %snHighSeed = (unsigned int)(nSeed >> 32);\n'%(p,p),'    %snHighSeed = (unsigned int)(nSeed >> 32);\n    %snLowSeed = (unsigned int)nSeed;\n'%(p,p)]
RP=[]
T=['unsigned long long','long long']
SUM=['K1 * L + H','H + K1 * L','(U)H + K1 * L','K1 * L + (U)H','(U)L * K2 + H','H + (U)L * K2','(U)H + (U)L * K2','(unsigned)K2 * (U)(L) + H']
for p,pre in (('pUnit->pSeed.',''),('pSeed->','    D2SeedStrc* pSeed = &pUnit->pSeed;\n'),('tSeed.','    const D2SeedStrc tSeed = pUnit->pSeed;\n'),('tSeed.','    D2SeedStrc& tSeed = pUnit->pSeed;\n')):
  for t in T:
    for m in SUM:
      for k1 in ('0x6AC690C5ull','0x6AC690C5ll'):
        for form in range(4):
          h=p+'nHighSeed'; l=p+'nLowSeed'; dc=''
          if form==1: dc='    const unsigned int nHigh = %s;\n'%h; h='nHigh'
          if form==2: dc='    const unsigned int nHigh = %s;\n    const unsigned int nLow = %s;\n'%(h,l); h='nHigh'; l='nLow'
          if form==3: dc='    const unsigned int nLow = %s;\n    const unsigned int nHigh = %s;\n'%(l,h); h='nHigh'; l='nLow'
          e=re.sub(r'\bL\b',l,re.sub(r'\bH\b',h,m)).replace('K1',k1).replace('K2','0x6AC690C5').replace('(U)','(%s)'%t)
          RP.append('inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n    D2_ASSERT(pUnit);\n'+pre+dc+'    %s nSeed = %s;\n'%(t,e)+SS('pUnit->pSeed.')[0]+'    return (unsigned int)nSeed;\n}\ninline int AI_RollPercentage(D2UnitStrc* pUnit)\n{\n    return AI_RollUnitSeed(pUnit) % 100;\n}\n')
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
for va,c,x,e in (W for W in (('1404976B0','AITHINK_Fn012_019_Goatman_Swarm: attacks in combat and walks to its target out of it, each at its chance, or stalls.','AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);',''),
  ('140496850','AITHINK_Fn009_Wraith: attacks in combat and flits about its target out of it, each at its chance, or stalls.','sub_000000014042D620(pGame, pUnit, pTarget, 2, 12, 0);','int sub_000000014042D620(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nMove, int nDirection);   // 0x000000014042D620\n')) if W[0]=='1404976B0'):
    FN(va,c,['TAMN'],'@BB@',extra=e,axes=dict(BB=[cook(G%x)],RT=['unsigned int','(unsigned long long)'][:1],PT=['int','unsigned int'][:1]),needs='attack idle walkf',limit=2000)
