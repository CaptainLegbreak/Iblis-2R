import itertools
S=open('/root/s/tx/f9c.cpp').read()
F='''    int n = 0;
    if (pText && *pText)
        n = 1;
    return n != 0;
'''
assert F in S
FF={'0':F,'1':'    int n = 0;\n    if (pText)\n        n = *pText;\n    return n != 0;\n','2':'    int n = 1;\n    if (!pText || !*pText)\n        n = 0;\n    return n != 0;\n','3':'    int n;\n    if (pText && *pText)\n        n = 1;\n    else\n        n = 0;\n    return n != 0;\n','4':'    const int n = pText && *pText;\n    return n != 0;\n','5':'    const int n = pText && *pText ? 1 : 0;\n    return n != 0;\n','6':'    unsigned int n = pText != nullptr;\n    if (n)\n        n = *pText != 0;\n    return n != 0;\n','7':'    char c = 0;\n    if (pText)\n        c = *pText;\n    return c != 0;\n','8':'    const char c = pText ? *pText : 0;\n    return c != 0;\n','9':'    const char* p2 = pText ? pText : "";\n    return *p2 != 0;\n'}
i=S.index('    String_140F9CFF0* pString = pObject->pName;'); j=S.index('    pObject->Refresh();')
B=S[i:j]
def body(neg,els,recv):
    use='''        NameId;
'''
    A='''    {
        Name_140F9CFF0 tName;
        const int nLength = Length_140F9CFF0(pString);
        const char* pName = Data_140F9CFF0(pString);
        sub_00000001407E6720(&tName, pName, nLength);
        pObject->tName = tName;
    }
'''
    E={'0':'        sub_00000001407E6720(&pObject->tName, "Master", 0);\n','1':'        Name_140F9CFF0* pTo = &pObject->tName;\n        sub_00000001407E6720(pTo, "Master", 0);\n','2':'        Set_140F9CFF0(&pObject->tName, "Master");\n','3':'        Set2_140F9CFF0(pObject, "Master");\n'}[els]
    E='    {\n'+E+'    }\n'
    h='    const String_140F9CFF0* const pString = pObject->pName;\n' if recv=='c' else '    String_140F9CFF0* pString = pObject->pName;\n'
    if recv=='r': h='    Name_140F9CFF0& rName = pObject->tName;\n'+h; E=E.replace('&pObject->tName','&rName'); A=A.replace('pObject->tName','rName')
    if neg: return h+'    if (!HasText_140F9CFF0(pString))\n'+E+'    else\n'+A
    return h+'    if (HasText_140F9CFF0(pString))\n'+A+'    else\n'+E
SET='''__forceinline void Set_140F9CFF0(Name_140F9CFF0* p, const char* pText) { sub_00000001407E6720(p, pText, 0); }
__forceinline void Set2_140F9CFF0(Object_140F9CFF0* p, const char* pText) { sub_00000001407E6720(&p->tName, pText, 0); }
'''
def gen():
    for f,n,e,r,x in itertools.product(FF,(0,1),'0123','0cr',(0,1,2)):
        s=S.replace(F,FF[f]).replace(B,body(n,e,r)).replace('// 0x0000000140F9CFF0\n',SET+'// 0x0000000140F9CFF0\n')
        if x==1: s=s.replace('const char* pText = Data1_140F9CFF0(p);\n    ','const char* const pText = Data1_140F9CFF0(p);\n    ').replace('HasText_140F9CFF0(const String_140F9CFF0* p)','HasText_140F9CFF0(const String_140F9CFF0* const& p)')
        if x==2: s=s.replace('HasText_140F9CFF0(pString)','HasText_140F9CFF0(pObject->pName)')
        yield f+str(n)+e+r+str(x),s
