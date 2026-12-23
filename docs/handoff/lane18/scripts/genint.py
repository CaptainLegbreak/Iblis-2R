import sys,os,itertools
def src(va,n,op,cond='c',st='u',ordr='ABD',T=None):
    F={'min':'Min','max':'Max'}[op]; T=T or {'min':0x140ED1D10,'max':0x140ED1ED0}[op]
    C={'c':f"(nStrideB == sizeof(int) * {n} || nStrideB == 0)",'d':f"(nStrideB == 0 || nStrideB == sizeof(int) * {n})"}[cond]
    G={'min':"Load(b), Load(a)",'max':"Load(a), Load(b)"}[op]
    A={'D':"        pDest = (int*)((char*)pDest + nDestStride);\n",'A':"        pA = (const int*)((const char*)pA + nStrideA);\n",'B':"        pB = (const int*)((const char*)pB + nStrideB);\n"}
    N={'u':"        const unsigned int nStep = nStrideB ? 0xFFFFFFFF : 0;\n",'s':"        const int nStep = nStrideB ? -1 : 0;\n"}[st]
    body=''.join(f"        pDest[{i}] = {F}(pA[{i}], pB[{i}]);\n" for i in range(n))
    return f'''#include <emmintrin.h>

// The packed form, over nCount integers: nStepB is all ones when pB is an array and 0 when it is one value, bUniform says
// that all of that value's components are the same.
void sub_{T:016X}(int* pDest, const int* pA, const int* pB, unsigned int nCount, unsigned int nStepB, bool bUniform);   // 0x{T:016X}

static __forceinline __m128i Load(int n)
{{
    return _mm_cvtsi32_si128(n);
}}

static __forceinline __m128i Select(__m128i vMask, __m128i vTrue, __m128i vFalse)
{{
    return _mm_or_si128(_mm_and_si128(vTrue, vMask), _mm_andnot_si128(vMask, vFalse));
}}

static __forceinline int {F}(int a, int b)
{{
    return _mm_cvtsi128_si32(Select(_mm_cmpgt_epi32({G}), Load(a), Load(b)));
}}

// Writes the {'smaller' if op=='min' else 'larger'} of each component of two streams of {n}-integer vectors, each with its own byte stride; pB's may be 0
// for one value. Packed streams go to the packed form.
// 0x{va:016X}
void sub_{va:016X}(int* pDest, unsigned int nDestStride, const int* pA, unsigned int nStrideA, const int* pB,
                          unsigned int nStrideB, unsigned int nCount)
{{
    if (nStrideA == sizeof(int) * {n} && {C})
    {{
{N}        bool bUniform = nStrideB == 0;
        if (nStrideB == 0)
            for (int i = 0; i < {n} - 1; ++i)
                bUniform &= pB[0] == pB[i + 1];
        sub_{T:016X}(pDest, pA, pB, nCount * {n}, nStep, bUniform);
        return;
    }}
    const int* pEnd = (const int*)((const char*)pDest + nDestStride * nCount);
    while (pDest < pEnd)
    {{
{body}{''.join(A[k] for k in ordr)}    }}
}}
'''
if __name__=='__main__':
    for va,n,op in((0x140EBA610,3,'min'),(0x140EBA740,3,'max'),(0x140EBA870,4,'min'),(0x140EBA9F0,4,'max')):
        for c,s,o in itertools.product('cd','us',[''.join(p) for p in itertools.permutations('ABD')]): open(f'/tmp/b/x_{va:X}_{c}{s}{o}.cpp','w').write(src(va,n,op,c,s,o))
