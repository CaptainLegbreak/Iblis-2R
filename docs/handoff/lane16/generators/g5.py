import sys,itertools; sys.path.insert(0,'/root/s/tx'); from has import H
W='/home/claude/iblis-2r/work/'
import os
O={}
for v in('140F86DB0','1407E7160','1410D8860'):
    f='/root/s/tx/orig_%s.cpp'%v
    if not os.path.exists(f): open(f,'w').write(open(W+v+'/candidate.cpp').read())
    O[v]=open(f).read()
def db0():
    v='0000000140F86DB0'; s=O['140F86DB0']
    s=s.replace('struct String_'+v+'\n',H(v,'StringData_'+v,ln='p->nCapacity').replace('Length_%s'%v,'Len_%s'%v)+'struct String_'+v+'\n',1)
    a=s.index('    if (!pString->pData)\n'); b=s.index('    sub_00000001407E4FE0(pString);\n')
    s=s[:a]+'    if (!HasText_%s(pString->pData))\n        return;\n'%v+s[b:]
    yield 'a',s
    c='''        ++pBegin;
    while (pEnd'''
    i=s.index('    while ((g_'); j=s.index('    *pOut = 0;\n')
    T='g_0000000141DE7530[(unsigned char)%s]'
    for lead in(0,1,2):
     for tr in(0,1,2):
      for w in(0,1,2):
        L=['    while ((g_0000000141DE7530[(unsigned char)*pBegin] & 0x40) && pBegin < pEnd)\n        ++pBegin;\n',
           '    while (g_0000000141DE7530[(unsigned char)*pBegin] & 0x40)\n    {\n        if (pBegin >= pEnd)\n            goto Done;\n        ++pBegin;\n    }\n',
           '    for (; g_0000000141DE7530[(unsigned char)*pBegin] & 0x40; ++pBegin)\n        if (pBegin >= pEnd)\n            break;\n'][lead]
        R=['    while (pEnd > pBegin && (g_0000000141DE7530[(unsigned char)pEnd[-1]] & 0x40))\n        --pEnd;\n',
           '    for (; pEnd > pBegin; --pEnd)\n        if (!(g_0000000141DE7530[(unsigned char)pEnd[-1]] & 0x40))\n            break;\n',
           '    while (pEnd > pBegin)\n    {\n        const char* pLast = pEnd - 1;\n        if (!(g_0000000141DE7530[(unsigned char)*pLast] & 0x40))\n            break;\n        pEnd = pLast;\n    }\n'][tr]
        X=['''    if (pBegin < pEnd)
    {
        unsigned char c = *pBegin++;
        *pOut++ = (g_0000000141DE7530[c] & 0x800) ? c : '_';
        while (pBegin < pEnd)
        {
            c = *pBegin++;
            *pOut++ = (g_0000000141DE7530[c] & 0x880) ? c : '_';
        }
    }
''','''    if (pBegin < pEnd)
    {
        unsigned char c = *pBegin;
        *pOut = (g_0000000141DE7530[c] & 0x800) ? c : '_';
        ++pBegin;
        ++pOut;
        while (pBegin < pEnd)
        {
            c = *pBegin;
            *pOut = (g_0000000141DE7530[c] & 0x880) ? c : '_';
            ++pBegin;
            ++pOut;
        }
    }
''','''    if (pBegin < pEnd)
    {
        *pOut = (g_0000000141DE7530[(unsigned char)*pBegin] & 0x800) ? *pBegin : '_';
        ++pBegin;
        ++pOut;
        for (; pBegin < pEnd; ++pOut)
        {
            *pOut = (g_0000000141DE7530[(unsigned char)*pBegin] & 0x880) ? *pBegin : '_';
            ++pBegin;
        }
    }
'''][w]
        t=s[:i]+L+R+X+('Done:\n' if lead==1 else '')+s[j:]
        yield '%d%d%d'%(lead,tr,w),t
