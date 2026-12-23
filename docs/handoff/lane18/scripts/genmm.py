import sys
def gen(va,n,op,tail,shape=0):
    N={'min':'the smaller','max':'the larger'}[op]; F={'min':'Min','max':'Max'}[op]
    body=''.join(f"        pDest[{i}] = {F}(pA[{i}], pB[{i}]);\n" for i in range(n)) if not shape else f"        for (int i = 0; i < {n}; ++i)\n            pDest[i] = {F}(pA[i], pB[i]);\n"
    return f'''#include <emmintrin.h>

// The packed form, over nCount floats: nStepB is -1 when pB is an array and 0 when it is one value, bUniform says that
// all of that value's components are the same.
void sub_{tail:016X}(float* pDest, const float* pA, const float* pB, unsigned int nCount, int nStepB, bool bUniform);   // 0x{tail:016X}

static __forceinline float {F}(float a, float b)
{{
    return _mm_cvtss_f32(_mm_{op}_ss(_mm_set_ss(a), _mm_set_ss(b)));
}}

// Writes {N} of each component of two streams of {n}-float vectors, each with its own byte stride; pB's may be 0 for one
// value. Packed streams go to the packed form.
// 0x{va:016X}
void sub_{va:016X}(float* pDest, unsigned int nDestStride, const float* pA, unsigned int nStrideA, const float* pB,
                          unsigned int nStrideB, unsigned int nCount)
{{
    if (nStrideA == sizeof(float) * {n} && (nStrideB == 0 || nStrideB == sizeof(float) * {n}))
    {{
        const int nStep = nStrideB ? -1 : 0;
        bool bUniform = nStrideB == 0;
        if (nStrideB == 0)
            for (int i = 1; i < {n}; ++i)
                if (((const int*)pB)[0] != ((const int*)pB)[i])
                    bUniform = false;
        sub_{tail:016X}(pDest, pA, pB, nCount * {n}, nStep, bUniform);
        return;
    }}
    const float* pEnd = (const float*)((const char*)pDest + nDestStride * nCount);
    while (pDest < pEnd)
    {{
{body}        pDest = (float*)((char*)pDest + nDestStride);
        pA = (const float*)((const char*)pA + nStrideA);
        pB = (const float*)((const char*)pB + nStrideB);
    }}
}}
'''
if __name__=='__main__':
    import os
    for va,n,op,t in((0x140EB9DA0,2,'min',0x140ED1A30),(0x140EB9E70,2,'max',0x140ED1BA0),(0x140EB9F40,3,'min',0x140ED1A30),(0x140EBA040,3,'max',0x140ED1BA0)):
        d=f'/home/claude/iblis-2r/work/{va:X}'; os.makedirs(d,exist_ok=True)
        for sh in(0,1): open(f'{d}/g{sh}.cpp','w').write(gen(va,n,op,t,sh))
