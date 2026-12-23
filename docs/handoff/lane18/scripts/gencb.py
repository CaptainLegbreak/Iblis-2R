"""gencb.py: cube root streams of n floats, one shared helper"""
HEAD='''#include <emmintrin.h>

extern float g_0000000142068548;   // 0x0000000142068548
extern const __m128 g_00000001416CEA90;   // 0x00000001416CEA90

void sub_0000000140ED2B70(float* pDst, const float* pSrc, unsigned int nCount);   // 0x0000000140ED2B70

static __forceinline __m128 Set(float f)
{
    return _mm_load_ss(&f);
}

'''
import re
base=open('/home/claude/iblis-2r/work/140EBFBD0/id3.cpp').read()
i=base.index('// Fast cube'); j=base.index('static __forceinline void CbrtStrided')
CORE=base[i:j]
def src(va,n,loop,core=CORE,xyzw="    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 2, 1, 0));"):
    c=core.replace("_mm_shuffle_ps(x, x, 0xE4)","XYZW(x)")
    helper="// The value with its lanes in the order x, y, z, w.\nstatic __forceinline __m128 XYZW(__m128 v)\n{\n"+xyzw+"\n}\n\n"
    if loop=='u': body=''.join(f"        _mm_store_ss(pDst + {k}, FastCbrt()(_mm_load_ss(pSrc + {k})));\n" for k in range(n))
    elif loop=='ui': body=f"        for (unsigned int i = 0; i < {n}; ++i)\n            _mm_store_ss(pDst + i, FastCbrt()(_mm_load_ss(pSrc + i)));\n"
    elif loop=='i': body=f"        for (int i = 0; i < {n}; ++i)\n            _mm_store_ss(pDst + i, FastCbrt()(_mm_load_ss(pSrc + i)));\n"
    elif loop=='s': body=f"        for (size_t i = 0; i < {n}; ++i)\n            _mm_store_ss(pDst + i, FastCbrt()(_mm_load_ss(pSrc + i)));\n"
    elif loop=='r':
        body=f"        float* pOut = pDst;\n        const float* pIn = pSrc;\n        for (unsigned long long k = 0; k < {4*n}; k += 4)\n            _mm_store_ss(pOut++, FastCbrt()(_mm_load_ss(pIn++)));\n"
    m='' if n==1 else f' * {n}'
    return HEAD+helper+c+f'''// 0x0000000{va}
void sub_0000000{va}(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, unsigned int nCount)
{{
    if (nDstStride == sizeof(float){m})
    {{
        sub_0000000140ED2B70(pDst, pSrc, nCount{m});
        return;
    }}
    const float* pEnd = (const float*)((const char*)pDst + nDstStride * nCount);
    while (pDst < pEnd)
    {{
{body}        pSrc = (const float*)((const char*)pSrc + nSrcStride);
        pDst = (float*)((char*)pDst + nDstStride);
    }}
}}
'''
