import itertools
S=open('/root/s/tx/140F9CFF0.cpp').read()
i=S.index('// The length of a shared text'); j=S.index('void sub_00000001407E6720(')
P=S[:i]; M=S[j:]
LL='__forceinline int Length_140F9CFF0(const String_140F9CFF0* p) { return p ? p->nFlags & 0x3FFFFFFF : 0; }\n'
D={'s':'''    const char* x = nullptr;
    if (p)
    {
        x = p->aInline;
        if (p->nFlags < 0)
            x = *(const char* const*)x;
    }
    return x;''','q':'''    const char* x = nullptr;
    if (p)
    {
        const char* q = p->aInline;
        if (p->nFlags < 0)
            q = *(const char* const*)q;
        x = q;
    }
    return x;''','r':'''    if (!p)
        return nullptr;
    const char* q = p->aInline;
    if (p->nFlags < 0)
        q = *(const char* const*)q;
    return q;''','t':'    return p ? (p->nFlags >= 0 ? p->aInline : *(char* const*)p->aInline) : nullptr;'}
OLDT='''    const char* pText = Data_140F9CFF0(pString);
    if (pText && *pText)
'''
assert OLDT in M
T={'0':OLDT,'h':'    if (HasText_140F9CFF0(pString))\n','e':'    if (!IsEmpty_140F9CFF0(pString))\n'}
def gen():
    for d1,d2,t,g,o in itertools.product(D,D,T,(0,1,2),(0,1,2)):
        h='// The length of a shared text, 0 for none.\n'+LL+'// The characters of a shared text, which are in place or elsewhere, or null for none.\n'
        h+='__forceinline const char* Data1_140F9CFF0(const String_140F9CFF0* p)\n{\n%s\n}\n'%D[d1]
        h+='__forceinline const char* Data_140F9CFF0(const String_140F9CFF0* p)\n{\n%s\n}\n'%D[d2]
        h+='__forceinline bool HasText_140F9CFF0(const String_140F9CFF0* p)\n{\n    const char* pText = Data1_140F9CFF0(p);\n    return pText && *pText;\n}\n__forceinline bool IsEmpty_140F9CFF0(const String_140F9CFF0* p)\n{\n    const char* pText = Data1_140F9CFF0(p);\n    return !pText || !*pText;\n}\n\n'
        m=M.replace(OLDT,T[t]).replace('const char* pText = Data_','const char* pText = Data1_')
        if g==1: m=m.replace('''    if (HasText''','    if (pObject->pName && HasText').replace('if (!IsEmpty','if (pObject->pName && !IsEmpty')
        if g==2: m=m.replace('    String_140F9CFF0* pString = pObject->pName;\n','').replace('(pString)','(pObject->pName)')
        if o==1: m=m.replace('''        const int nLength = Length_140F9CFF0(pString);
        const char* pName = Data_140F9CFF0(pString);
        sub_00000001407E6720(&tName, pName, nLength);''','        sub_00000001407E6720(&tName, Data_140F9CFF0(pString), Length_140F9CFF0(pString));')
        if o==2: m=m.replace('''        const int nLength = Length_140F9CFF0(pString);
        const char* pName = Data_140F9CFF0(pString);
        sub_00000001407E6720(&tName, pName, nLength);''','        sub_00000001407E6720(&tName, Data_140F9CFF0(pString), pString->nFlags & 0x3FFFFFFF);')
        yield d1+d2+t+str(g)+str(o),P+h+m
