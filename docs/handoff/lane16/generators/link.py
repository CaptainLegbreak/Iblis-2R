"""Functions that link several built-in script functions in a row (form of 0x140FFEEA0)."""
import sys,re; sys.path.insert(0,'/root/s/eq'); import bind
P=open('/home/claude/iblis-2r/queue/matched/140FFEEA0/candidate.cpp').read()
a=P.index('struct D2Args1405ADFD0Strc;'); b=P.index('__forceinline bool Link('); c=P.index('// Gives the compiler of the scripts the code of two')
D={
'140F8EE50':('0',[(None,'debug.info_bool_pCtxS','140845720','140F8F2C0'),(None,'debug.warning_bool_pCtxS','140845720','140F8F2F0'),(None,'debug.error_bool_pCtxS','140845720','140F8F320'),(None,'debug.assert_bool_pCtxS','140845720','140F8F350')]),
'140F4FCB0':('0',[('samplerAudio','sample_float_int_SceneCtx','140F51250','140F50FD0'),('samplerAudio','sample_float_int_SceneCtx_pCtxI','140F51220','140F51030'),('samplerAudio','sample_float_float_int_int_SceneCtx','140F42C40','140F51090'),('samplerAudio','sample_float_float_int_int_SceneCtx_pCtxI','140F511E0','140F510E0')]),
'140F6C000':('0',[('samplerVectorField','sample_float3_SceneCtx','1405ADFD0','140F6C7B0'),('samplerVectorField','sampleCurl_float3_SceneCtx',None,None),('samplerVectorField','sample_float3_SceneCtx_pCtxI','1405ADFF0','140F6C7B0'),('samplerVectorField','sampleCurl_float3_SceneCtx_pCtxI',None,None),('samplerVectorField','sample_float3_float_SceneCtx','1405ADFF0','140F6CA40'),('samplerVectorField','sample_float3_float_SceneCtx_pCtxI','140845750','140F6CCC0')]),
'140F951B0':('0',[(None,'rand_float_float_RandCtx','1405ADFD0','140F95A80'),(None,'rand_float2_float2_RandCtx','same','140F95B00'),(None,'rand_float3_float3_RandCtx','same','140F95C90'),(None,'rand_float4_float4_RandCtx','same','140F95D10'),(None,'vrand_RandCtx','140845720','140F94AB0'),(None,'vrand_float_float_RandCtx','1405ADFD0','140F941F0'),(None,'vrand_float_float_samplerCurve1_RandCtx','1405ADFF0','140F941C0'),(None,'vrand_float_float_samplerCurve1_RandCtx_pCtxI','140845750','140F93760')]),
'140F69790':('0',[('samplerEventStream','generate_int2_float_float_float_float_pCtxS','140F6B510','140F6A180'),('samplerEventStream','buildPayloadElement_int3_int_pCtxS','140F51250','140F6A450'),('samplerEventStream','duration_pCtxI','140845730','140F6A6A0')]),
}
def call(q,sc=None): 
    s,n,u,f=q
    v=lambda t:'TextView_140FFEEA0{ nullptr, 0 }' if t is None else 'TextView_140FFEEA0{ "%s", %d }'%(t,len(t))
    return 'Link(%s, %s, tDefinition.tBinding)'%(sc or v(s),v(n))
def make(va):
    _,L=D[va]; pr=''
    for q in L:
        for f in [z for z in q[2:] if z and z!='same']:
            x=bind.proto(f)+'\n'
            if x not in pr: pr+=x
    body='// Gives the compiler of the scripts the code of %d built-in functions. False when any could not be added.\n// 0x0000000%s\nbool sub_0000000%s()\n{\n    Definition_140FFEEA0 tDefinition;\n'%(len(L),va,va)
    sc=None
    if L[0][0] is not None and len({q[0] for q in L})==1:
        sc='tScope'; body+='    const TextView_140FFEEA0 tScope = { "%s", %d };\n'%(L[0][0],len(L[0][0]))
    last=None; one=len({q[2] for q in L})==1; body+='    bool bLinked = true;\n'
    for k,q in enumerate(L):
        if one and k or q[2]=='same':
            body+='    tDefinition.tBinding.SetFunction((void*)&sub_0000000%s);\n    bLinked &= '%q[3]+call(q,sc)+';\n'; continue
        if not q[2]: body+='    bLinked &= '+call(q,sc)+';\n'; continue
        body+='    tDefinition.tBinding.Set((void*)&sub_0000000%s, (void*)&sub_0000000%s);\n    '%(q[2],q[3])+'bLinked &= '+call(q,sc)+';\n'
    H=P[:a]
    if one or any(q[2]=='same' for q in L): H=H.replace('    __forceinline void Set(void* pNewUnpack','    __forceinline void SetFunction(void* pNewFunction)\n    {\n        pFunction = pNewFunction;\n        nIndex = g_0000000141C48F60;\n    }\n    __forceinline void Set(void* pNewUnpack',1)
    return H+pr+'\n'+P[b:c]+body+'    return bLinked;\n}\n'
if __name__=='__main__':
    for va in sys.argv[1:]: open('/root/s/eq/b_%s.cpp'%va,'w').write(make(va))
