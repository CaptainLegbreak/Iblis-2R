from atom import w,W
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
v='140909900'; s=open(f'{W}{v}/a0.cpp').read()
a=s.index("    Pair_%s* Find("%v); b=s.index("};\nstruct Visitor_",a)
P=f"Pair_{v}"
F=[f'''    {P}* Find(unsigned int nKey, {P}* pHint)
    {{
        {P}* p = pHint;
        for ({P}* const pEnd = end(); p != pEnd; ++p)
        {{
            if (p->nKey == nKey)
                return p;
        }}
        p = begin();
        for (; p != pHint; ++p)
        {{
            if (p->nKey == nKey)
                return p;
        }}
        p = end();
        return p;
    }}
''',f'''    static {P}* Search({P}* p, {P}* pStop, unsigned int nKey)
    {{
        for (; p != pStop; ++p)
        {{
            if (p->nKey == nKey)
                break;
        }}
        return p;
    }}
    {P}* Find(unsigned int nKey, {P}* pHint)
    {{
        {P}* p = Search(pHint, end(), nKey);
        if (p == end())
        {{
            p = Search(begin(), pHint, nKey);
            if (p == pHint)
                p = end();
        }}
        return p;
    }}
''']
C=s[s.index("    Pairs_%s* pMap = pPairs;"%v):s.index("    const unsigned int nEntity = pFound->nEntity;")]
BD=[C,f'''    Pairs_{v}* pMap = pPairs;
    {P}* const pHint = *ppHint;
    {P}* const pEnd = pMap->end();
    {P}* pFound = pHint;
    for (; pFound != pEnd; ++pFound)
    {{
        if (pFound->nKey == nKey)
            goto found;
    }}
    for (pFound = pMap->begin(); pFound != pHint; ++pFound)
    {{
        if (pFound->nKey == nKey)
            goto found;
    }}
    pFound = pMap->end();
found:
    if (pFound == pEnd)
        return;
    *ppHint = pFound;
''',C.replace("    Pair_%s* pFound = pMap->Find(nKey, *ppHint);\n    if (pFound == pMap->end())"%v,"    Pair_%s** ppFound = ppHint;\n    Pair_%s* const pEnd = pMap->end();\n    Pair_%s* pFound = pMap->Find(nKey, *ppFound);\n    if (pFound == pEnd)"%(v,v,v)).replace("*ppHint = ","*ppFound = ")]
n=0
for f in [s[a:b]]+F:
    for c in BD: w(v,f'b{n}',rep(s[:a]+f+s[b:],C,c)); n+=1