def db0b():
    V='0000000140F86DB0'
    L=['return pData ? pData->nCapacity & 0x3FFFFFFF : 0;','return pData == nullptr ? 0 : pData->nCapacity & 0x3FFFFFFF;','int n = 0;\n    if (pData)\n        n = pData->nCapacity & 0x3FFFFFFF;\n    return n;','return (int)(pData ? pData->nCapacity & 0x3FFFFFFF : 0);']
    old='    if (!pData)\n        return 0;\n    return pData->nCapacity & 0x3FFFFFFF;'
    for n,s in db0():
        if n!='a' and n[2]!='0' : continue
        if n=='a': continue
        assert old in s
        s=s.replace('(g_0000000141DE7530[c] & 0x800) ? c : ','(g_0000000141DE7530[c] & 0x800) == 0 ? ').replace("== 0 ? '_'","== 0 ? '_' : c").replace('(g_0000000141DE7530[c] & 0x880) ? c : ','(g_0000000141DE7530[c] & 0x880) == 0 ? ').replace("0x880) == 0 ? '_'","0x880) == 0 ? '_' : c").replace(': c : c',': c')
        s=s.replace("0x800) == 0 ? '_' : c : c","0x800) == 0 ? '_' : c")
        for li,l in enumerate(L):
            t=s.replace(old,'    '+l)
            D='''    StringData_0000000140F86DB0* pData = pString->pData;
    char* pOut = Chars_0000000140F86DB0(pData);
    unsigned int nLength = Length_0000000140F86DB0(pData);
'''
            assert D in t
            for di,d in enumerate((D,'''    char* pOut = Chars_0000000140F86DB0(pString->pData);
    unsigned int nLength = Length_0000000140F86DB0(pString->pData);
''','''    char* pOut = pString->Chars();
    unsigned int nLength = pString->Length();
''')):
                u=t.replace(D,d)
                if di==2: u=u.replace('    StringData_0000000140F86DB0* pData;\n};','    StringData_0000000140F86DB0* pData;\n    char* Chars() { return Chars_0000000140F86DB0(pData); }\n    unsigned int Length() { return Length_0000000140F86DB0(pData); }\n};')
                yield '%s.%d%d'%(n,li,di),u
def db0c():
    V='0000000140F86DB0'
    s=dict(db0b())['000.00']
    L='''inline unsigned int Length_0000000140F86DB0(StringData_0000000140F86DB0* pData)
{
    return pData ? pData->nCapacity & 0x3FFFFFFF : 0;
}
'''
    assert L in s
    N='inline unsigned int Length_0000000140F86DB0('
    P='StringData_0000000140F86DB0'
    Ls={'0':L,
     '1':'__forceinline bool Has_%s(const %s* p) { int n = 0; if (p) n = 1; return n != 0; }\n'%(V,P)+N+P+'* pData)\n{\n    return Has_%s(pData) ? pData->nCapacity & 0x3FFFFFFF : 0;\n}\n'%V,
     '2':N+P+'* pData)\n{\n    int n = 0;\n    if (pData)\n        n = 1;\n    return n ? pData->nCapacity & 0x3FFFFFFF : 0;\n}\n',
     '3':N+P+'* pData)\n{\n    return !pData ? 0 : (unsigned int)pData->nCapacity & 0x3FFFFFFF;\n}\n',
     '4':N+P+'*& pData)\n{\n    return pData ? pData->nCapacity & 0x3FFFFFFF : 0;\n}\n',
     '5':N+'const '+P+'* const* p)\n{\n    return *p ? (*p)->nCapacity & 0x3FFFFFFF : 0;\n}\n'}
    C=s[s.index('inline char* Chars_'):s.index(L)]
    Cs={'0':C,
     '1':'inline char* Chars_%s(%s* pData)\n{\n    char* sz = nullptr;\n    if (pData)\n    {\n        sz = pData->aInline;\n        if (pData->nCapacity < 0)\n            sz = *(char**)sz;\n    }\n    return sz;\n}\n\n'%(V,P),
     '2':'inline char* Chars_%s(%s* pData)\n{\n    return pData->nCapacity < 0 ? *(char**)pData->aInline : pData->aInline;\n}\n\n'%(V,P),
     '3':'inline char* Chars_%s(%s* pData)\n{\n    char* sz = (char*)(pData + 1) - 8;\n    if (pData->nCapacity < 0)\n        sz = *(char**)sz;\n    return sz;\n}\n\n'%(V,P)}
    D='''    StringData_0000000140F86DB0* pData = pString->pData;
    char* pOut = Chars_0000000140F86DB0(pData);
    unsigned int nLength = Length_0000000140F86DB0(pData);
'''
    a=s.index("    if (pBegin < pEnd)\n"); b=s.index('    *pOut = 0;\n')
    X=[s[a:b],'''    if (pBegin < pEnd)
    {
        unsigned char c = *pBegin;
        unsigned char o = (g_0000000141DE7530[c] & 0x800) == 0 ? '_' : c;
        ++pBegin;
        *pOut++ = o;
        while (pBegin < pEnd)
        {
            c = *pBegin;
            o = (g_0000000141DE7530[c] & 0x880) == 0 ? '_' : c;
            ++pBegin;
            *pOut++ = o;
        }
    }
''','''    if (pBegin < pEnd)
    {
        unsigned char c = *pBegin;
        if ((g_0000000141DE7530[c] & 0x800) == 0)
            c = '_';
        ++pBegin;
        *pOut++ = c;
        while (pBegin < pEnd)
        {
            c = *pBegin;
            if ((g_0000000141DE7530[c] & 0x880) == 0)
                c = '_';
            ++pBegin;
            *pOut++ = c;
        }
    }
''','''    if (pBegin < pEnd)
    {
        *pOut++ = First_0000000140F86DB0(*pBegin++);
        while (pBegin < pEnd)
            *pOut++ = Next_0000000140F86DB0(*pBegin++);
    }
''']
    HP='''__forceinline char First_0000000140F86DB0(char c) { return (g_0000000141DE7530[(unsigned char)c] & 0x800) == 0 ? '_' : c; }
__forceinline char Next_0000000140F86DB0(char c) { return (g_0000000141DE7530[(unsigned char)c] & 0x880) == 0 ? '_' : c; }
'''
    for (cn,c),(ln,l),xi,di in itertools.product(Cs.items(),Ls.items(),range(4),(0,1,2)):
        d=[D,'''    char* pOut = Chars_0000000140F86DB0(pString->pData);
    unsigned int nLength = Length_0000000140F86DB0(pString->pData);
''','''    char* pOut = Chars_0000000140F86DB0(pString->pData);
    %s* pData = pString->pData;
    unsigned int nLength = Length_0000000140F86DB0(pData);
'''%P][di]
        if ln=='5': d=d.replace('Length_0000000140F86DB0(','Length_0000000140F86DB0(&')
        t=(s[:a]+X[xi]+s[b:]).replace(C,c).replace(L,l).replace(D,d)
        t=t.replace(l,l+HP,1)
        yield cn+ln+str(xi)+str(di),t
