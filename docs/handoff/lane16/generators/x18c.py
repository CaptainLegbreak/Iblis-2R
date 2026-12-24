import sys,itertools; sys.path.insert(0,'/root/s/tx'); import x18b
R={k:v for k,v in x18b.gen()}
F={'a':'''    __forceinline Index_1407A6F20 IndexOf(const Text_1407A6F20& t) const
    {
        for (unsigned int i = 0; i < nSize; ++i)
        {
            if (sub_0000000140774F60(&t, &pData[i]))
                return i;
        }
        return g_0000000141C48F60;
    }
''','b':'''    __forceinline Index_1407A6F20 IndexOf(const Text_1407A6F20& t) const
    {
        const unsigned int nItems = nSize;
        for (unsigned int i = 0; i < nItems; ++i)
        {
            if (sub_0000000140774F60(&t, &pData[i]))
                return i;
        }
        return g_0000000141C48F60;
    }
''','r':x18b.I['r']}
def gen():
    for k,f,a,ty,na,ad in itertools.product(('qba0','qda0','qca0','qbb0','sba0'),F,'01','012',(0,1),(0,1,2)):
        s=R.get(k+'r'+a+ty)
        if not s: continue
        s=s.replace(x18b.I['r'],F[f])
        if na: s=s.replace('bool sub_0000000140774F60(','__declspec(noalias) bool sub_0000000140774F60(')
        if ad==1: s=s.replace('''        if (pShared)
            pShared->AddRef();
    }''','''        if (t.pShared)
            t.pShared->AddRef();
    }''')
        if ad==2: s=s.replace('''    __forceinline Text_1407A6F20(const Text_1407A6F20& t) : pShared(t.pShared)
    {''','''    __forceinline Text_1407A6F20(const Text_1407A6F20& t)
    {
        *(std::atomic<Shared_00000001405A5060*>*)&pShared = t.pShared;''') if 0 else s.replace('''    __forceinline ~Text_1407A6F20()
    {
        if (pShared)
            pShared->Release();''','''    __forceinline ~Text_1407A6F20()
    {
        Shared_00000001405A5060* p = pShared;
        if (p)
            p->Release();''')
        yield k+f+a+ty+str(na)+str(ad),s
