import itertools,sys; sys.path.insert(0,'/root/s/tx'); import i1
S=dict(i1.gen())['17objt']; V='14077FA10'
def gen():
    R='''        if (nRefs-- == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
'''
    assert R in S
    Rs=[R,R.replace('nRefs-- == 1','nRefs.fetch_sub(1) == 1'),R.replace('nRefs-- == 1','--nRefs == 0'),
        '        if (nRefs-- == 1)\n        {\n            Destroy(0);\n            Free_14077FA10(this);\n        }\n']
    FR='''__forceinline void Free_14077FA10(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

// Something counted:'''
    DT='        if (p)\n            p->Release();\n'
    Ds=[DT,'        Shared_00000001405A5060* pOld = p;\n        if (pOld)\n            pOld->Release();\n']
    CALL='''    if (HasText_14077FA10(tPath.pName))
        return Load(Whole_14077FA10(tPath), nArg, true);
    return Ref_14077FA10();
'''
    assert CALL in S
    Cs=[CALL,CALL.replace('        return Load(Whole_14077FA10(tPath), nArg, true);\n','''    {
        Whole_14077FA10 tWhole(tPath);
        return Load(tWhole, nArg, true);
    }
'''),CALL.replace('Load(','this->Load('),CALL.replace('return Load(Whole_14077FA10(tPath)','return Load((const Ref_14077FA10&)Whole_14077FA10(tPath)'),
     CALL.replace('        return Load(Whole_14077FA10(tPath), nArg, true);\n','''    {
        const Ref_14077FA10& tWhole = Whole_14077FA10(tPath);
        return Load(tWhole, nArg, true);
    }
''')]
    PR=[('bool bMake',''),('unsigned char bMake','')]
    for (ri,r),(di,d),(ci,c),st in itertools.product(enumerate(Rs),enumerate(Ds),enumerate(Cs),(0,1,2)):
        s=S.replace(R,r).replace(DT,d).replace(CALL,c).replace('// Something counted:',FR,1)
        if st==1: # static function form: loader first, out second
            s=s.replace('    Ref_14077FA10 sub_000000014077FA10(const Path_14077FA10& tPath, int nArg);\n','')
            s=s.replace('Ref_14077FA10 Loader_14077FA10::sub_000000014077FA10(const','void sub_000000014077FA10(Loader_14077FA10* pThis, Ref_14077FA10* pOut, const')
            continue
        if st==2: s=s.replace('// iblis: std:c++17\n','').replace('return Load(','return Load(')
        yield '%d%d%d%d'%(ri,di,ci,st),s
