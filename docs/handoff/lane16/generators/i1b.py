import itertools,sys; sys.path.insert(0,'/root/s/tx'); import i1
S=dict(i1.gen())['17objt']; V='1407F0B30'
def gen():
    R='''        if (nRefs-- == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
'''
    assert R in S
    Rs=[R,R.replace('nRefs-- == 1','nRefs.fetch_sub(1) == 1'),R.replace('nRefs-- == 1','--nRefs == 0'),
        '        if (nRefs-- == 1)\n        {\n            Destroy(0);\n            Free_1407F0B30(this);\n        }\n']
    FR='''__forceinline void Free_1407F0B30(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

// Something counted:'''
    DT='        if (p)\n            p->Release();\n'
    Ds=[DT,'        Shared_0000000140614050* pOld = p;\n        if (pOld)\n            pOld->Release();\n']
    CALL='''    if (HasText_1407F0B30(tPath.pName))
        return Load(Whole_1407F0B30(tPath), nArg, true);
    return Ref_1407F0B30();
'''
    assert CALL in S
    Cs=[CALL,CALL.replace('        return Load(Whole_1407F0B30(tPath), nArg, true);\n','''    {
        Whole_1407F0B30 tWhole(tPath);
        return Load(tWhole, nArg, true);
    }
'''),CALL.replace('Load(','this->Load('),CALL.replace('return Load(Whole_1407F0B30(tPath)','return Load((const Ref_1407F0B30&)Whole_1407F0B30(tPath)'),
     CALL.replace('        return Load(Whole_1407F0B30(tPath), nArg, true);\n','''    {
        const Ref_1407F0B30& tWhole = Whole_1407F0B30(tPath);
        return Load(tWhole, nArg, true);
    }
''')]
    PR=[('bool bMake',''),('unsigned char bMake','')]
    for (ri,r),(di,d),(ci,c),st in itertools.product(enumerate(Rs),enumerate(Ds),enumerate(Cs),(0,1,2)):
        s=S.replace(R,r).replace(DT,d).replace(CALL,c).replace('// Something counted:',FR,1)
        if st==1: # static function form: loader first, out second
            s=s.replace('    Ref_1407F0B30 sub_00000001407F0B30(const Path_1407F0B30& tPath, int nArg);\n','')
            s=s.replace('Ref_1407F0B30 Loader_1407F0B30::sub_00000001407F0B30(const','void sub_00000001407F0B30(Loader_1407F0B30* pThis, Ref_1407F0B30* pOut, const')
            continue
        if st==2: s=s.replace('// iblis: std:c++17\n','').replace('return Load(','return Load(')
        yield '%d%d%d%d'%(ri,di,ci,st),s
