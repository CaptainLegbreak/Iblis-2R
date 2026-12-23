import itertools,sys,re; sys.path.insert(0,'/root/s/tx'); import i7
def fb():
    S=dict(i7.fb())['010a']
    i=S.index('bool sub_0000000140FB57F0(Owner_140FB57F0* pOwner)'); H=S[:i]; B=S[i:]
    A0='    pOwner->tLoaded = Temp_140FB57F0().Move();\n'
    assert A0 in B
    L1='            Loader_140FB57F0* pLoader = *pOwner->pContext->Loaders();\n'
    LD='''            if (pLoader->Has(pOwner->tName, 0))
                pOwner->tLoaded = pLoader->Load(pOwner->tName, 0);
'''
    assert L1 in B and LD in B
    As=[A0,A0.replace('    pOwner','    Ref_140FB57F0& tLoaded = pOwner->tLoaded;\n    pOwner'),'    {\n        Temp_140FB57F0 tEmpty;\n        pOwner->tLoaded = tEmpty.Move();\n    }\n','    Clear_140FB57F0(pOwner->tLoaded);\n']
    LDs=[LD,LD.replace('pOwner->tLoaded = pLoader->Load(pOwner->tName, 0);','{\n                    Ref_140FB57F0 tNew = pLoader->Load(pOwner->tName, 0);\n                    pOwner->tLoaded = (Ref_140FB57F0&&)tNew;\n                }')]
    Ls=[(L1,'pLoader'),(L1.replace('* pLoader = *','*& pLoader = *'),'pLoader'),(L1.replace('*pOwner->pContext->Loaders()','pOwner->Loader()'),'pLoader')]
    END=['    return true;\n']
    IF=[('    if (pOwner->nKind == 1)\n','n'),('    if (pOwner->nKind == 1)\n','s')]
    for (ai,a),(di,d),(li,(l,_)),m,sw in itertools.product(enumerate(As),enumerate(LDs),enumerate(Ls),(0,1),(0,1)):
        b=B.replace(A0,a).replace(LD,d).replace(L1,l)
        h=H.replace('    Ref_140FB57F0 tLoaded;                  // 0x178\n','    Ref_140FB57F0 tLoaded;                  // 0x178\n\n    __forceinline Loader_140FB57F0* Loader() const { return *pContext->Loaders(); }\n@ME@')
        h=h.replace('// Fetches the text again','''__forceinline void Clear_140FB57F0(Ref_140FB57F0& t) { t = Temp_140FB57F0().Move(); }

// Fetches the text again''')
        if ai==1: b=b.replace('pOwner->tLoaded','tLoaded').replace('tLoaded = pOwner->tLoaded','tLoaded = pOwner->tLoaded').replace('Ref_140FB57F0& tLoaded = tLoaded','Ref_140FB57F0& tLoaded = pOwner->tLoaded')
        if m:
            h=h.replace('@ME@','    bool sub_0000000140FB57F0();\n'); b=b.replace('bool sub_0000000140FB57F0(Owner_140FB57F0* pOwner)','bool Owner_140FB57F0::sub_0000000140FB57F0()').replace('pOwner->','this->').replace('(pOwner)','(this)')
        else: h=h.replace('@ME@','')
        if sw:
            t=b
            k=t.index('nKind == 1'); 
            b=t.replace('nKind == 1','nKind != 1')
            x=b.index('    {\n',b.index('nKind != 1')); y=b.index('    else\n'); z=b.index('    }\n',y)+6
            one=b[x:y]; two=b[y+len('    else\n'):z]
            b=b[:x]+two+'    else\n'+one+b[z:]
        yield '%d%d%d%d%d'%(ai,di,li,m,sw),h+b
def e3():
    d=dict(i7.e3())
    for k in('010','012'):
        S=d[k]; yield k,S
        M='''__forceinline Ref_1407E32A0 Make_1407E32A0(const char* szText)
{
    Raw_1407E32A0 tRaw;
    return Ref_1407E32A0((Ref_1407E32A0&&)*sub_00000001407E4900(reinterpret_cast<Ref_1407E32A0*>(&tRaw), szText));
}
'''
        assert M in S
        Ms=['''__forceinline Ref_1407E32A0 Make_1407E32A0(const char* szText)
{
    Raw_1407E32A0 tRaw;
    Ref_1407E32A0 tMade((Ref_1407E32A0&&)*sub_00000001407E4900(reinterpret_cast<Ref_1407E32A0*>(&tRaw), szText));
    return tMade;
}
''','''__forceinline Raw_1407E32A0 Raw0_1407E32A0(const char* szText)
{
    Raw_1407E32A0 tRaw;
    sub_00000001407E4900(reinterpret_cast<Ref_1407E32A0*>(&tRaw), szText);
    return tRaw;
}
'''+M,M.replace('return Ref_1407E32A0(','Ref_1407E32A0 tMade(').replace('szText));','szText));\n    return (Ref_1407E32A0&&)tMade;')]
        for mi,m in enumerate(Ms): yield k+'m%d'%mi,S.replace(M,m)
        yield k+'v',S.replace(M,M.replace('return Ref','Ref_1407E32A0 tNone;\n    return Ref'))
        yield k+'w',S.replace('    Text_1407E32A0 tWhole(Make_1407E32A0("_pksi_"), *this);','    Ref_1407E32A0 tFirst = Make_1407E32A0("_pksi_");\n    Text_1407E32A0 tWhole(tFirst, *this);')
        yield k+'x',S.replace('__forceinline Text_1407E32A0(const Ref_1407E32A0& a,','__forceinline Text_1407E32A0(Ref_1407E32A0 a,')
        yield k+'y',S.replace('__forceinline Text_1407E32A0(const Ref_1407E32A0& a,','__forceinline Text_1407E32A0(Ref_1407E32A0 a,').replace(M,Ms[0])
