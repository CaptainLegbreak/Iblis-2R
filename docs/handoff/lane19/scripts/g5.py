import os,re
VA=os.environ['VA_']
src=open('/home/claude/new/%s.cpp'%VA).read()
i=src.index('inline unsigned int AI_Roll'); HEAD=src[:i]; j=src.index('// AITHINK'); 
body=src[j:]; mm=re.search(r'void sub_0*%s\('%VA,body); body='void Do('+body[mm.end():]
n=[0]
def rep(m): n[0]+=1; return ['@C1@','@C2@','@C3@','@C4@'][int(os.environ.get('MAP','010101')[n[0]-1])]+'(pUnit)'
body=re.sub(r'AI_RollPercentage\(pUnit\)',rep,body)
W=['pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32); pUnit->pSeed.nLowSeed = (unsigned int)nSeed;','pUnit->pSeed.nLowSeed = (unsigned int)nSeed; pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);']
A='D2_ASSERT(pUnit); '
L='pUnit->pSeed.nLowSeed'; H='pUnit->pSeed.nHighSeed'
E=['unsigned long long nSeed = 0x6AC690C5ull * %s + %s;'%(L,H),'unsigned long long nSeed = %s + 0x6AC690C5ull * %s;'%(H,L),
'unsigned long long nSeed = %s; nSeed += 0x6AC690C5ull * %s;'%(H,L),
'const unsigned int nHigh = %s; unsigned long long nSeed = 0x6AC690C5ull * %s + nHigh;'%(H,L),
'const unsigned long long nLow = %s; const unsigned long long nHigh = %s; unsigned long long nSeed = nHigh + 0x6AC690C5ull * nLow;'%(L,H),
'const unsigned int nHigh = %s; const unsigned int nLow = %s; unsigned long long nSeed = 0x6AC690C5ull * nLow + nHigh;'%(H,L)]
F=[]
for a in ('',A):
    for e in E:
        for w in W: F.append(a+e+' '+w+' return (unsigned int)nSeed % 100;')
for a in ('',A): F.append(a+'D2SeedStrc* pSeed = &pUnit->pSeed; '+E[0].replace('pUnit->pSeed.','pSeed->')+W[0].replace('pUnit->pSeed.','pSeed->')+' return (unsigned int)nSeed % 100;')
F.append('return RollS(&pUnit->pSeed) % 100;'); F.append('return RollL(&pUnit->pSeed, 100);'); F.append(A+'return RollS(&pUnit->pSeed) % 100;')
BODY='''inline unsigned int RollS(D2SeedStrc* pSeed) { unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed; pSeed->nHighSeed = (unsigned int)(nSeed >> 32); pSeed->nLowSeed = (unsigned int)nSeed; return (unsigned int)nSeed; }
inline unsigned int RollL(D2SeedStrc* pSeed, unsigned int nMax) { if (!(nMax & (nMax - 1))) return RollS(pSeed) & (nMax - 1); return RollS(pSeed) % nMax; }
inline int F1(D2UnitStrc* pUnit) { @FA@ }
inline int F2(D2UnitStrc* pUnit) { @FB@ }
inline int F3(D2UnitStrc* pUnit) { @FC@ }
'''+body.replace('@C1@','F1').replace('@C2@','F2').replace('@C3@','F3')
AX=dict(FA=F,FB=F if '1' in os.environ.get('MAP','010101') else [F[0]],FC=F if '2' in os.environ.get('MAP','010101') else [F[0]])
LIMIT=5000
m=re.search(r"    const unsigned char nDifficulty = [^\n]*\n|    const unsigned char nTickDifficulty[^\n]*\n[^\n]*\n|    const unsigned long long nDifficulty[^\n]*\n",BODY)
if m:
    BODY=BODY.replace(m[0],'@ND@\n'); AX['ND']=['    const unsigned char nDifficulty = pAiTickParam->nDifficulty;','    const unsigned long long nDifficulty = pAiTickParam->nDifficulty;','    const unsigned char nTickDifficulty = pAiTickParam->nDifficulty;\n    const unsigned char& nDifficulty = nTickDifficulty;','    const int nDifficulty = pAiTickParam->nDifficulty;']
if 'const int bCombat = pAiTickParam->bCombat;' in BODY:
    BODY=BODY.replace('const int bCombat = pAiTickParam->bCombat;','@BC@'); AX['BC']=['const int bCombat = pAiTickParam->bCombat;','const bool bCombat = pAiTickParam->bCombat != 0;','const int bTickCombat = pAiTickParam->bCombat; const int& bCombat = bTickCombat;']
LIMIT=6000
