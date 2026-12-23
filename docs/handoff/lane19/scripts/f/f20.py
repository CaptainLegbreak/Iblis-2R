import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
import aip
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
A='    D2_ASSERT(pUnit);\n'
LIM='''inline unsigned int AI_RollLimited(D2UnitStrc* pUnit, int nMax)
{
%s    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return %s %% (unsigned int)nMax;
    return %s & (nMax - 1);
}
'''
RPS=[]
for st in ST:
  for a in (A,''):
    rs='@INL@ unsigned int SEED_Roll(D2SeedStrc* pSeed)\n{\n'+R[0]+st+'    return (unsigned int)nSeed;\n}\n'
    ru='inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n'+a+(R[0]+st).replace('pSeed->','pUnit->pSeed.')+'    return (unsigned int)nSeed;\n}\n'
    ru2='inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n'+a+'    return SEED_Roll(&pUnit->pSeed);\n}\n'
    for u in (ru,ru2):
      for pct in ('AI_RollUnitSeed(pUnit) % 100','Limit2(pUnit, 100)'):
        L2=(LIM%('','AI_RollUnitSeed(pUnit)','AI_RollUnitSeed(pUnit)')).replace('AI_RollLimited','Limit2') if 'Limit2' in pct else ''
        pc='inline int AI_RollPercentage(D2UnitStrc* pUnit)\n{\n%s    return %s;\n}\n'%('' if a else A,pct)
        for l in (LIM%('','AI_RollUnitSeed(pUnit)','AI_RollUnitSeed(pUnit)'),LIM%('','SEED_Roll(&pUnit->pSeed)','SEED_Roll(&pUnit->pSeed)'),
           (LIM%('','SEED_Roll(pSeed)','SEED_Roll(pSeed)')).replace('AI_RollLimited(D2UnitStrc* pUnit','SEED_RollLimited(D2SeedStrc* pSeed')+'inline unsigned int AI_RollLimited(D2UnitStrc* pUnit, int nMax)\n{\n    return SEED_RollLimited(&pUnit->pSeed, nMax);\n}\n'):
            RPS.append(rs+u+L2+pc+l)
def FF(va,*a,**k):
    if W and va not in W: return
    n=len(aip.RP); aip.RP.extend(RPS); k['rp']=list(range(n,n+len(RPS))); os.environ['RP1']='1'; FN(va,*a,**k); del aip.RP[n:]
import os
FF('14049ED80','AITHINK_Fn033_HellMeteor: at its chance drops a meteor somewhere around itself, within its third AI parameter; otherwise waits.',['NMA','ANM'],'''
    if (pMonStatsTxt->nSkill[0] >= 0 && AI_RollPercentage(pUnit) < PARAM(0))
    {
@XY@
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], nullptr, nX, nY);
        return;
    }
    IDLE(PARAM(1));
''',axes=dict(INL=['inline','__forceinline'],XY=['''        const int nX = CLIENTS_GetUnitX(pUnit) + (int)AI_RollLimited(pUnit, 2 * PARAM(2)) - PARAM(2);
        const int nY = CLIENTS_GetUnitY(pUnit) + (int)AI_RollLimited(pUnit, 2 * PARAM(2)) - PARAM(2);''','''        const int nX = CLIENTS_GetUnitX(pUnit) - PARAM(2) + (int)AI_RollLimited(pUnit, 2 * PARAM(2));
        const int nY = CLIENTS_GetUnitY(pUnit) - PARAM(2) + (int)AI_RollLimited(pUnit, 2 * PARAM(2));''','''        const int nX = CLIENTS_GetUnitX(pUnit) + ((int)AI_RollLimited(pUnit, 2 * PARAM(2)) - PARAM(2));
        const int nY = CLIENTS_GetUnitY(pUnit) + ((int)AI_RollLimited(pUnit, 2 * PARAM(2)) - PARAM(2));''']))
