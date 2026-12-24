#include <emmintrin.h>

extern const __m128i g_0000000141736620;   // 0x0000000141736620

struct Stream_140F8A550
{
    char* p;
    unsigned int nStride;
};

static __forceinline __m128 Dot4_140F8A550(__m128 v)
{
    __m128 s = _mm_mul_ps(v, v);
    __m128 t = _mm_add_ps(_mm_movehl_ps(s, s), s);
    return _mm_add_ss(t, _mm_shuffle_ps(t, t, 0x55));
}

static __forceinline __m128 Reciprocal_140F8A550(__m128 d, __m128 vZero)
{
    __m128 r = _mm_rcp_ss(d);
    __m128 mask = _mm_and_ps(_mm_cmpneq_ss(d, vZero), _mm_cmpneq_ss(r, vZero));
    __m128 t = _mm_mul_ss(_mm_mul_ss(d, r), r);
    return _mm_sub_ss(_mm_add_ss(r, r), _mm_and_ps(mask, t));
}

static __forceinline __m128 NegInverse_140F8A550(__m128 v, __m128 vZero, __m128 vSign)
{
    __m128 r = Reciprocal_140F8A550(Dot4_140F8A550(v), vZero);
    return _mm_mul_ps(_mm_xor_ps(_mm_shuffle_ps(r, r, 0), vSign), v);
}

// Writes -v / dot(v, v) for each four-float vector of the source (count 0 means one vector).
// 0x0000000140F8A550
void sub_0000000140F8A550(Stream_140F8A550* pDst, Stream_140F8A550* pSrc, unsigned int nCount)
{
    char* pOut = pDst->p;
    unsigned long long nBytes;
    if (nCount)
        nBytes = nCount * pDst->nStride;
    else
        nBytes = 16;
    const char* pIn = pSrc->p;
    char* pEnd = pOut + nBytes;
    if (pOut <= pEnd - 32)
    {
        const __m128 vZero = _mm_setzero_ps();
        const __m128i iSign = g_0000000141736620; const __m128 vSign = _mm_castsi128_ps(iSign);
        do
        {
            __m128 a = _mm_loadu_ps((const float*)pIn);
            __m128 b = _mm_loadu_ps((const float*)(pIn + 16));
            pIn += 32;
            _mm_storeu_ps((float*)pOut, NegInverse_140F8A550(a, vZero, vSign));
            _mm_storeu_ps((float*)(pOut + 16), NegInverse_140F8A550(b, vZero, vSign));
            pOut += 32;
        } while (pOut <= pEnd - 32);
    }
    if (pOut < pEnd)
    {
        const __m128 vZero = _mm_setzero_ps();
        const __m128i iSign = g_0000000141736620; const __m128 vSign = _mm_castsi128_ps(iSign);
        do
        {
            __m128 a = _mm_loadu_ps((const float*)pIn);
            pIn += 16;
            _mm_storeu_ps((float*)pOut, NegInverse_140F8A550(a, vZero, vSign));
            pOut += 16;
        } while (pOut < pEnd);
    }
}
