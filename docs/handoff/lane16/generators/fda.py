import sys,itertools,re; sys.path.insert(0,'/root/s/eq'); import fdg,bind
S=fdg.B
i=S.index('// How a value type of the effects'); j=S.index('__forceinline bool Link('); k=S.index('__forceinline TextView_140FFEEA0 GetScope')
DECL='''// One entry of the value type table, indexed by type + 1.
struct FormatInfo_140EE7300;
extern const FormatInfo_140EE7300 g_0000000141579390[];   // 0x0000000141579390
struct TypeInfo_140F56A10
{
    int nBase;                              // 0x00
    char pad04[0xC];
    unsigned int nNumbers;                  // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern TextView_140FFEEA0 g_0000000141C379C0[4];   // 0x0000000141C379C0
'''
PAIR=[('416D1860','1405ADFD0','sample_float_pCtxI',18,'416D1038','140845730','sample_float',12),
('416D1880','1405ADFD0','derive_float_pCtxI',18,'416D1820','140845730','derive_float',12),
('416D1840','1405ADFF0','integrate_float_float_pCtxI',27,'416D18C0','1405ADFD0','integrate_float_float',21),
('416CF2D8','1405ADFD0','sampleCDF_float_pCtxI',21,'416CF118','140845730','sampleCDF_float',15)]
P=S[:i]
if '140845730(' not in P: P+=bind.proto('140845730')+'\n'
for p in PAIR:
    for t in (p[0],p[4]): 
        d='extern void* const g_00000001%s[%d];   // 0x00000001%s\n'%(t,4,t)
        if d not in DECL: DECL+=d
H='tBinding.Set((void*)&sub_0000000%s, g_00000001%s[nCurve]);'
def V(t,n): return 'TextView_140FFEEA0("%s", %d)'%(t,n)
def link(p,form,ind):
    ix=lambda t:'nCurve'
    a=H%(p[1],p[0]); b=H%(p[5],p[4]); nm='bIndexed ? %s : %s'%(V(p[2],p[3]),V(p[6],p[7]))
    if form=='if': o='if (bIndexed)\n    %s\nelse\n    %s\nbLinked &= Link(tScope, %s, tBinding);'%(a,b,nm)
    elif form=='tern': o='tBinding.Set(bIndexed ? (void*)&sub_0000000%s : (void*)&sub_0000000%s, bIndexed ? g_00000001%s[nCurve] : g_00000001%s[nCurve]);\nbLinked &= Link(tScope, %s, tBinding);'%(p[1],p[5],p[0],p[4],nm)
    elif form=='bt':
        c=lambda u,t:'Binding_140FFEEA0{ (void*)&sub_0000000%s, g_00000001%s[nCurve], g_0000000141C48F60 }'%(u,t)
        o='bLinked &= Link(tScope, %s, bIndexed ? %s : %s);'%(nm,c(p[1],p[0]),c(p[5],p[4]))
    elif form=='bv':
        o='tBinding = bIndexed ? Bind((void*)&sub_0000000%s, g_00000001%s[nCurve]) : Bind((void*)&sub_0000000%s, g_00000001%s[nCurve]);\nbLinked &= Link(tScope, %s, tBinding);'%(p[1],p[0],p[5],p[4],nm)
    return ''.join(' '*ind+l+'\n' for l in o.split('\n'))
def src(form,ft,fl,zz):
    b='''// Gives the compiler of the scripts the code of the functions that read a curve of one to four numbers. False when any could not be added.
// 0x0000000140F56A10
bool sub_0000000140F56A10()
{
    bool bLinked = true;
    for (unsigned int nCurve = 0; nCurve < 4; ++nCurve)
    {
        const TypeInfo_140F56A10* pTypes = (const TypeInfo_140F56A10*)g_0000000141579390;
        const TextView_140FFEEA0 tScope = g_0000000141C379C0[pTypes[pTypes[nCurve + 0x1F + 1].nBase + 1].nNumbers - 1];
        for (unsigned int nWay = 0; nWay < 2; ++nWay)
        {
            const bool bIndexed = (nWay & 1) != 0;
            Binding_140FFEEA0 tBinding;
'''
    for p in PAIR[:3]: b+=link(p,form,12)
    b+='            if (nCurve == 0)\n            {\n'+link(PAIR[3],form,16)+'            }\n        }\n    }\n    return bLinked;\n}\n'
    return P+DECL+S[j:k]+('__forceinline Binding_140FFEEA0 Bind(void* pUnpack, void* pFunction)\n{\n    Binding_140FFEEA0 tBinding;\n    tBinding.Set(pUnpack, pFunction);\n    return tBinding;\n}\n' if form=='bv' else '')+b
def gen():
  for form in ('if','tern','bt','bv'):
    x=src(form,0,0,0)
    yield form,x
