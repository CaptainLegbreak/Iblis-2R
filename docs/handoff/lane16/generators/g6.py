import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g5; from has import H
def gen():
    v='141054590'; s=g5.O[v]
    s=s.replace('nLengthAndFlags','nLength')
    a=s.index('    const char* Text() const'); b=s.index('};',a)
    s=s[:a]+s[b:]
    s=s.replace('struct Node_141054590\n',H(v,'Name_141054590',tx='p->aText')+'// The characters of a shared text that is known to be there.\n__forceinline const char* Chars_141054590(const Name_141054590* p)\n{\n    const char* pText = p->aText;\n    if (p->nLength < 0)\n        pText = *(const char* const*)pText;\n    return pText;\n}\n\nstruct Node_141054590\n',1)
    c=s[s.index('        if (pName)\n'):s.index('    }\n    else\n')]
    L='        if (HasText_141054590(pName))\n            tRef.sub_0000000140773F70(Chars_141054590(pName), pName->nLength & 0x3FFFFFFF);\n'
    s=s.replace(c,L)
    yield 'a',s
    yield 'b',s.replace('Name_141054590* pName = (Name_141054590*)pSource->pOther;','const Name_141054590* pName = (const Name_141054590*)pSource->pOther;')
