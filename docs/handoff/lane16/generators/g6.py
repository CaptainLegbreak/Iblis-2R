import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g5; from has import H
def gen():
    v='1410D8860'; s=g5.O[v]
    s=s.replace('nLengthAndFlags','nLength')
    a=s.index('    const char* Text() const'); b=s.index('};',a)
    s=s[:a]+s[b:]
    s=s.replace('struct Node_1410D8860\n',H(v,'Name_1410D8860',tx='p->aText')+'// The characters of a shared text that is known to be there.\n__forceinline const char* Chars_1410D8860(const Name_1410D8860* p)\n{\n    const char* pText = p->aText;\n    if (p->nLength < 0)\n        pText = *(const char* const*)pText;\n    return pText;\n}\n\nstruct Node_1410D8860\n',1)
    c=s[s.index('        if (pName)\n'):s.index('    }\n    else\n')]
    L='        if (HasText_1410D8860(pName))\n            tRef.sub_00000001407E5090(Chars_1410D8860(pName), pName->nLength & 0x3FFFFFFF);\n'
    s=s.replace(c,L)
    yield 'a',s
    yield 'b',s.replace('Name_1410D8860* pName = (Name_1410D8860*)pSource->pOther;','const Name_1410D8860* pName = (const Name_1410D8860*)pSource->pOther;')
