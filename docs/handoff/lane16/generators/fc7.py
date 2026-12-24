import sys; sys.path.insert(0,'/root/s/eq'); from fmt import *; import ovl,auto,fe2h,fe2i,fe2j
VAA='140F433A0'
D,B,A6,B6,C3='1405ADFD0','140845730','140845720','140845750','140F4F9E0'
def h0():
    fmt_v=fe2h.V['ifenp']; h=head(VAA,fmt_v)
    h=h.replace(fe2j.OD.replace('_1407E6860','_'+VAA),fe2j.F('const char*','Data','nullptr',3)).replace(fe2j.OL,fe2j.F('unsigned int','Length','0',0))
    return h.replace(fe2i.D['i'].replace('NEAR','nLength >= 0'),fe2i.D['n'].replace('NEAR','nLength >= 0'))
TAILS=[(D,'140F4A610',B,'140F4A690','samplePCoords_RandCtx','a','a'),(D,'140F4C0F0',B,'140F4C160','sampleSurfacePCoordsFromUV_float2','t','t'),(D,'140F4BBD0',B,'140F4BC40','sampleDistanceField_float3','t','t'),
(D,'140F4BCA0',B,'140F4BD10','contains_float3','t','t'),(C3,'140F4BD70',B6,'140F4BE50','intersect_float3_float3_float_bool','x','x'),(C3,'140F4BF30',B6,'140F4C010','intersectPCoords_float3_float3_float_bool','y','y'),
(D,'140F4C1C0',B,'140F4C230','project_float3','t','t'),(D,'140F4C290',B,'140F4C300','projectPCoords_float3','t','t')]
def src(first='second',setf=1,tail='tern',bind='one',w='unsigned int'):
    L=[l for l in auto.links(0x140F433A0) if int(l['at'],16)<0x140FC879D]
    b='''// Links the script functions of a shape, and those of a sampler of shapes for one particle and for many, to their code.
// 0x0000000%s
bool sub_0000000%s()
{
    Binding_140FFEEA0 tBinding;
'''%(VAA,VAA)
    if first=='true': b+='    bool bLinked = true;\n'
    for n,l in enumerate(L):
        r=lambda k:'@%X:%X@'%(int(l[k][0],16),l[k][1])
        if l['newu'] or not setf: b+='    tBinding.Set(%s, %s);\n'%(r('unpack'),r('fn'))
        else: b+='    tBinding.SetFunction(%s);\n'%r('fn')
        ca='Link(TextView_140FFEEA0(), TextView_140FFEEA0("%s", %d), tBinding)'%(l['name'],len(l['name']))
        if n==0 and first=='second': b+='    const bool bFirst = %s;\n'%ca
        elif n==0 and first=='first': b+='    const bool bFirst = %s;\n    bool bLinked = bFirst;\n'%ca
        elif n==0 and first=='base': b+='    bool bLinked = %s;\n'%ca
        elif n==1 and first=='second': b+='    bool bLinked = %s;\n    bLinked &= bFirst;\n'%ca
        else: b+='    bLinked &= %s;\n'%ca
    b+='    const TextView_140FFEEA0 tScope("samplerShape", 12);\n    for (%s nWay = 0; nWay < 2; ++nWay)\n    {\n        const char* szEnd = nWay ? "_pCtxI" : g_0000000141568C30;\n'%w
    if bind=='two': b+='        Binding_140FFEEA0 tBinding;\n'
    R='g_00000001416D1080'
    b+='        for (unsigned int i = 0; i < 26; ++i)\n        {\n'
    b+=link(12,D+':r',R+'[i].pIndexed',B+':r',R+'[i].pPlain','%s_RandCtx%s',R+'[i].tName.pText')
    b+=link(12,D+':i',R+'[i].pInt3Indexed',B+':i',R+'[i].pInt3Plain','%s_%s%s',R+'[i].tName.pText','"int3", ')
    b+='        }\n'
    R='g_00000001416D1560'
    b+='        for (unsigned int i = 0; i < 21; ++i)\n        {\n'
    b+=link(12,B+':s',R+'[i].pIndexed',A6+':s',R+'[i].pPlain','%s%s',R+'[i].tName.pText')
    b+='        }\n'
    for u1,f1,u2,f2,nm,t1,t2 in TAILS:
        b+='        if (nWay)\n            tBinding.Set(@%s:%s@, @%s:@);\n        else\n            tBinding.Set(@%s:%s@, @%s:@);\n'%(u1,t1,f1,u2,t2,f2)
        v1='TextView_140FFEEA0("%s_pCtxI", %d)'%(nm,len(nm)+6); v2='TextView_140FFEEA0("%s", %d)'%(nm,len(nm))
        if tail=='tern': b+='        bLinked &= Link(tScope, nWay ? %s : %s, tBinding);\n'%(v1,v2)
    b+='    }\n    return bLinked;\n}\n'
    h=h0()+'''// What a function of the scripts is called, and its code with and without the index of the particle.
struct Row_140F433A0
{
    TextView_140FFEEA0 tName;               // 0x00
    void* pInt3Indexed;                     // 0x10
    void* pInt3Plain;                       // 0x18
    void* pIndexed;                         // 0x20
    void* pPlain;                           // 0x28
};
struct ShortRow_140F433A0
{
    TextView_140FFEEA0 tName;               // 0x00
    void* pIndexed;                         // 0x10
    void* pPlain;                           // 0x18
};
extern const Row_140F433A0 g_00000001416D1080[26];   // 0x00000001416D1080
extern const ShortRow_140F433A0 g_00000001416D1560[21];   // 0x00000001416D1560
'''
    if setf: h=h.replace('    __forceinline void Set(void* pNewUnpack','    __forceinline void SetFunction(void* pNewFunction)\n    {\n        pFunction = pNewFunction;\n        nIndex = g_0000000141C48F60;\n    }\n    __forceinline void Set(void* pNewUnpack',1)
    p,b=ovl.resolve(b)
    return (h+p+'\n'+b).replace('Text_VA','Text_'+VAA)
def gen():
    for f in('second','first','true','base'):
        for bi in('one','two'): yield f+bi,src(first=f,bind=bi)
if __name__=='__main__':
    a=dict(x.split('=') for x in sys.argv[1:]); print(src(**a),end='')
