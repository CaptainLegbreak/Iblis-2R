// Scales a stream of 4-float vectors to length one: four at a time by the estimated reciprocal square root when both streams
// are packed, and otherwise one at a time with a Newton step (a length of zero or infinity skips the correction).
#include <emmintrin.h>
#include <string.h>
struct Row { float x, y, z, w; };

inline __m128 Splat(__m128 v) { return _mm_shuffle_ps(v, v, 0); }

template <int N> inline float Get(const __m128& v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(N, N, N, N))); }
template <> inline float Get<0>(const __m128& v) { return _mm_cvtss_f32(v); }
inline float Dot(const __m128& v)
{
    return v.m128_f32[0] * v.m128_f32[0] + v.m128_f32[1] * v.m128_f32[1] + v.m128_f32[2] * v.m128_f32[2] + v.m128_f32[3] * v.m128_f32[3];
}
inline __m128 ReciprocalSqrt(__m128 x, __m128 tZero, __m128 tThree, __m128 tHalf, __m128 tInfinity)
{
    const __m128 r = _mm_rsqrt_ss(x);
    const __m128 tMask = _mm_and_ps(_mm_cmpneq_ss(x, _mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000))), _mm_cmpneq_ss(x, tZero));
    const __m128 t = _mm_mul_ss(_mm_mul_ss(x, r), r);
    return _mm_mul_ss(_mm_mul_ss(r, tHalf), _mm_sub_ss(tThree, _mm_and_ps(tMask, t)));
}
inline __m128 SquaredLength(__m128 v)
{
    const __m128 x = _mm_mul_ss(v, v);
    __m128 y = _mm_shuffle_ps(v, v, 0x55);
    y = _mm_mul_ss(y, y);
    __m128 z = _mm_shuffle_ps(v, v, 0xAA);
    z = _mm_mul_ss(z, z);
    __m128 w = _mm_shuffle_ps(v, v, 0xFF);
    w = _mm_mul_ss(w, w);
    return _mm_add_ss(_mm_add_ss(_mm_add_ss(x, y), z), w);
}
inline void Transpose(__m128& a, __m128& b, __m128& c, __m128& d)
{
    const __m128i ab0 = _mm_unpacklo_epi32(_mm_castps_si128(a), _mm_castps_si128(b));
    const __m128i ab1 = _mm_unpackhi_epi32(_mm_castps_si128(a), _mm_castps_si128(b));
    const __m128i cd0 = _mm_unpacklo_epi32(_mm_castps_si128(c), _mm_castps_si128(d));
    const __m128i cd1 = _mm_unpackhi_epi32(_mm_castps_si128(c), _mm_castps_si128(d));
    a = _mm_movelh_ps(_mm_castsi128_ps(ab0), _mm_castsi128_ps(cd0));
    b = _mm_movehl_ps(_mm_castsi128_ps(cd0), _mm_castsi128_ps(ab0));
    c = _mm_movelh_ps(_mm_castsi128_ps(ab1), _mm_castsi128_ps(cd1));
    d = _mm_movehl_ps(_mm_castsi128_ps(cd1), _mm_castsi128_ps(ab1));
}

static __forceinline void NormalizeStrided(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    const unsigned long long nIn = nInStride; const unsigned long long nOut = nOutStride;
    char* pEnd4 = (char*)pOut + nOutStride * nCount;
    char* const pEnd = pEnd4;
    if (nCount >= 4 && nIn == 16 && nOut == nIn)
    {
        pEnd4 -= 0x40;
        struct F4 { float a[4][4]; }; F4* pOut4 = (F4*)pOut; const F4* pIn4 = (const F4*)pIn;
        while ((char*)pOut4 <= pEnd4)
        {
            const __m128 v0 = _mm_loadu_ps(&pIn4->a[0][0]);
            const __m128 v1 = _mm_loadu_ps(&pIn4->a[1][0]);
            const __m128 v2 = _mm_loadu_ps(&pIn4->a[2][0]);
            const __m128 v3 = _mm_loadu_ps(&pIn4->a[3][0]);

            __m128 a = _mm_mul_ps(v0, v0);
            __m128 b = _mm_mul_ps(v1, v1);
            __m128 c = _mm_mul_ps(v2, v2);
            __m128 d = _mm_mul_ps(v3, v3);
            Transpose(a, b, c, d);
            const __m128 r = _mm_rsqrt_ps(_mm_add_ps(_mm_add_ps(_mm_add_ps(a, b), c), d));
            _mm_storeu_ps(&pOut4->a[0][0], _mm_mul_ps(_mm_shuffle_ps(r, r, 0x00), v0));
            _mm_storeu_ps(&pOut4->a[1][0], _mm_mul_ps(_mm_shuffle_ps(r, r, 0x55), v1));
            _mm_storeu_ps(&pOut4->a[2][0], _mm_mul_ps(_mm_shuffle_ps(r, r, 0xAA), v2));
            _mm_storeu_ps(&pOut4->a[3][0], _mm_mul_ps(_mm_shuffle_ps(r, r, 0xFF), v3));
            ++pIn4;
            ++pOut4;
        }
        pOut = (float*)pOut4; pIn = (const float*)pIn4;
    }
    if ((const char*)pOut < (const char*)pEnd)
    {
        const __m128 tZero = _mm_setzero_ps();
        const __m128 tThree = _mm_set_ss(3.0f);
        const __m128 tHalf = _mm_set_ss(0.5f);
        __m128 vInfinity = _mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000));
        const __m128 tInfinity = _mm_set_ss(vInfinity.m128_f32[0]);
        do
        {
            const __m128 v = _mm_loadu_ps(pIn);
            pIn = (const float*)((const char*)pIn + nIn);
            const __m128 x = _mm_set_ss(Dot(v));
            const float fScale = _mm_cvtss_f32(ReciprocalSqrt(x, tZero, tThree, tHalf, tInfinity));
            _mm_storeu_ps(pOut, _mm_mul_ps(_mm_set1_ps(fScale), v));
            pOut = (float*)((char*)pOut + nOut);
        } while ((const char*)pOut < (const char*)pEnd);
    }
}

// 0x0000000140E4CEF0
void sub_0000000140E4CEF0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    NormalizeStrided(pOut, nOutStride, pIn, nInStride, nCount);
}
