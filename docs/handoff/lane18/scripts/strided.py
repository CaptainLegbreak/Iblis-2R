"""strided.py: loop and wrapper variants round one per-value expression. gen(va,n,pk,head,call) yields (name, source); call has %s for the address read"""
import itertools
def one(va,n,pk,head,call,wrap,wct,ct,ret,ed,loop,adv,cname='Strided',st='ss'):
    S="        pSrc = (const float*)((const char*)pSrc + nSrcStride);\n"; D="        pDst = (float*)((char*)pDst + nDstStride);\n"
    e="nCount * nDstStride" if ed else "nDstStride * nCount"
    store=lambda d,s: (f"_mm_store_ss({d}, {call%s});" if st=='ss' else f"*{d} = {call%s};")
    if '|' in call and loop not in 'cde': ld,f=call.split('|'); call=f.replace('(x)','('+ld+')')
    if n==1 and loop=='u': B="        "+store('pDst','pSrc')+"\n"
    elif loop=='u': B=''.join(f"        {store(f'pDst + {k}',f'pSrc + {k}')}\n" for k in range(n))
    elif loop=='i': B=f"        for (unsigned int i = 0; i < {n}; ++i)\n            {store('(pDst + i)','(pSrc + i)')}\n"
    elif loop=='j': B=f"        for (int i = 0; i < {n}; ++i)\n            {store('(pDst + i)','(pSrc + i)')}\n"
    elif loop in('o','p','q','c','d','e'):
        in1="            ++pIn;\n"; 
        B=f"        float* pOut = pDst;\n        const float* pIn = pSrc;\n        for (unsigned long long nOffset = 0; nOffset < sizeof(float) * {n}; nOffset += sizeof(float))\n        {{\n"
        if loop in 'cde':
            ld,f=call.split('|')   # "_mm_load1_ps(%s)|Exp2(x)"
            f2=f"            x = {f};\n"
            B+=f"            __m128 x = {ld%'pIn'};\n"+(in1+f2 if loop=='c' else f2+in1 if loop=='d' else f2)+"            _mm_store_ss(pOut, x);\n"+(in1 if loop=='e' else '')+"            ++pOut;\n        }\n"
        elif loop=='o': B+=f"            {store('pOut','pIn')}\n            ++pIn;\n            ++pOut;\n        }}\n"
        else:
            a,b=call.split('(LOAD)') if '(LOAD)' in call else (None,None)
            B+=f"            {store('pOut++','pIn++')}\n        }}\n"
    B+=D+S if adv else S+D
    mul='' if n==1 else f' * {n}'
    core=f"    const float* pEnd = (const float*)((const char*)pDst + {e});\n    while (pDst < pEnd)\n    {{\n{B}    }}\n"
    pc=f"sub_0000000{pk}(pDst, pSrc, nCount{mul});"
    a="float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, "
    if wrap:
        t=head+f"static __forceinline void {cname}({a}{wct} nCount)\n{{\n{core}}}\n\n"; inner=f"    {cname}(pDst, nDstStride, pSrc, nSrcStride, nCount);\n"
    else: t=head; inner=core
    if ret==0: b=f"    if (nDstStride == sizeof(float){mul})\n    {{\n        {pc}\n        return;\n    }}\n{inner}"
    elif ret==1: b=f"    if (nDstStride == sizeof(float){mul})\n        {pc}\n    else\n"+(f"    {inner}" if wrap else "    {\n"+''.join('    '+x+'\n' for x in inner.splitlines())+"    }\n")
    else: b=f"    if (nDstStride != sizeof(float){mul})\n"+(f"    {inner}" if wrap else "    {\n"+''.join('    '+x+'\n' for x in inner.splitlines())+"    }\n")+f"    else\n        {pc}\n"
    return t+f"@DOC@// 0x0000000{va}\nvoid sub_0000000{va}({a}{ct} nCount)\n{{\n{b}}}\n"
U,Q='unsigned int','unsigned long long'
def gen(va,n,pk,head,call,loops='uijop',st='ss'):
    for wrap,wct,ct,ret,ed,loop,adv in itertools.product((0,1),(U,Q),(U,Q),(0,1,2),(0,1),loops,(0,1)):
        if not wrap and wct==Q: continue
        if n==1 and loop not in 'uo': continue
        yield f"{wrap}{int(wct==Q)}{int(ct==Q)}{ret}{ed}{loop}{adv}",one(va,n,pk,head,call,wrap,wct,ct,ret,ed,loop,adv,st=st)
