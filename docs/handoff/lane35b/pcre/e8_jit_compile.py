import re
exec(open('/tmp/jv3.py').read().replace('def V(','def V3_(')); open('/root/pcre/jv3.py','w').write(open('/tmp/jv3.py').read())
FR='sljit_s32 sub_0000000141264910(struct sljit_compiler *compiler, sljit_s32 src, sljit_sw srcw);   // 0x0000000141264910'
FE='sljit_s32 sub_00000001412647F0(struct sljit_compiler *compiler, sljit_s32 dst);   // 0x00000001412647F0'
def E(t):
    for l in re.findall(r'^extern [^\n]*(?:sse2_|compiler_initialized)[^\n]*$',t,re.M): t=t.replace(l,l.replace('extern ','static ',1))
    if 'static __forceinline sljit_s32 emit_fast_return(struct' in t:
        t=t.replace('static sljit_s32 emit_fast_return(struct','static __forceinline sljit_s32 emit_fast_return_inlined(struct',1).replace('static __forceinline sljit_s32 emit_fast_return(struct','static __forceinline sljit_s32 emit_fast_return_inlined(struct',1).replace('emit_fast_return(compiler, SLJIT_MEM1(SLJIT_SP), LOCALS0)','emit_fast_return_inlined(compiler, SLJIT_MEM1(SLJIT_SP), LOCALS0)').replace('emit_fast_return(compiler, RETURN_ADDR, 0)','sub_0000000141264910(compiler, RETURN_ADDR, 0)')
        k=t.index('static __forceinline sljit_s32 emit_fast_return_inlined'); t=t[:k]+FR+'\n'+t[k:]
    if 'static __forceinline sljit_s32 emit_fast_enter(struct' in t:
        t=t.replace('static sljit_s32 emit_fast_enter(struct','static __forceinline sljit_s32 emit_fast_enter_inlined(struct',1).replace('static __forceinline sljit_s32 emit_fast_enter(struct','static __forceinline sljit_s32 emit_fast_enter_inlined(struct',1).replace('emit_fast_enter(compiler, SLJIT_MEM1(SLJIT_SP), LOCALS0)','emit_fast_enter_inlined(compiler, SLJIT_MEM1(SLJIT_SP), LOCALS0)').replace('emit_fast_enter(compiler, RETURN_ADDR, 0)','sub_00000001412647F0(compiler, RETURN_ADDR)')
        k=t.index('static __forceinline sljit_s32 emit_fast_enter_inlined'); t=t[:k]+FE+'\n'+t[k:]
    t=V3_(t)[0][1]
    return t.replace('set_emit_enter','set_enter')
