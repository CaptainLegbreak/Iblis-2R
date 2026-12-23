from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='1414E5BE0'; s=open(f'{W}{v}/b0.cpp').read()
F="new (pDest) Element_%s(static_cast<Element_%s&&>(*pBegin));"%(v,v); assert F in s
LP=s[s.index("    for (; pBegin != pEnd; ++pDest, ++pBegin)"):s.index(F)+len(F)]
VV=["    for (; pBegin != pEnd; ++pBegin, ++pDest)\n        "+F,"    while (pBegin != pEnd)\n    {\n        "+F+"\n        ++pDest;\n        ++pBegin;\n    }",
"    for (; pBegin != pEnd; ++pDest, ++pBegin)\n    {\n        Element_%s& tFrom = *pBegin;\n        new (pDest) Element_%s(static_cast<Element_%s&&>(tFrom));\n    }"%(v,v,v),
"    for (; pBegin != pEnd; ++pBegin)\n        new (pDest++) Element_%s(static_cast<Element_%s&&>(*pBegin));"%(v,v)]
C="        MoveRange(pTo, pLarge->end(), pSmall->end());\n"; assert C in s
CV=[C,"        Element_%s* pOut = pSmall->end();\n        MoveRange(pTo, pLarge->end(), pOut);\n"%v,"        MoveRange(pTo, pLarge->pData + pLarge->nSize, pSmall->pData + pSmall->nSize);\n","        MoveRange(pTo, pLarge->end(), pSmall->nSize + pSmall->pData);\n","        MoveRange(pTo, pLarge->end(), &pSmall->pData[pSmall->nSize]);\n","        Element_%s* const pLast = pLarge->end();\n        Element_%s* const pOut = pSmall->end();\n        MoveRange(pTo, pLast, pOut);\n"%(v,v)]
n=0
for l,c in itertools.product([LP]+VV,CV):
    w(v,f'c{n:02d}',rep(rep(s,LP,l),C,c)); n+=1
