"""Functions that link several built-in script functions in a row (form of 0x141083170)."""
import sys,re; sys.path.insert(0,'/root/s/eq'); import bind
P=open('/home/claude/iblis-2r/queue/matched/141083170/candidate.cpp').read()
a=P.index('struct D2Args14061D930Strc;'); b=P.index('__forceinline bool Link('); c=P.index('// Gives the compiler of the scripts the code of two')
D={
'141013120':('0',[(None,'debug.info_bool_pCtxS','1408B6BA0','141013590'),(None,'debug.warning_bool_pCtxS','1408B6BA0','1410135C0'),(None,'debug.error_bool_pCtxS','1408B6BA0','1410135F0'),(None,'debug.assert_bool_pCtxS','1408B6BA0','141013620')]),
'140FD3F80':('0',[('samplerAudio','sample_float_int_SceneCtx','140FD5520','140FD52A0'),('samplerAudio','sample_float_int_SceneCtx_pCtxI','140FD54F0','140FD5300'),('samplerAudio','sample_float_float_int_int_SceneCtx','140FC6F10','140FD5360'),('samplerAudio','sample_float_float_int_int_SceneCtx_pCtxI','140FD54B0','140FD53B0')]),
'140FF02D0':('0',[('samplerVectorField','sample_float3_SceneCtx','14061D930','140FF0A80'),('samplerVectorField','sampleCurl_float3_SceneCtx',None,None),('samplerVectorField','sample_float3_SceneCtx_pCtxI','14061D950','140FF0A80'),('samplerVectorField','sampleCurl_float3_SceneCtx_pCtxI',None,None),('samplerVectorField','sample_float3_float_SceneCtx','14061D950','140FF0D10'),('samplerVectorField','sample_float3_float_SceneCtx_pCtxI','1408B6BD0','140FF0F90')]),
'141019480':('0',[(None,'rand_float_float_RandCtx','14061D930','141019D50'),(None,'rand_float2_float2_RandCtx','same','141019DD0'),(None,'rand_float3_float3_RandCtx','same','141019F60'),(None,'rand_float4_float4_RandCtx','same','141019FE0'),(None,'vrand_RandCtx','1408B6BA0','141018D80'),(None,'vrand_float_float_RandCtx','14061D930','1410184C0'),(None,'vrand_float_float_samplerCurve1_RandCtx','14061D950','141018490'),(None,'vrand_float_float_samplerCurve1_RandCtx_pCtxI','1408B6BD0','141017A30')]),
'140FEDA60':('0',[('samplerEventStream','generate_int2_float_float_float_float_pCtxS','140FEF7E0','140FEE450'),('samplerEventStream','buildPayloadElement_int3_int_pCtxS','140FD5520','140FEE720'),('samplerEventStream','duration_pCtxI','1408B6BB0','140FEE970')]),
}
def call(q,sc=None): 
    s,n,u,f=q
    v=lambda t:'TextView_141083170{ nullptr, 0 }' if t is None else 'TextView_141083170{ "%s", %d }'%(t,len(t))
    return 'Link(%s, %s, tDefinition.tBinding)'%(sc or v(s),v(n))
def make(va):
    _,L=D[va]; pr=''
    for q in L:
        for f in [z for z in q[2:] if z and z!='same']:
            x=bind.proto(f)+'\n'
            if x not in pr: pr+=x
    body='// Gives the compiler of the scripts the code of %d built-in functions. False when any could not be added.\n// 0x0000000%s\nbool sub_0000000%s()\n{\n    Definition_141083170 tDefinition;\n'%(len(L),va,va)
    sc=None
    if L[0][0] is not None and len({q[0] for q in L})==1:
        sc='tScope'; body+='    const TextView_141083170 tScope = { "%s", %d };\n'%(L[0][0],len(L[0][0]))
    last=None; one=len({q[2] for q in L})==1; body+='    bool bLinked = true;\n'
    for k,q in enumerate(L):
        if one and k or q[2]=='same':
            body+='    tDefinition.tBinding.SetFunction((void*)&sub_0000000%s);\n    bLinked &= '%q[3]+call(q,sc)+';\n'; continue
        if not q[2]: body+='    bLinked &= '+call(q,sc)+';\n'; continue
        body+='    tDefinition.tBinding.Set((void*)&sub_0000000%s, (void*)&sub_0000000%s);\n    '%(q[2],q[3])+'bLinked &= '+call(q,sc)+';\n'
    H=P[:a]
    if one or any(q[2]=='same' for q in L): H=H.replace('    __forceinline void Set(void* pNewUnpack','    __forceinline void SetFunction(void* pNewFunction)\n    {\n        pFunction = pNewFunction;\n        nIndex = g_0000000141D38140;\n    }\n    __forceinline void Set(void* pNewUnpack',1)
    return H+pr+'\n'+P[b:c]+body+'    return bLinked;\n}\n'
if __name__=='__main__':
    for va in sys.argv[1:]: open('/root/s/eq/b_%s.cpp'%va,'w').write(make(va))
