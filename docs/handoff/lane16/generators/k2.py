import itertools,sys; sys.path.insert(0,'/root/s/tx'); import k1
def gen():
    V='140F88940'; S=dict(k1.g88())['00']
    i=S.index('// Changes the characters'); j=S.index('struct Named_'); FX=S[i:j]
    F=[FX,
     FX.replace('(Text_@& t)'.replace('@',V),'(Text_@* t)'.replace('@',V)).replace('t.p','t->p').replace('(&t)','(t)'),
     FX.replace('    if (HasText_140F88940(t.p))\n    {\n','    if (!HasText_140F88940(t.p))\n        return;\n    {\n'),
     FX.replace('    sub_00000001407F01C0(Write_140F88940(t.p));','    Shared_140F88940* p = t.p;\n        sub_00000001407F01C0(Write_140F88940(p));'),
     FX.replace('    sub_00000001407F01C0(Write_140F88940(t.p));','    char* p = Write_140F88940(t.p);\n        sub_00000001407F01C0(p);'),
     FX.replace('__forceinline void','__forceinline bool').replace('    }\n}','        return true;\n    }\n    return false;\n}')]
    HT=S[S.index('// Tells whether a shared'):S.index('// The characters of a text that is')]
    hs=[HT,HT.replace('return nHas != 0;','return nHas;'),HT.replace(k1.B1,k1.B2),HT.replace(k1.B1,k1.B2).replace('nHas != 0','nHas'),HT.replace('    int nHas = 0;\n','').replace('    if (pText && *pText)\n        nHas = 1;\n    return nHas != 0;','    return pText && *pText;'),
        HT.replace('int nHas = 0;','bool nHas = false;').replace('nHas = 1','nHas = true').replace('nHas != 0','nHas')]
    for (fi,f),(hi,h),m,r in itertools.product(enumerate(F),enumerate(hs),(0,1,2),(0,1)):
        s=S.replace(FX,f).replace(HT,h)
        if fi==1: s=s.replace('Fix_140F88940(pNamed','Fix_140F88940(&pNamed')
        if m==1: s=s.replace('    Text_140F88940 tA0;                     // 0xA0\n','    Text_140F88940 tA0;                     // 0xA0\n\n    bool sub_0000000140F88940();\n').replace('bool sub_0000000140F88940(Named_140F88940* pNamed)','bool Named_140F88940::sub_0000000140F88940()').replace('pNamed->','')
        if m==2: s=s.replace('    pNamed->nFlags &= ~8;','    pNamed->Clear(8);').replace('    unsigned char pad16[0x68 - 0x16];\n','    unsigned char pad16[0x68 - 0x16];\n    __forceinline void Clear(int n) { nFlags = (unsigned short)(nFlags & ~n); }\n')
        if r: s=s.replace('return true;\n}\n','return 1;\n}\n') if False else s.replace('unsigned short nFlags;','short nFlags;         ')
        yield '%d%d%d%d'%(fi,hi,m,r),s
