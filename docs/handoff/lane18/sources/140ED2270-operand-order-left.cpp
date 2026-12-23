#include <emmintrin.h>

extern const float g_0000000142068548;   // 0x0000000142068548
extern const __m128 g_00000001416CEA60;   // 0x00000001416CEA60
extern const __m128 g_00000001416CEA90;   // 0x00000001416CEA90
extern const __m128 g_00000001416CEAA0;   // 0x00000001416CEAA0

// Reciprocal square root of |x|: the estimate and one Newton step, which 0 and infinity skip.
static __forceinline float RSqrt(float f)
{
    __m128 x = _mm_set_ss(f);
    x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
    const __m128 r = _mm_rsqrt_ss(x);
    const __m128 m = _mm_and_ps(_mm_cmpneq_ss(x, _mm_load_ss(&g_0000000142068548)), _mm_cmpneq_ss(x, _mm_setzero_ps()));
    const __m128 t = _mm_mul_ss(_mm_mul_ss(x, r), r);
    return _mm_cvtss_f32(_mm_mul_ss(_mm_mul_ss(r, _mm_set_ss(0.5f)), _mm_sub_ss(_mm_set_ss(3.0f), _mm_and_ps(m, t))));
}

static __forceinline __m128 RSqrtS(__m128 x)
{
    x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
    const __m128 r = _mm_rsqrt_ss(x);
    const __m128 m = _mm_and_ps(_mm_cmpneq_ss(x, _mm_load_ss(&g_0000000142068548)), _mm_cmpneq_ss(x, _mm_setzero_ps()));
    const __m128 t = _mm_mul_ss(_mm_mul_ss(x, r), r);
    return _mm_mul_ss(_mm_mul_ss(r, _mm_set_ss(0.5f)), _mm_sub_ss(_mm_set_ss(3.0f), _mm_and_ps(m, t)));
}

// The same four at a time.
static __forceinline __m128 RSqrt(__m128 v)
{
    __m128 x[1];
    x[0] = _mm_and_ps(v, g_00000001416CEA60);
    const __m128 r = _mm_rsqrt_ps(x[0]);
    const __m128 m = _mm_and_ps(_mm_cmpneq_ps(_mm_setzero_ps(), x[0]), _mm_cmpneq_ps(x[0], g_00000001416CEA90));
    const __m128 t = _mm_mul_ps(_mm_mul_ps(x[0], r), r);
    return _mm_mul_ps(_mm_mul_ps(r, g_00000001416CEAA0), _mm_sub_ps(_mm_set1_ps(3.0f), _mm_and_ps(m, t)));
}

// Sixteen floats, moved as one value.
struct Block
{
    __m128 v[4];
};

struct One
{
    float f;
};

struct Four
{
    __m128 v[1];
};

struct FourF
{
    float f[4];
};

static __forceinline void One1(float* pDst, const float* pSrc, const float* pEnd)
{
    while (pDst < pEnd)
    {
        _mm_store_ss(pDst++, RSqrtS(_mm_load_ss(pSrc++)));
    }
}

static __forceinline void Four1(float* pDst, const float*& pSrc, const float* pEnd)
{
    const float* pEnd4 = pEnd - 4;
    while (pDst <= pEnd4)
    {
        Four t = *(const Four*)pSrc;
        t.v[0] = RSqrt(t.v[0]);
        *(Four*)pDst = t;
        pSrc += 4;
        pDst += 4;
    }
    One1(pDst, pSrc, pEnd);
}

static __forceinline void RSqrtStream(float* pDst, const float* pSrc, unsigned int nCount)
{
    const float* pEnd16 = pDst + nCount;
    const float* pEnd = pEnd16;
    if ((((unsigned char)(unsigned long long)pDst | (unsigned char)(unsigned long long)pSrc) & 0xF) == 0)
    {
        pEnd16 -= 16;
        while (pDst <= pEnd16)
        {
            __m128 r[4];
            for (int i = 0; i < 4; ++i)
            {
                r[i] = RSqrt(_mm_loadu_ps(pSrc));
                pSrc += 4;
            }
            for (int i = 0; i < 4; ++i)
            {
                _mm_store_ps(pDst, r[i]);
                pDst += 4;
            }
        }
    }
    Four1(pDst, pSrc, pEnd);
}

// The reciprocal square root of the size of each of nCount values.
// 0x0000000140ED2270
void sub_0000000140ED2270(float* pDst, const float* pSrc, unsigned int nCount)
{
    RSqrtStream(pDst, pSrc, nCount);
}
