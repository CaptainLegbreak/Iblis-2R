import sys,itertools; sys.path.insert(0,'/root/s/eq'); import link,bind
P=link.P
P=P.replace('    unsigned int nLength;                   // 0x08\n};','    unsigned int nLength;                   // 0x08\n\n    __forceinline TextView_141083170() : pText(nullptr), nLength(0) {}\n    __forceinline TextView_141083170(const char* p, unsigned int n) : pText(p), nLength(n) {}\n};',1)
assert 'pText(p)' in P
a=P.index('struct D2Args14061D930Strc;'); b=P.index('__forceinline bool Link('); c=P.index('// Gives the compiler of the scripts the code of two')
DECL='''// How a value type of the effects is stored and shown; only the first member is used here.
struct Type_140FDFA50
{
    int nType;                              // 0x00
    char aPad04[0x1C];
};
extern const Type_140FDFA50 g_000000014165B530[4];   // 0x000000014165B530
extern void* const g_00000001416D18A0[4];   // 0x00000001416D18A0
extern void* const g_00000001416D1800[4];   // 0x00000001416D1800
'''
SW='''__forceinline TextView_141083170 GetScope(int nType)
{
    switch (nType)
    {
    case 0x1F: return TextView_141083170("samplerDoubleCurve1", 19);
    case 0x20: return TextView_141083170("samplerDoubleCurve2", 19);
    case 0x21: return TextView_141083170("samplerDoubleCurve3", 19);
    case 0x22: return TextView_141083170("samplerDoubleCurve4", 19);
    }
    return TextView_141083170();
}

'''
def T(s): return 'TextView_141083170("%s", %d)'%(s,len(s))
NM={'cond':lambda x,y:'nWay ? %s : %s'%(T(x),T(y)),'condb':lambda x,y:'nWay != 0 ? %s : %s'%(T(x),T(y))}
def gen():
  for (n,nf),ty,fty,idx in itertools.product(NM.items(),('unsigned int',),('unsigned long long','unsigned int','int'),('set','inl')):
    pr=bind.proto('14061D930')+'\n'+bind.proto('14061D950')+'\n'
    def one(tab,u,x,y): 
        return '            tDefinition.tBinding.Set((void*)&sub_0000000%s, g_00000001%s[nCurve]);\n            bLinked &= Link(tScope, %s, tDefinition.tBinding);\n'%(u,tab,nf(x,y))
    s=P[:a]+pr+DECL+'\n'+P[b:c]+SW+'// Gives the compiler of the scripts the code of the functions that read a double curve of one to four numbers. False when any could not be\n// added.\n// 0x0000000140FDFA50\nbool sub_0000000140FDFA50()\n{\n    Definition_141083170 tDefinition;\n    bool bLinked = true;\n    for (%s nCurve = 0; nCurve < 4; ++nCurve)\n    {\n        const TextView_141083170 tScope = GetScope(g_000000014165B530[nCurve].nType);\n        for (%s nWay = 0; nWay < 2; ++nWay)\n        {\n'%(fty,ty)
    s+=one('416D18A0','14061D930','sample_float_pCtxI','sample_float_pCtxN')+one('416D1800','14061D950','sample_float_float_pCtxI','sample_float_float_pCtxN')+'        }\n    }\n    return bLinked;\n}\n'
    if idx=='inl': s=s.replace('const TextView_141083170 tScope = GetScope(','const Type_140FDFA50& tType = g_000000014165B530[nCurve];\n        const TextView_141083170 tScope = GetScope(').replace('GetScope(g_000000014165B530[nCurve].nType)','GetScope(tType.nType)')
    yield ' '.join((n,ty,fty,idx)),s
