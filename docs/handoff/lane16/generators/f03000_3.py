import sys,itertools; sys.path.insert(0,'/root/s/tx'); import f03000_1 as a1
DT={'one':None,'mem':'''    __forceinline ~Ref_140F03000()
    {
        if (pShared && (*(std::atomic<int>*)&pShared->nRefs)-- == 1)
            pShared->Free();
    }
''','rel':'''    __forceinline ~Ref_140F03000()
    {
        if (pShared && pShared->Drop())
            pShared->Free();
    }
'''}
OLD='''    __forceinline ~Ref_140F03000()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
'''
FREE='''    __forceinline bool Drop() { return (*(std::atomic<int>*)&nRefs)-- == 1; }
    __forceinline void Free()
    {
        Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(this, 0);
        else
            sub_00000001407E3030(this, 0);
    }
'''
CT='    __forceinline Format_140F02E80() : b0(true), b1(true), b2(true), b3(true), n4(0), n8(0) {}\n'
SET=['tUsed.b0 = tUsed.b1 = tUsed.b2 = tUsed.b3 = true;\n        tUsed.n8 = 0;','*(int*)&tUsed = 0x1010101;\n        tUsed.n8 = 0;']
TEST=['if (!tRead.tRef.pShared)','if (tRead.tRef.pShared == nullptr)']
def gen():
    for l,t in a1.gen():
        if not (l.startswith('v1 bool')): continue
        for (di,d),(si,s),na,k in itertools.product(DT.items(),enumerate(SET),('','__declspec(noalias) '),(0,1,2)):
            u=t.replace('*(int*)&tUsed = 0x1010101;\n        tUsed.n8 = 0;',s)
            u=u.replace('    int n8;                                 // 0x08\n','    int n8;                                 // 0x08\n'+CT)
            if d: 
                assert OLD in u; u=u.replace(OLD,d); u=u.replace('    __forceinline void Release()',FREE+'    __forceinline void Release()')
            u=u.replace('Text_140F03000 sub_0000000140F035D0(const',na+'Text_140F03000 sub_0000000140F035D0(const')
            if k==1: u=u.replace('if (!tRead.tRef.pShared)\n        return Text_140F03000();\n    return sub_0000000140F035D0(tRead, tUsed, pArg6);','if (tRead.tRef.pShared)\n        return sub_0000000140F035D0(tRead, tUsed, pArg6);\n    return Text_140F03000();')
            if k==2: u=u.replace('if (!tRead.tRef.pShared)\n','const Shared_0000000140614050* pRead = tRead.tRef.pShared;\n    if (!pRead)\n')
            yield l+' %s s%d n%d k%d'%(di,si,len(na)>0,k),u
