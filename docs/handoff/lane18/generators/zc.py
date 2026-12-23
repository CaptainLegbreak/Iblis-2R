from atom import w,W
import itertools
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='140909900'; s=open(f'{W}{v}/b3.cpp').read()
i=s.index("    Pairs_%s* pMap = pPairs;"%v); j=s.rindex("}")
def tail(end,hint): return f'''    if (pFound != {end})
    {{
        {hint} = pFound;
        const unsigned int nEntity = pFound->nEntity;
        if (!sub_00000001409030F0(pSystem, nEntity, pArgument, sub_0000000140909A50((Registry_1405A7C50*)pPairs->pRegistry, nEntity)))
            Remove(pPairs->pRegistry, nEntity);
    }}
'''
M=f"    Pairs_{v}* pMap = pPairs;\n"; P=f"Pair_{v}"
B=[M+f"    {P}* pFound = pMap->Find(nKey, *ppHint);\n"+tail("pMap->end()","*ppHint"),
M+f"    {P}*& rHint = *ppHint;\n    {P}* pFound = pMap->Find(nKey, rHint);\n"+tail("pMap->end()","rHint"),
f"    {P}* pFound = pPairs->Find(nKey, *ppHint);\n"+tail("pPairs->end()","*ppHint"),
f"    Pairs_{v}& tMap = *pPairs;\n    {P}*& rHint = *ppHint;\n    {P}* const pFound = tMap.Find(nKey, rHint);\n"+tail("tMap.end()","rHint")]
a=s.index(f"    {P}* Find("); b=s.index("};\nstruct Visitor_",a); F0=s[a:b]
F1=F0.replace("        p = end();\n        return p;","        return pData + nSize;")
F2=f'''    {P}* Find(unsigned int nKey, {P}* pHint)
    {{
        {P}* p = pHint;
        for ({P}* const pEnd = end(); p != pEnd; ++p)
        {{
            if (p->nKey == nKey)
                goto done;
        }}
        for (p = begin(); p != pHint; ++p)
        {{
            if (p->nKey == nKey)
                goto done;
        }}
        p = end();
    done:
        return p;
    }}
'''
F3=F2.replace("    %s* Find(unsigned int nKey, %s* pHint)"%(P,P),"    %s* Find(const unsigned int& nKey, %s* const& pHint)"%(P,P))
n=0
for f in(F0,F1,F2,F3):
    for x in B: w(v,f'd{n:02d}',(s[:i]+x+s[j:]).replace(F0,f)); n+=1
