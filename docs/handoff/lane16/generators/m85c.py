import sys,itertools; sys.path.insert(0,'/root/s/tx'); import m85
S=dict(m85.gen())
A0='''        pData = (Entry_14108E850*)Allocate_14108E850((unsigned long long)n * 16);
        if (pData)
        {
            nPlaces = n;
'''
A={'0':A0,'1':'''        if (AllocatePlaces(n))
        {
''','2':'''        Entry_14108E850* pNew = (Entry_14108E850*)Allocate_14108E850((unsigned long long)n * 16);
        pData = pNew;
        if (pNew)
        {
            nPlaces = n;
'''}
AP='''    __forceinline bool AllocatePlaces(unsigned int n)
    {
        const unsigned long long nSize = (unsigned long long)n * 16;
        if (!nSize)
        {
            pData = nullptr;
            return false;
        }
        if (g_0000000141DE7268)
            pData = (Entry_14108E850*)g_0000000141DE7268(nSize, 16, 0);
        else
            pData = (Entry_14108E850*)sub_00000001407E2F70(nSize, 16, 0);
        if (!pData)
            return false;
        nPlaces = n;
        return true;
    }
'''
C={'0':'        ++nCount;\n','1':'        nCount = nCount + 1;\n','2':'        const unsigned int nOld = nCount;\n        nCount = nOld + 1;\n'}
def gen():
    for w,x,a,c,z,sp in itertools.product('abc','02',A,C,'01',(0,1,2,3)):
        s=S[w+x+'0'+z+'01']; assert A0 in s and C['0'] in s
        s=s.replace(A0,A[a]).replace(C['0'],C[c])
        if a=='1': s=s.replace('    __forceinline bool Allocate(',AP+'    __forceinline bool Allocate(')
        if sp==1: s=s.replace('const Entry_14108E850& t = pTable->pData[i];','const Entry_14108E850* const pEntry = &pTable->pData[i];\n        const Entry_14108E850& t = *pEntry;')
        if sp==2: s=s.replace('        Entry_14108E850* p = &pData[i];\n        sub_000000014061D0E0((SharedRef_0000000140614050*)&p->tKey, (Shared_0000000140614050*)t.tKey.pBlock);\n        p->nValue = t.nValue;\n','        pData[i].Set(t);\n').replace('    __forceinline Entry_14108E850(const','    __forceinline void Set(const Entry_14108E850& t)\n    {\n        sub_000000014061D0E0((SharedRef_0000000140614050*)&tKey, (Shared_0000000140614050*)t.tKey.pBlock);\n        nValue = t.nValue;\n    }\n    __forceinline Entry_14108E850(const')
        if sp==3: s=s.replace('        for (unsigned int nStep = 0; pData[i].nValue >= 0;)','        unsigned int nStep = 0;\n        for (const Entry_14108E850* p = &pData[i]; p->nValue >= 0; p = &pData[i])').replace('(t.tKey, pData[i].tKey)','(t.tKey, p->tKey)')
        yield w+x+a+c+z+str(sp),s
