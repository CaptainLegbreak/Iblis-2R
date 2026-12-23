"""genexp.py: fast (3rd order) and full exp/exp2 streams of n floats"""
import itertools
LO={'exp2':'140ED3D40','exp':'140ED3410','exp2h':'140ED3860','exph':'140ED2F00'}
H='''#include <emmintrin.h>

extern const __m128 g_00000001416CE740;   // 0x00000001416CE740
%(D)sextern const __m128 g_00000001416CE770;   // 0x00000001416CE770
extern const __m128 g_00000001416CEAB0;   // 0x00000001416CEAB0
extern const __m128 g_00000001416CEAC0;   // 0x00000001416CEAC0

void sub_0000000%(pk)s(float* pDst, const float* pSrc, unsigned int nCount);   // 0x0000000%(pk)s

template <int nLane>
static __forceinline __m128 Splat(__m128 v)
{
    return _mm_shuffle_ps(v, v, _MM_SHUFFLE(nLane, nLane, nLane, nLane));
}

static __forceinline __m128 Floor(__m128 v)
{
    const __m128 t = _mm_add_ps(_mm_sub_ps(_mm_add_ps(v, g_00000001416CEAC0), g_00000001416CEAB0), g_00000001416CEAC0);
    return _mm_add_ps(_mm_and_ps(_mm_cmplt_ps(v, t), _mm_set1_ps(-1.0f)), t);
}

'''
F3='''// 2 to the power v: the whole part goes into the exponent bits, a cubic gives the rest.
static __forceinline __m128 Exp2(__m128 v)
{
    const __m128 vRange = g_00000001416CE740;
    const __m128 vMax = Splat<1>(vRange);
    const __m128 vBias = Splat<2>(vRange);
    const __m128 vMin = Splat<0>(vRange);
    v = _mm_max_ps(_mm_min_ps(v, vMax), vMin);
    const __m128 vWhole = Floor(v);
    v = _mm_sub_ps(v, vWhole);
    const __m128 vScale = _mm_castsi128_ps(_mm_slli_epi32(_mm_add_epi32(_mm_cvttps_epi32(vWhole), _mm_castps_si128(vBias)), 23));
    const __m128 vPoly = g_00000001416CE770;
    const __m128 v2 = _mm_mul_ps(v, v);
    const __m128 vHigh = _mm_add_ps(_mm_mul_ps(Splat<3>(vPoly), v), Splat<2>(vPoly));
    const __m128 vLow = _mm_add_ps(_mm_mul_ps(Splat<1>(vPoly), v), Splat<0>(vPoly));
    return _mm_mul_ps(_mm_add_ps(_mm_mul_ps(vHigh, v2), vLow), vScale);
}

'''
def body1(va,kind,call,loop=0,adv=0,ct='unsigned int'):
    pk=LO[kind]
    S="        pSrc = (const float*)((const char*)pSrc + nSrcStride);\n"; D="        pDst = (float*)((char*)pDst + nDstStride);\n"
    return f'''// 0x0000000{va}
void sub_0000000{va}(float* pDst, unsigned int nDstStride, const float* pSrc, unsigned int nSrcStride, {ct} nCount)
{{
    if (nDstStride == sizeof(float))
    {{
        sub_0000000{pk}(pDst, pSrc, nCount);
        return;
    }}
    const float* pEnd = (const float*)((const char*)pDst + nDstStride * nCount);
    while (pDst < pEnd)
    {{
        _mm_store_ss(pDst, {call});
{D+S if adv else S+D}    }}
}}
'''
def head(kind,core): return H%dict(pk=LO[kind],D="extern const __m128 g_00000001416CE760;   // 0x00000001416CE760\n" if kind.startswith('exp') and '2' not in kind else '')+core
if __name__=='__main__':
    import os
    os.chdir('/home/claude/iblis-2r'); os.makedirs('work/140EBE1F0',exist_ok=True); os.makedirs('work/140EBDFB0',exist_ok=True)
    open('work/140EBE1F0/a.cpp','w').write(head('exp2',F3)+body1('140EBE1F0','exp2','Exp2(_mm_load1_ps(pSrc))'))
    open('work/140EBDFB0/a.cpp','w').write(head('exp',F3)+body1('140EBDFB0','exp','Exp2(Splat<0>(_mm_mul_ss(_mm_load_ss(pSrc), g_00000001416CE760)))'))
