import sys,itertools; sys.path.insert(0,'/root/s/tx'); from has import H
W='/home/claude/iblis-2r/work/'
import os
O={}
for v in('141009D00','140773DA0'):
    f='/root/s/tx/orig_%s.cpp'%v
    if not os.path.exists(f): open(f,'w').write(open(W+v+'/candidate.cpp').read())
    O[v]=open(f).read()
def dfd0():
    v='141009D00'; s=O[v]
    h=H(v,'Text_141009D00')
    s=s.replace('struct Name_141009D00',h+'struct Name_141009D00',1)
    c='''    const char* szText;
    if (!pName->pText || !(szText = pName->pText->c_str()) || !*szText)
'''
    assert c in s
    for a in('    if (!HasText_141009D00(pName->pText))\n','    if (IsEmpty_141009D00(pName->pText))\n'):
        yield a[:30],s.replace(c,a).replace('struct Name_141009D00','__forceinline bool IsEmpty_141009D00(const Text_141009D00* p) { return !HasText_141009D00(p); }\nstruct Name_141009D00',1)
def ec0():
    v='140773DA0'; s=O[v]
    s=s.replace('struct String_140773DA0\n',H(v,'StringData_140773DA0')+'struct String_140773DA0\n',1)
    c='    char* szText = pString->GetText();\n    if (szText && *szText)\n'; assert c in s
    yield 'a',s.replace(c,'    if (HasText_140773DA0(pString->pShared))\n')
    t=s.replace(c,'    if (HasText_140773DA0(pString->pShared))\n').replace('        return nLength >= 0 ? aInline : pHeap;','        char* p = aInline;\n        if (nLength < 0)\n            p = *(char**)p;\n        return p;')
    yield 'b',t
