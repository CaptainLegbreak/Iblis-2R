import os,re
VA=os.environ['VA_']
src=open('/home/claude/new/%s.cpp'%VA).read()
i=src.index('inline unsigned int AI_Roll'); HEAD=src[:i]; j=src.index('// AITHINK'); 
body=src[j:]; mm=re.search(r'void sub_0*%s\('%VA,body); body='void Do('+body[mm.end():]
RF='''inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit) { @G@ return &pUnit->pSeed; }
inline @RT@ SEED_Roll(D2SeedStrc* pSeed) { @R@ @X@ @W@ return (@RT@)nSeed; }
inline @LT@ SEED_RollLimited(D2SeedStrc* pSeed, @LT@ nMax) { @L@ return (unsigned int)SEED_Roll(pSeed) % nMax; }
@PF@
'''
BODY=RF+body.replace('AI_RollPercentage(pUnit)','@C@').replace('    D2_ASSERT(pUnit);\n','@S0@    D2_ASSERT(pUnit);\n@S1@',1)
AX=dict(G=['','D2_ASSERT(pUnit);'],R=['','D2_ASSERT(pSeed);'],X=['unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;','unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;'][:1],
W=['pSeed->nHighSeed = (unsigned int)(nSeed >> 32); pSeed->nLowSeed = (unsigned int)nSeed;','pSeed->nLowSeed = (unsigned int)nSeed; pSeed->nHighSeed = (unsigned int)(nSeed >> 32);'],
L=['','if (nMax <= 0) return 0;','if (!(nMax & (nMax - 1))) return SEED_Roll(pSeed) & (nMax - 1);','if (nMax <= 0) return 0; if (!(nMax & (nMax - 1))) return SEED_Roll(pSeed) & (nMax - 1);','D2_ASSERT(nMax > 0);'],
RT=['unsigned int','unsigned long long'],LT=['int','unsigned int'],
PF=['inline int Pct(D2UnitStrc* pUnit) { return SEED_RollLimited(UNITS_GetSeed(pUnit), 100); }','inline int Pct(D2UnitStrc* pUnit) { D2_ASSERT(pUnit); return SEED_RollLimited(&pUnit->pSeed, 100); }'],
C=['Pct(pUnit)','(int)SEED_RollLimited(pSeed, 100)','(int)SEED_RollLimited(&pUnit->pSeed, 100)','(int)SEED_RollLimited(UNITS_GetSeed(pUnit), 100)'],
S0=['','    D2SeedStrc* pSeed = &pUnit->pSeed;\n'],S1=['','    D2SeedStrc* pSeed = &pUnit->pSeed;\n'])
def KEEP(c): return (c['C']==1)==(c['S0']+c['S1']==1) and c['S0']+c['S1']<2 and (c['PF']==0 or c['C']==0) and (c['G']==0 or c['C'] in (0,3))
LIMIT=5000