def db0d():
    V='0000000140F86DB0'; P='StringData_'+V
    d=dict(db0c())
    s=d['0000']
    L='''inline unsigned int Length_0000000140F86DB0(StringData_0000000140F86DB0* pData)
{
    return pData ? pData->nCapacity & 0x3FFFFFFF : 0;
}
'''
    C=s[s.index('inline char* Chars_'):s.index(L)]
    D='''    StringData_0000000140F86DB0* pData = pString->pData;
    char* pOut = Chars_0000000140F86DB0(pData);
    unsigned int nLength = Length_0000000140F86DB0(pData);
'''
    assert D in s
    CS=[C]
    def f(b): CS.append('inline char* Chars_%s(%s* pData)\n{\n%s}\n\n'%(V,P,b))
    f('    int n = ((int*)pData)[4];\n    char* sz = (char*)pData + 0x20;\n    if (n < 0)\n        sz = *(char**)sz;\n    return sz;\n')
    f('    unsigned long long a = (unsigned long long)pData;\n    char* sz = (char*)(a + 0x20);\n    if (*(int*)(a + 0x10) < 0)\n        sz = *(char**)sz;\n    return sz;\n')
    f('    char* sz = &pData->aInline[0];\n    if (pData->nCapacity & 0x80000000)\n        sz = *(char**)sz;\n    return sz;\n')
    f('    char* sz = pData->aInline;\n    if ((unsigned int)pData->nCapacity >> 31)\n        sz = *(char**)sz;\n    return sz;\n')
    f('    char* sz = pData->aInline;\n    if (pData->nCapacity >= 0)\n        return sz;\n    return *(char**)sz;\n')
    CS.append(C.replace('inline char*','__forceinline char*').replace('* pData)','& tData)').replace('pData->','tData.'))
    LS=[L]
    def g(b): LS.append('inline unsigned int Length_%s(%s* pData)\n{\n%s}\n'%(V,P,b))
    g('    unsigned int n = 0;\n    if (pData)\n        n = pData->nCapacity & 0x3FFFFFFF;\n    return n;\n')
    g('    unsigned int n;\n    if (pData)\n        n = pData->nCapacity;\n    else\n        n = 0;\n    return n & 0x3FFFFFFF;\n')
    g('    unsigned long long a = (unsigned long long)pData;\n    return a ? *(int*)(a + 0x10) & 0x3FFFFFFF : 0;\n')
    g('    if ((char*)pData != nullptr)\n        return pData->nCapacity & 0x3FFFFFFF;\n    return 0;\n')
    DS=[D,'    char* pOut = Chars_X(pString->pData);\n    unsigned int nLength = Length_X(pString->pData);\n'.replace('X',V),
     '    unsigned int nLength = Length_X(pString->pData);\n    char* pOut = Chars_X(pString->pData);\n'.replace('X',V),
     '    String_X& tString = *pString;\n    char* pOut = Chars_X(tString.pData);\n    unsigned int nLength = Length_X(tString.pData);\n'.replace('X',V)]
    for (ci,c),(li,l),(di,dd) in itertools.product(enumerate(CS),enumerate(LS),enumerate(DS)):
        if ci==6: dd=dd.replace('Chars_%s('%V,'Chars_%s(*'%V)
        t=s.replace(C,c).replace(L,l).replace(D,dd)
        yield '%d%d%d'%(ci,li,di),t
