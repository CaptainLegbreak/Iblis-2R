import os,re
VA=os.environ['VA_']
src=open('/home/claude/new/%s.cpp'%VA).read()
i=src.index('inline unsigned int AI_Roll'); HEAD='#include <intrin.h>\n'+src[:i]; j=src.index('// AITHINK'); 
body=src[j:]; mm=re.search(r'void sub_0*%s\('%VA,body); body='void Do('+body[mm.end():]
W=['@U@nHighSeed = (unsigned int)(nSeed >> 32); @U@nLowSeed = (unsigned int)nSeed;','@U@nLowSeed = (unsigned int)nSeed; @U@nHighSeed = (unsigned int)(nSeed >> 32);']
X=[ 'unsigned long long nMul = 0x6AC690C5; unsigned long long nSeed = nMul * @U@nLowSeed + @U@nHighSeed;',
 'unsigned int nMul = 0x6AC690C5; unsigned long long nSeed = (unsigned long long)nMul * @U@nLowSeed + @U@nHighSeed;',
 'unsigned int nMul = 0x6AC690C5; unsigned long long nSeed = (unsigned long long)@U@nLowSeed * nMul; nSeed += @U@nHighSeed;',
 'unsigned int nMul = 0x6AC690C5; unsigned long long nSeed = @U@nHighSeed + (unsigned long long)@U@nLowSeed * nMul;',
 'unsigned long long nSeed = Mul(@U@nLowSeed, 0x6AC690C5) + @U@nHighSeed;',
 'unsigned long long nSeed = @U@nHighSeed; nSeed += Mul(@U@nLowSeed, 0x6AC690C5);',
 'unsigned long long nSeed = Next(@U@nLowSeed, @U@nHighSeed);',
 'unsigned long long nSeed = NextR(@U@nLowSeed, @U@nHighSeed);',
 'unsigned long long nAdd = @U@nHighSeed; unsigned long long nSeed = nAdd + 0x6AC690C5ull * @U@nLowSeed;',
 'unsigned int nHigh = @U@nHighSeed; unsigned int nMul = 0x6AC690C5; unsigned long long nSeed = nHigh + (unsigned long long)nMul * @U@nLowSeed;',
 'unsigned long long nSeed; if (@U@nLowSeed | 1) nSeed = 0x6AC690C5ull * @U@nLowSeed; else nSeed = 0; nSeed += @U@nHighSeed;',
 'unsigned long long nSeed = 0x6AC690C5ull * @U@nLowSeed + @U@nHighSeed;',
]
RF='''inline unsigned long long Mul(unsigned int a, unsigned int b) { @AM@ return (unsigned long long)a * b; }
inline unsigned long long Next(unsigned int nLow, unsigned int nHigh) { return 0x6AC690C5ull * nLow + nHigh; }
inline unsigned long long NextR(const unsigned int& nLow, const unsigned int& nHigh) { return nHigh + 0x6AC690C5ull * nLow; }
inline @RT@ AI_RollUnitSeed(D2UnitStrc* pUnit) { @A0@ @D@ @X@ @A1@ @W@ return (@RT@)nSeed; }
inline int AI_RollPercentage(D2UnitStrc* pUnit) { @A2@ return (unsigned int)AI_RollUnitSeed(pUnit) % @MX@; }
'''
BODY=RF+body
A=['','D2_ASSERT(pUnit);']
AX=dict(X=X,W=W,D=['','D2SeedStrc* pSeed = &pUnit->pSeed;','D2SeedStrc* pSeed = &pUnit->pSeed; D2_ASSERT(pSeed);','D2SeedStrc& tSeed = pUnit->pSeed;'],U=['pUnit->pSeed.','pSeed->','tSeed.'],A0=A,A1=A,A2=A,AM=[''],RT=['unsigned int','unsigned long long'],MX=['100'])
def KEEP(c): return {0:0,1:1,2:1,3:2}[c['D']]==c['U']
LIMIT=8000
