#include <emmintrin.h>

extern const __m128 g_00000001415E6C30;   // 0x00000001415E6C30
extern const __m128 g_00000001415E6C40;   // 0x00000001415E6C40
extern const __m128 g_00000001415EA9E0;   // 0x00000001415EA9E0
extern const __m128 g_00000001415EAA00;   // 0x00000001415EAA00

struct Vec4_1410444F0
{
    float x, y, z, w;
};
struct Texels_1410444F0
{
    char pad00[0x10];
    const unsigned char* pTexels;       // 0x10, four times four bits each
    char aStore18[0x2F];                // 0x18, scale and origin of the coordinates from the first multiple of 16 on
    unsigned char nWidthLog2;           // 0x47
    unsigned int nWidth;                // 0x48
    unsigned int nHeight;               // 0x4C

    const __m128* Transform() const
    {
        return (const __m128*)(((unsigned long long)aStore18 + 15) & ~15ull);
    }
    Vec4_1410444F0 Sample(const float* pUV, int bWrap) const;
};

struct Int4
{
    __m128i v;

    __forceinline Int4(__m128i t) : v(t) {}
    
    __forceinline explicit Int4(int n) : v(_mm_set1_epi32(n)) {}
};
static __forceinline __m128 Floor(__m128 v)
{
    const __m128 vRound = _mm_add_ps(_mm_sub_ps(_mm_add_ps(v, g_00000001415E6C30), g_00000001415E6C40), g_00000001415E6C30);
    return _mm_add_ps(_mm_and_ps(_mm_cmplt_ps(v, vRound), _mm_set1_ps(-1.0f)), vRound);
}
static __forceinline __m128 Lerp(__m128 a, __m128 b, __m128 t)
{
    return _mm_add_ps(_mm_mul_ps(_mm_sub_ps(b, a), t), a);
}
static __forceinline __m128i Max(__m128i a, const __m128i& b)
{
    const __m128i vMask = _mm_cmpgt_epi32(a, b);
    return _mm_or_si128(_mm_and_si128(a, vMask), _mm_andnot_si128(vMask, b));
}
static __forceinline __m128i Min(__m128i a, const __m128i& b)
{
    const __m128i vMask = _mm_cmpgt_epi32(b, a);
    return _mm_or_si128(_mm_and_si128(a, vMask), _mm_andnot_si128(vMask, b));
}
// A texel's four bits per channel, each still in its place.
static __forceinline __m128 Load(const unsigned char* pTexels, unsigned int n)
{
    const __m128 v = _mm_load_ss((const float*)(pTexels + n * 2));
    return _mm_cvtepi32_ps(_mm_castps_si128(_mm_and_ps(_mm_shuffle_ps(v, v, 0), g_00000001415EAA00)));
}

static __forceinline Int4 MaxI(const Int4& a, const Int4& b) { return Max(a.v, b.v); }
static __forceinline Int4 MinI(const Int4& a, const Int4& b) { return Min(a.v, b.v); }
static __forceinline __m128i ClampI(__m128i a, const Int4& b, const Int4& c) { return Min(Max(a, b.v), c.v); }
static __forceinline __m128i ClampJ(const Int4& b, const Int4& c, __m128i a) { return Min(Max(a, b.v), c.v); }
// Reads the texel colour at pUV with bilinear filtering; the coordinates wrap or stop at the edges.
// 0x00000001410444F0
Vec4_1410444F0 Texels_1410444F0::Sample(const float* pUV, int bWrap) const
{
    const __m128* pTransform = Transform();
    const __m128i vMask = _mm_setr_epi32(nWidth - 1, nHeight - 1, nWidth - 1, nHeight - 1);
    __m128 v = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pUV);
    v = _mm_sub_ps(_mm_movelh_ps(v, v), pTransform[1]);
    const __m128 f = _mm_mul_ps(v, pTransform[0]);
    const __m128i vSign = _mm_srai_epi32(_mm_castps_si128(v), 31);
    const __m128 vFraction = _mm_sub_ps(f, Floor(f));
    const Int4& vHigh = !bWrap ? Int4(vMask) : Int4(0x7FFFFFFF);
    const Int4& vLow = !bWrap ? Int4(_mm_setzero_si128()) : Int4(0x80000000);
    __m128i i = _mm_add_epi32(_mm_add_epi32(_mm_cvttps_epi32(f), vSign), _mm_setr_epi32(0, 0, 1, 1));
    const __m128 fx = _mm_shuffle_ps(vFraction, vFraction, 0x00);
    const __m128 fy = _mm_shuffle_ps(vFraction, vFraction, 0x55);
    i = ClampI(i, vLow, vHigh);
    const __m128 w = _mm_and_ps(_mm_castsi128_ps(i), _mm_castsi128_ps(vMask));
    const __m128 y = _mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(w), nWidthLog2));
    const __m128 n = _mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(_mm_shuffle_ps(y, y, 0xF5)), _mm_castps_si128(_mm_shuffle_ps(w, w, 0x88))));
    const unsigned int n0 = _mm_cvtsi128_si32(_mm_castps_si128(n));
    const unsigned int n1 = _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(n, n, 0x55)));
    const unsigned int n2 = _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(n, n, 0xAA)));
    const unsigned int n3 = _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(n, n, 0xFF)));
    const __m128 vTop = Lerp(Load(pTexels, n0), Load(pTexels, n1), fx);
    const __m128 vBottom = Lerp(Load(pTexels, n2), Load(pTexels, n3), fx);
    Vec4_1410444F0 tResult;
    _mm_storeu_ps(&tResult.x, _mm_mul_ps(Lerp(vTop, vBottom, fy), g_00000001415EA9E0));
    return tResult;
}
