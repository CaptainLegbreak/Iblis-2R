import itertools
S=open('/root/s/tx/140EA60C0.cpp').read()
T0='''        TextView_141083170 tName;
        tName.nLength = Length_140EA60C0(pText);
        tName.pText = Data_140EA60C0(pText);
'''
assert T0 in S
T={'a':T0,'b':'''        const unsigned int nLength = Length_140EA60C0(pText);
        const char* p = Data_140EA60C0(pText);
        TextView_141083170 tName;
        tName.pText = p;
        tName.nLength = nLength;
''','c':'''        const unsigned int nLength = Length_140EA60C0(pText);
        const char* p = Data_140EA60C0(pText);
        TextView_141083170 tName;
        tName.nLength = nLength;
        tName.pText = p;
''','d':'''        TextView_141083170 tName(Data_140EA60C0(pText), Length_140EA60C0(pText));
''','e':'''        TextView_141083170 tName;
        tName.pText = Data_140EA60C0(pText);
        tName.nLength = Length_140EA60C0(pText);
'''}
CT='''    __forceinline TextView_141083170() {}
    __forceinline TextView_141083170(const char* p, unsigned int n) : pText(p), nLength(n) {}
};
struct Value_140EA60C0'''
D0='''    const char* pText = nullptr;
    if (p)
    {
        pText = p->aNear;
        if (p->nLength < 0)
            pText = *(const char* const*)pText;
    }
    return pText;
'''
assert D0 in S
D={0:D0,1:'''    if (!p)
        return nullptr;
    const char* pText = p->aNear;
    if (p->nLength < 0)
        pText = *(const char* const*)pText;
    return pText;
''',2:'    return p ? (p->nLength < 0 ? p->pFar : p->aNear) : nullptr;\n',3:'''    const char* pText;
    if (p)
    {
        pText = p->aNear;
        if (p->nLength < 0)
            pText = *(const char* const*)pText;
    }
    else
        pText = nullptr;
    return pText;
'''}
# ids
I0='''    Slice_140984890 tIds;
    tIds.Assign(tNames);
'''
def gen():
    for t,d,i,x in itertools.product(T,D,(0,1,2),(0,1)):
        s=S.replace('};\n\nstruct Value_140EA60C0',CT,1) if t=='d' else S
        s=s.replace(T0,T[t]).replace(D0,D[d])
        if i==1: s=s.replace(I0,'    Slice_140984890 tIds = tNames;\n')
        if i==2: s=s.replace(I0,'    Slice_140984890 tAll;\n    tAll.Assign(tNames);\n    const Slice_140984890 tIds = tAll;\n')
        if x: s=s.replace('''    for (unsigned long long n = nCount; n; --n, ++pId, ++pOut)
''','''    for (unsigned int i = 0; i < nCount; ++i, ++pId, ++pOut)
''')
        yield t+str(d)+str(i)+str(x),s
