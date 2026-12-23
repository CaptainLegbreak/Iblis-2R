#include <emmintrin.h>

extern const __m128 g_00000001416CEAC0;   // 0x00000001416CEAC0
extern const __m128 g_00000001416CEAB0;   // 0x00000001416CEAB0

struct Texels_1410C6E90
{
    char pad00[0x08];
    const unsigned char* pTexels;       // 0x08, one float each
    char aStore10[0x2F];                // 0x10, scale and origin of the coordinates from the first multiple of 16 on
    unsigned char nWidthLog2;           // 0x3F
    unsigned int nWidth;                // 0x40
    unsigned int nHeight;               // 0x44

    const __m128* Transform() const
    {
        return (const __m128*)(((unsigned long long)aStore10 + 15) & ~15ull);
    }
};

static __forceinline __m128 Floor(__m128 v)
{
    const __m128 vRound = _mm_add_ps(_mm_sub_ps(_mm_add_ps(v, g_00000001416CEAC0), g_00000001416CEAB0), g_00000001416CEAC0);
    return _mm_add_ps(_mm_and_ps(_mm_cmplt_ps(v, vRound), _mm_set1_ps(-1.0f)), vRound);
}

static __forceinline __m128 Lerp(__m128 a, __m128 b, __m128 t)
{
    return _mm_add_ps(_mm_mul_ps(_mm_sub_ps(b, a), t), a);
}

static __forceinline float LerpOne(float a, float b, float t) { return (b - a) * t + a; }
static __forceinline __m128 LerpSs(__m128 a, __m128 b, __m128 t) { return _mm_add_ss(_mm_mul_ss(_mm_sub_ss(b, a), t), a); }

static __forceinline __m128 LerpAt(const float* a, const float* b, __m128 t)
{
    return _mm_add_ss(_mm_mul_ss(_mm_sub_ss(_mm_load_ss(b), _mm_load_ss(a)), t), _mm_load_ss(a));
}

// Reads nCount texels at pUV with bilinear filtering; the coordinates wrap (width and height are powers of two).
// 0x00000001410C6E90
void sub_00000001410C6E90(const Texels_1410C6E90* pThis, const float* pUV, float* pOut, unsigned int nCount)
{
    const int nLastX = pThis->nWidth - 1;
    const __m128* pTransform = pThis->Transform();
    const __m128 vScale = _mm_loadu_ps((const float*)&pTransform[0]);
    const __m128 vOrigin = _mm_loadu_ps((const float*)&pTransform[1]);
    const __m128i vMask = _mm_setr_epi32(nLastX, pThis->nHeight - 1, nLastX, pThis->nHeight - 1);
    __m128 vWrap[1];
    vWrap[0] = _mm_castsi128_ps(vMask);
    const unsigned char* pTexels = pThis->pTexels;
    const int nShift = pThis->nWidthLog2;
    const __m128i vNext = _mm_setr_epi32(0, 0, 1, 1);
    float* pEnd = pOut + nCount;
    while (pOut < pEnd)
    {
        __m128 v = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pUV);
        pUV += 2;
        v = _mm_sub_ps(_mm_movelh_ps(v, v), vOrigin);
        const __m128 f = _mm_mul_ps(v, vScale);
        __m128i i[1];
        i[0] = _mm_srai_epi32(_mm_castps_si128(v), 31);
        i[0] = _mm_add_epi32(i[0], vNext);
        const __m128 vFraction = _mm_sub_ps(f, Floor(f));
        i[0] = _mm_add_epi32(i[0], _mm_cvttps_epi32(f));
        const __m128 w = _mm_and_ps(vWrap[0], _mm_castsi128_ps(i[0]));
        const __m128 y = _mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(w), nShift));
        const __m128 n = _mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(_mm_shuffle_ps(y, y, 0xF5)), _mm_castps_si128(_mm_shuffle_ps(w, w, 0x88))));
        const unsigned int n0 = _mm_cvtsi128_si32(_mm_castps_si128(n));
        const unsigned int n1 = _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(n, n, 0x55)));
        const unsigned int n2 = _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(n, n, 0xAA)));
        const unsigned int n3 = _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(n, n, 0xFF)));
        __m128 fTop[1], fBottom[1];
        fTop[0] = LerpAt((const float*)(pTexels + n0 * 4), (const float*)(pTexels + n1 * 4), vFraction);
        fBottom[0] = LerpAt((const float*)(pTexels + n2 * 4), (const float*)(pTexels + n3 * 4), vFraction);
        _mm_store_ss(pOut, LerpSs(fTop[0], fBottom[0], _mm_shuffle_ps(vFraction, vFraction, 0x55)));
        ++pOut;
    }
}
