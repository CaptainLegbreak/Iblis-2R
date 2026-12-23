import sys; sys.path.insert(0,'/root/s/eq'); from fmt import *; import ovl,fc7
VAA='14101B700'
def src(first='second',w='unsigned int',op='&=',row='ref',kind='a'):
    b='''// Links the script functions that look things up in a spatial layer to their code.
// 0x0000000%s
bool sub_0000000%s()
{
    Binding_141083170 tBinding;
    const TextView_141083170 tScope("SpatialLayerType", 16);
'''%(VAA,VAA)
    if first=='true': b+='    bool bLinked = true;\n'
    P=[('14061D950','14101A420','neighborCount_float3_float_SceneCtx'),('1408B6BD0','14101A640','neighborCount2_float3_float_float_SceneCtx'),('1408B6BB0','14101ADD0','allocatePayload_pCtxS'),('14061D930','14101B380','insert_int_float3_pCtxS')]
    for n,(u,f,nm) in enumerate(P):
        b+='    tBinding.Set(@%s:@, @%s:@);\n'%(u,f); ca='Link(tScope, TextView_141083170("%s", %d), tBinding)'%(nm,len(nm))
        if n==0 and first=='second': b+='    const bool bFirst = %s;\n'%ca
        elif n==0 and first=='first': b+='    const bool bFirst = %s;\n    bool bLinked = bFirst;\n'%ca
        elif n==0 and first=='base': b+='    bool bLinked = %s;\n'%ca
        elif n==1 and first=='second': b+='    bool bLinked = %s;\n    bLinked &= bFirst;\n'%ca
        else: b+='    bLinked &= %s;\n'%ca
    def L(ind,u,f,fmt,args=''):
        s='tBinding.Set(@%s@, %s);\n{\n    Text_VA tText;\n    bLinked &= Link(tScope, TextView_141083170(*(const Text_VA*)sub_00000001407E4DB0((SharedRef_0000000140614050*)&tText, "%s"%s)), tBinding);\n}\n'%(u,f,fmt,args)
        return ''.join(' '*ind+l+'\n' if l else '' for l in s.split('\n'))
    b+='    for (%s i = 0; i < 8; ++i)\n    {\n'%w
    if kind=='a': b+='''        const int nBase = i < 4 ? 0x1F : 0x19;
        const FormatInfo_140F6B630& tInfo = g_000000014165B130[VectorKind(nBase, i & 3) + 1];
'''
    if kind=='b': b+='''        const unsigned int nBase = i < 4 ? 0x1F : 0x19;
        const FormatInfo_140F6B630& tInfo = g_000000014165B130[VectorKind(nBase, i & 3) + 1];
'''
    if kind=='c': b+='''        const FormatInfo_140F6B630& tInfo = g_000000014165B130[VectorKind(i < 4 ? 0x1F : 0x19, i & 3) + 1];
'''
    if kind=='d': b+='''        const FormatInfo_140F6B630& tInfo = InfoOf(VectorKind(i < 4 ? 0x1F : 0x19, i & 3));
'''
    b+=L(8,'141022650:a','@14101B120:@','appendPayloadSL_int_%s_int_pCtxS',', g_000000014165AE30[g_000000014165B090[tInfo.nKind + 1]].szName')
    for k,(u,t,fm) in enumerate([('141022650','1416D1BB0','closest%c%d_float3_float_int_SceneCtx'),('141022600','1416D1B70','closest%c%d_float3_float_int_int_int_int_SceneCtx'),('1410170F0','1416D1CB0','closest2%c%d_float3_float_float_int_SceneCtx'),
      ('141022650','1416D1B30','sum%c%d_float3_float_int_SceneCtx'),('141022650','1416D1AF0','average%c%d_float3_float_int_SceneCtx'),('141022650','1416D1AB0','min%c%d_float3_float_int_SceneCtx'),('141022650','1416D1C70','max%c%d_float3_float_int_SceneCtx'),
      ('1410225C0','1416D1C30','sumKernel%c%d_float3_float_samplerCurve1_int_SceneCtx_pCtxI'),('1410225C0','1416D1BF0','averageKernel%c%d_float3_float_samplerCurve1_int_SceneCtx_pCtxI')]):
        b+=L(8,'%s:%d'%(u,k),'g_0000000%s[i]'%t,fm,", tInfo.bFloat ? 'F' : 'I', tInfo.nRowDwords")
    b+='    }\n'
    b+=L(4,'141022650:y','@14101AAC0:@','sumDirectionalF3_float3_float_int_SceneCtx')+L(4,'1410225C0:z','@14101AC90:@','sumDirectionalKernelF3_float3_float_samplerCurve1_int_SceneCtx_pCtxI')
    b+='    return bLinked;\n}\n'
    h=fc7.h0().replace('140FC7670',VAA)+'''// One entry of the pixel format table, indexed by format + 1.
struct FormatInfo_140F6B630
{
    unsigned int nKind;                     // 0x00
    bool bFloat;                            // 0x04
    char pad05[0xB];
    unsigned int nRowDwords;                // 0x10
    unsigned int nRank;                     // 0x14
    char pad18[8];
};
extern const FormatInfo_140F6B630 g_000000014165B130[];   // 0x000000014165B130
// A type of the scripts.
struct TypeInfo_14101B700
{
    const char* szName;                     // 0x00
    int aKind[4];                           // 0x08
};
extern const TypeInfo_14101B700 g_000000014165AE30[];   // 0x000000014165AE30
extern const int g_000000014165B090[];   // 0x000000014165B090  the script type of a kind, by kind + 1
extern const unsigned char g_000000014165ADF8[];   // 0x000000014165ADF8  the first kind of the vectors a kind belongs to, by kind + 1
'''+''.join('extern void* const g_0000000%s[8];   // 0x0000000%s\n'%(t,t) for t in('1416D1BB0','1416D1B70','1416D1CB0','1416D1B30','1416D1AF0','1416D1AB0','1416D1C70','1416D1C30','1416D1BF0'))+'''
// The kind with so many more components than the first of its vectors.
__forceinline unsigned int VectorKind(unsigned int nKind, unsigned int nMore)
{
    const unsigned int nFirst = g_000000014165ADF8[nKind + 1];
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
