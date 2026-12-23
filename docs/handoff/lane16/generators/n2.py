import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import n1
def gen():
    s=dict(n1.gen())['11000']
    a=s.index('        const Shared_0000000140614050* p = t.tRef.pShared;\n        if (p)'); b=s.index('    }\n};\n__forceinline bool StartsWith')
    C=['''        const Shared_0000000140614050* p = t.tRef.pShared;
        if (p)
        {
            nLength = p->Length();
            pText = p->Data();
        }
        else
        {
            pText = nullptr;
            nLength = 0;
        }
''','''        const Shared_0000000140614050* p = t.tRef.pShared;
        if (p)
        {
            const unsigned int n = p->Length();
            pText = p->Data();
            nLength = n;
        }
        else
        {
            pText = nullptr;
            nLength = 0;
        }
''','''        nLength = t.Length();
        pText = t.Data();
''','''        nLength = Len_X(t.tRef.pShared);
        pText = Data_X(t.tRef.pShared);
''','''        const unsigned int n = Len_X(t.tRef.pShared);
        const char* p = Data_X(t.tRef.pShared);
        pText = p;
        nLength = n;
''','''        const Shared_0000000140614050* p = t.tRef.pShared;
        const unsigned int n = Len_X(p);
        const char* q = Data_X(p);
        pText = q;
        nLength = n;
''','''        pText = Data_X(t.tRef.pShared);
        nLength = Len_X(t.tRef.pShared);
''']
    H='''__forceinline const char* Data_X(const Shared_0000000140614050* p)
{
    const char* pText;
    if (p)
    {
        pText = p->aText;
        if (p->nLength < 0)
            pText = *(const char* const*)pText;
    }
    else
        pText = nullptr;
    return pText;
}
__forceinline unsigned int Len_X(const Shared_0000000140614050* p) { return p ? p->nLength & 0x3FFFFFFF : 0; }
'''
    ND=['''        const char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(const char* const*)sz;
''','''        const char* sz = aText;
        if (nLength < 0)
            sz = *(const char* const*)sz;
        return sz;
''','''        return nLength < 0 ? *(const char* const*)aText : aText;
''']
    CALL=['StartsWith(tDir, pMount->tFolder)','sub_0000000140817350(Data_X(tDir.tRef.pShared), Data_X(pMount->tFolder.tRef.pShared), Len_X(tDir.tRef.pShared), Len_X(pMount->tFolder.tRef.pShared))','sub_0000000140817350(tDir.Data(), pMount->tFolder.Data(), tDir.Length(), pMount->tFolder.Length())','StartsWith(View_140800250(tDir), View_140800250(pMount->tFolder))']
    i=s.index('            nLast = 32;'); 
    E=['''        unsigned long nLast;
        if (!_BitScanForward(&nLast, nMask))
            nLast = 32;
        nIndex = nLast;
''','''        unsigned long nLast;
        nIndex = _BitScanForward(&nLast, nMask) ? nLast : 32;
''','''        unsigned long nLast;
        if (_BitScanForward(&nLast, nMask))
            nIndex = nLast;
        else
            nIndex = 32;
''','''        unsigned long nLast;
        const bool bAny = _BitScanForward(&nLast, nMask) != 0;
        nIndex = bAny ? nLast : 32;
''','''        nIndex = First_X(nMask);
''','''        if (!_BitScanForward(&nIndex, nMask))
            nIndex = 32;
''']
    F='static inline int First_X(unsigned int nMask)\n{\n    unsigned long n;\n    return _BitScanForward(&n, nMask) ? (int)n : 32;\n}\n'
    for (ci,c),(ni,n),(ki,k),(ei,e),(vi,vt) in itertools.product(enumerate(C),enumerate(ND),enumerate(CALL),enumerate(E),enumerate(('const&','val'))):
        if ki in(1,2) and (ci or vi): continue
        t=s[:a]+c+s[b:]
        t=t.replace(ND[0],n).replace(CALL[0],k).replace(E[0],e)
        t=t.replace('struct View_140800250\n',H+'struct View_140800250\n')
        if ei==4: t=t.replace('// The number of characters before',F+'// The number of characters before')
        if vi: t=t.replace('StartsWith(View_140800250 tText, View_140800250 tPrefix)','StartsWith(const View_140800250& tText, const View_140800250& tPrefix)')
        yield '%d%d%d%d%d'%(ci,ni,ki,ei,vi),t.replace('_X(','_140800250(')
