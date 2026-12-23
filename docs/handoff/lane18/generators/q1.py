from atom import w,W
import itertools,re
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
# 141507120
v='141507120'; s=open(f'{W}{v}/o.cpp').read()
L='    // non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round\n    for (int nOnce = 1; nOnce; --nOnce) {}\n'
R='    return (nCounter / nFrequency) * 1000000000 + (nCounter % nFrequency) * 1000000000 / nFrequency;\n'
b=rep(s,L+'\n','')
w(v,'a0',rep(b,R,L+R)); w(v,'a1',b); w(v,'a2',rep(b,'    _LARGE_INTEGER tCounter;\n',L+'    _LARGE_INTEGER tCounter;\n'))
w(v,'a3',rep(b,R,'    const long long nTime ='+R.replace('    return','')+L+'    return nTime;\n')); w(v,'a4',rep(b,'    return (unsigned int)nNext;',L+'    return (unsigned int)nNext;')); w(v,'a5',rep(b,'    long long nState = g',L+'    long long nState = g'))
# 1412B3B10
v='1412B3B10'; s=open(f'{W}{v}/nb.cpp').read()
D=[l for l in s.split('\n') if l.startswith('static __forceinline void VanishingCheck')][0]
for n,x in enumerate(['','if (!bOk) VanishingLoop(1);','VanishingLoop(1);','VanishingLoop(2);','VanishingLoop(1); VanishingLoop(1);','for (int nOnce = 1; nOnce; --nOnce) {}','VanishingLoop(bOk);']):
    w(v,f'a{n}',rep(s,D,'static __forceinline void VanishingCheck(bool bOk) { '+x+' }'))
w(v,'a7',re.sub(r'VanishingCheck\((.*?) == 0\);',r'if (\1 != 0) return;',s.replace(D,'')))
# 141013650
v='141013650'; H='''extern int g_0000000141D38140;   // 0x0000000141D38140
'''
S='''struct S
{
    float fScale;                           // 0x00
    float fOffset;                          // 0x04
    int n08;                                // 0x08
    int nC;                                 // 0x0C
    long long nCount;                       // 0x10
%s};

// 0x0000000141013650
%s'''
n=0
C=['S::S() : fScale(1.0f), fOffset(0.0f), n08(0), nC(g_0000000141D38140), nCount(1) {}\n',
'S::S()\n{\n    fScale = 1.0f;\n    fOffset = 0.0f;\n    n08 = 0;\n    nC = g_0000000141D38140;\n    nCount = 1;\n}\n',
'S::S() : fScale(1.0f), fOffset(0.0f), n08(0)\n{\n    nC = g_0000000141D38140;\n    nCount = 1;\n}\n']
for c in C:
    for pre in ('','// iblis: std:c++17\n'):
        w(v,f'a{n}',pre+H+S%('\n    S();\n',c)); n+=1
for body in ('    s->fScale = 1.0f;\n    s->fOffset = 0.0f;\n    s->n08 = 0;\n    s->nC = g_0000000141D38140;\n    s->nCount = 1;\n    return s;\n',
 '    s->n08 = 0;\n    s->fOffset = 0.0f;\n    s->fScale = 1.0f;\n    s->nC = g_0000000141D38140;\n    s->nCount = 1;\n    return s;\n',
 '    s->n08 = 0;\n    s->fScale = 1.0f;\n    s->fOffset = 0.0f;\n    s->nC = g_0000000141D38140;\n    s->nCount = 1;\n    return s;\n'):
    w(v,f'a{n}',H+S%('','S* sub_0000000141013650(S* s)\n{\n'+body+'}\n')); n+=1
w(v,f'a{n}',H+(S%('','S* sub_0000000141013650(S* s)\n{\n    S t = { 1.0f, 0.0f, 0, g_0000000141D38140, 1 };\n    *s = t;\n    return s;\n}\n')));n+=1
w(v,f'a{n}',H+(S%('','S sub_0000000141013650()\n{\n    S t = { 1.0f, 0.0f, 0, g_0000000141D38140, 1 };\n    return t;\n}\n')));n+=1
w(v,f'a{n}',H+(S%('','S sub_0000000141013650()\n{\n    return { 1.0f, 0.0f, 0, g_0000000141D38140, 1 };\n}\n')));n+=1
w(v,f'a{n}',H+(S%('','S sub_0000000141013650()\n{\n    S t;\n    t.fScale = 1.0f;\n    t.fOffset = 0.0f;\n    t.n08 = 0;\n    t.nC = g_0000000141D38140;\n    t.nCount = 1;\n    return t;\n}\n')))
