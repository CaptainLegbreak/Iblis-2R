import sys,itertools; sys.path.insert(0,'/root/s/tx'); import m85
S=dict(m85.gen())
A0='''        pData = (Entry_14100A580*)Allocate_14100A580((unsigned long long)n * 16);
        if (pData)
        {
            nPlaces = n;
'''
A={'0':A0,'1':'''        if (AllocatePlaces(n))
        {
''','2':'''        Entry_14100A580* pNew = (Entry_14100A580*)Allocate_14100A580((unsigned long long)n * 16);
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
        if (g_0000000141CF8060)
            pData = (Entry_14100A580*)g_0000000141CF8060(nSize, 16, 0);
        else
            pData = (Entry_14100A580*)sub_0000000140771E50(nSize, 16, 0);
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
        if sp==1: s=s.replace('const Entry_14100A580& t = pTable->pData[i];','const Entry_14100A580* const pEntry = &pTable->pData[i];\n        const Entry_14100A580& t = *pEntry;')
        if sp==2: s=s.replace('        Entry_14100A580* p = &pData[i];\n        sub_00000001405AD780((SharedRef_00000001405A5060*)&p->tKey, (Shared_00000001405A5060*)t.tKey.pBlock);\n        p->nValue = t.nValue;\n','        pData[i].Set(t);\n').replace('    __forceinline Entry_14100A580(const','    __forceinline void Set(const Entry_14100A580& t)\n    {\n        sub_00000001405AD780((SharedRef_00000001405A5060*)&tKey, (Shared_00000001405A5060*)t.tKey.pBlock);\n        nValue = t.nValue;\n    }\n    __forceinline Entry_14100A580(const')
        if sp==3: s=s.replace('        for (unsigned int nStep = 0; pData[i].nValue >= 0;)','        unsigned int nStep = 0;\n        for (const Entry_14100A580* p = &pData[i]; p->nValue >= 0; p = &pData[i])').replace('(t.tKey, pData[i].tKey)','(t.tKey, p->tKey)')
        yield w+x+a+c+z+str(sp),s
