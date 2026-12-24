import sys; sys.path.insert(0,'/root/s/eq'); from fmt import *; import ovl,fc7
VAA='140F97430'
def src(first='second',w='unsigned int',op='&=',row='ref',kind='a'):
    b='''// Links the script functions that look things up in a spatial layer to their code.
// 0x0000000%s
bool sub_0000000%s()
{
    Binding_140FFEEA0 tBinding;
    const TextView_140FFEEA0 tScope("SpatialLayerType", 16);
'''%(VAA,VAA)
    if first=='true': b+='    bool bLinked = true;\n'
    P=[('1405ADFF0','140F96150','neighborCount_float3_float_SceneCtx'),('140845750','140F96370','neighborCount2_float3_float_float_SceneCtx'),('140845730','140F96B00','allocatePayload_pCtxS'),('1405ADFD0','140F970B0','insert_int_float3_pCtxS')]
    for n,(u,f,nm) in enumerate(P):
        b+='    tBinding.Set(@%s:@, @%s:@);\n'%(u,f); ca='Link(tScope, TextView_140FFEEA0("%s", %d), tBinding)'%(nm,len(nm))
        if n==0 and first=='second': b+='    const bool bFirst = %s;\n'%ca
        elif n==0 and first=='first': b+='    const bool bFirst = %s;\n    bool bLinked = bFirst;\n'%ca
        elif n==0 and first=='base': b+='    bool bLinked = %s;\n'%ca
        elif n==1 and first=='second': b+='    bool bLinked = %s;\n    bLinked &= bFirst;\n'%ca
        else: b+='    bLinked &= %s;\n'%ca
    def L(ind,u,f,fmt,args=''):
        s='tBinding.Set(@%s@, %s);\n{\n    Text_VA tText;\n    bLinked &= Link(tScope, TextView_140FFEEA0(*(const Text_VA*)sub_0000000140773C90((SharedRef_00000001405A5060*)&tText, "%s"%s)), tBinding);\n}\n'%(u,f,fmt,args)
        return ''.join(' '*ind+l+'\n' if l else '' for l in s.split('\n'))
    b+='    for (%s i = 0; i < 8; ++i)\n    {\n'%w
    if kind=='a': b+='''        const int nBase = i < 4 ? 0x1F : 0x19;
        const FormatInfo_140EE7300& tInfo = g_0000000141579390[VectorKind(nBase, i & 3) + 1];
'''
    if kind=='b': b+='''        const unsigned int nBase = i < 4 ? 0x1F : 0x19;
        const FormatInfo_140EE7300& tInfo = g_0000000141579390[VectorKind(nBase, i & 3) + 1];
'''
    if kind=='c': b+='''        const FormatInfo_140EE7300& tInfo = g_0000000141579390[VectorKind(i < 4 ? 0x1F : 0x19, i & 3) + 1];
'''
    if kind=='d': b+='''        const FormatInfo_140EE7300& tInfo = InfoOf(VectorKind(i < 4 ? 0x1F : 0x19, i & 3));
'''
    b+=L(8,'140F9E380:a','@140F96E50:@','appendPayloadSL_int_%s_int_pCtxS',', g_0000000141579090[g_00000001415792F0[tInfo.nKind + 1]].szName')
    for k,(u,t,fm) in enumerate([('140F9E380','1415E9960','closest%c%d_float3_float_int_SceneCtx'),('140F9E330','1415E99A0','closest%c%d_float3_float_int_int_int_int_SceneCtx'),('140F92E20','1415E9A60','closest2%c%d_float3_float_float_int_SceneCtx'),
      ('140F9E380','1415E9B60','sum%c%d_float3_float_int_SceneCtx'),('140F9E380','1415E9AE0','average%c%d_float3_float_int_SceneCtx'),('140F9E380','1415E9B20','min%c%d_float3_float_int_SceneCtx'),('140F9E380','1415E9AA0','max%c%d_float3_float_int_SceneCtx'),
      ('140F9E2F0','1415E99E0','sumKernel%c%d_float3_float_samplerCurve1_int_SceneCtx_pCtxI'),('140F9E2F0','1415E9A20','averageKernel%c%d_float3_float_samplerCurve1_int_SceneCtx_pCtxI')]):
        b+=L(8,'%s:%d'%(u,k),'g_0000000%s[i]'%t,fm,", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords")
    b+='    }\n'
    b+=L(4,'140F9E380:y','@140F967F0:@','sumDirectionalF3_float3_float_int_SceneCtx')+L(4,'140F9E2F0:z','@140F969C0:@','sumDirectionalKernelF3_float3_float_samplerCurve1_int_SceneCtx_pCtxI')
    b+='    return bLinked;\n}\n'
    h=fc7.h0().replace('140F433A0',VAA)+'''// One entry of the pixel format table, indexed by format + 1.
struct FormatInfo_140EE7300
{
    unsigned int nKind;                     // 0x00
    bool bFloat;                            // 0x04
    char pad05[0xB];
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern const FormatInfo_140EE7300 g_0000000141579390[];   // 0x0000000141579390
// A type of the scripts.
struct TypeInfo_140F97430
{
    const char* szName;                     // 0x00
    int aKind[4];                           // 0x08
};
extern const TypeInfo_140F97430 g_0000000141579090[];   // 0x0000000141579090
extern const int g_00000001415792F0[];   // 0x00000001415792F0  the script type of a kind, by kind + 1
extern const unsigned char g_0000000141579058[];   // 0x0000000141579058  the first kind of the vectors a kind belongs to, by kind + 1
'''+''.join('extern void* const g_0000000%s[8];   // 0x0000000%s\n'%(t,t) for t in('1415E9960','1415E99A0','1415E9A60','1415E9B60','1415E9AE0','1415E9B20','1415E9AA0','1415E99E0','1415E9A20'))+'''
// The kind with so many more components than the first of its vectors.
__forceinline unsigned int VectorKind(unsigned int nKind, unsigned int nMore)
{
    const unsigned int nFirst = g_0000000141579058[nKind + 1];
    return nFirst ? nFirst + nMore : nKind;
}
'''
    p,b=ovl.resolve(b)
    return (h+p+'\n'+b).replace('Text_VA','Text_'+VAA)
def gen():
    for f in('second','first','true','base'):
        for k in 'abc':
            for w in('unsigned int','int'): yield f+k+w,src(first=f,kind=k,w=w)
if __name__=='__main__':
    a=dict(x.split('=') for x in sys.argv[1:]); print(src(**a),end='')
