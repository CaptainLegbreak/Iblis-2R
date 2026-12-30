#include <emmintrin.h>

extern const __m128 g_00000001415E6840;   // 0x00000001415E6840
extern const __m128 g_00000001415E6850;   // 0x00000001415E6850
extern const __m128 g_00000001415E6860;   // 0x00000001415E6860
extern const __m128 g_00000001415E6BF0;   // 0x00000001415E6BF0
extern const __m128 g_00000001415E6C10;   // 0x00000001415E6C10
extern const __m128 g_00000001415E6C50;   // 0x00000001415E6C50

// Four lanes of floats or of 32-bit whole numbers.
struct Vec4
{
    __m128 m_v;
    __forceinline Vec4() {}
    __forceinline Vec4(__m128 v) : m_v(v) {}
    __forceinline Vec4 XXXX() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0x00)); }
    __forceinline Vec4 YYYY() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0x55)); }
    __forceinline Vec4 ZZZZ() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0xAA)); }
    __forceinline Vec4 WWWW() const { return Vec4(_mm_shuffle_ps(m_v, m_v, 0xFF)); }
};
static __forceinline Vec4 operator+(Vec4 a, Vec4 b) { return Vec4(_mm_add_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator*(Vec4 a, Vec4 b) { return Vec4(_mm_mul_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator&(Vec4 a, Vec4 b) { return Vec4(_mm_and_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator|(Vec4 a, Vec4 b) { return Vec4(_mm_or_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator^(Vec4 a, Vec4 b) { return Vec4(_mm_xor_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator<(Vec4 a, Vec4 b) { return Vec4(_mm_cmplt_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 AndNot(Vec4 a, Vec4 b) { return Vec4(_mm_andnot_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 AddInt(Vec4 a, Vec4 b) { return Vec4(_mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(a.m_v), _mm_castps_si128(b.m_v)))); }
static __forceinline Vec4 SubInt(Vec4 a, Vec4 b) { return Vec4(_mm_castsi128_ps(_mm_sub_epi32(_mm_castps_si128(a.m_v), _mm_castps_si128(b.m_v)))); }
static __forceinline Vec4 EqualInt(Vec4 a, Vec4 b) { return Vec4(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_castps_si128(a.m_v), _mm_castps_si128(b.m_v)))); }
static __forceinline Vec4 ToInt(Vec4 a) { return Vec4(_mm_castsi128_ps(_mm_cvttps_epi32(a.m_v))); }
static __forceinline Vec4 ToFloat(Vec4 a) { return Vec4(_mm_cvtepi32_ps(_mm_castps_si128(a.m_v))); }
static __forceinline Vec4 Ints(int n) { return Vec4(_mm_castsi128_ps(_mm_set1_epi32(n))); }
static __forceinline Vec4 ShiftLeft(Vec4 a, int n) { return Vec4(_mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(a.m_v), n))); }
static __forceinline Vec4 Not(Vec4 a) { return a ^ Ints(-1); }
static __forceinline Vec4 Select(Vec4 m, Vec4 a, Vec4 b) { return (m & a) | AndNot(m, b); }

// The cosine of each lane: folds the angle into an eighth of a turn, then takes the cosine or the sine series.
struct Cos
{
    __forceinline Vec4 Apply(Vec4 v) const
    {
        const Vec4 vOne = Ints(1);
        const Vec4& vFold = (const Vec4&)g_00000001415E6840;
        const Vec4& vSin = (const Vec4&)g_00000001415E6850;
        const Vec4& vCos = (const Vec4&)g_00000001415E6860;
        const Vec4 a = v & (const Vec4&)g_00000001415E6BF0;
        const Vec4 j = AndNot(vOne, AddInt(ToInt(a * vFold.XXXX()), vOne));
        const Vec4 y = ToFloat(j);
        // non-original, no code: an empty loop; it settles which operand of the and below is copied first
        for (int nNone = 0; nNone < 0; ++nNone) { }
        const Vec4 vSmall = a < vCos.WWWW();
        const Vec4 x = (vFold.YYYY() * y + a + vFold.ZZZZ() * y + vFold.WWWW() * y) & vSmall;
        const Vec4 vTwo = Ints(2);
        const Vec4 vZero(_mm_setzero_ps());
        const Vec4 vUseSin = Not(EqualInt(j & vTwo, vZero));
        const Vec4 vSign = AndNot(ShiftLeft(SubInt(j, vTwo), 29), (const Vec4&)g_00000001415E6C10);
        const Vec4 z = x * x;
        const Vec4 c = ((vCos.XXXX() * z + vCos.YYYY()) * z + vCos.ZZZZ()) * (z * z) + (vSin.WWWW() * z + (const Vec4&)g_00000001415E6C50);
        const Vec4 s = ((vSin.XXXX() * z + vSin.YYYY()) * z + vSin.ZZZZ()) * (z * x) + x;
        return Select(vUseSin, s, c) ^ vSign;
    }
};
static __forceinline Vec4 Splat(const float* p)
{
    const __m128 x = _mm_load_ss(p);
    return Vec4(_mm_shuffle_ps(x, x, 0x00));
}

template <class Func, unsigned int N>
__forceinline void Stream(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == nInStride && nOutStride == N * sizeof(float))
    {
        float* const pEnd = pOut + nCount * N;
        float* const pEnd4 = pEnd - 4;
        for (; pOut <= pEnd4; pOut += 4, pIn += 4)
            _mm_store_ps(pOut, Func().Apply(Vec4(_mm_load_ps(pIn))).m_v);
        for (; pOut < pEnd; ++pOut, ++pIn)
            _mm_store_ss(pOut, Func().Apply(Splat(pIn)).m_v);
    }
    else
    {
        float* const pEnd = (float*)((char*)pOut + nOutStride * nCount);
        while (pOut < pEnd)
        {
            float* q = pOut;
            const float* p = pIn;
            unsigned long long nOffset = 0;
            do
            {
                const Vec4 x = Splat(p);
                ++p;
                _mm_store_ss(q, Func().Apply(x).m_v);
                ++q;
                nOffset += sizeof(float);
            } while (nOffset < sizeof(float) * N);
            pIn = (const float*)((const char*)pIn + nInStride);
            pOut = (float*)((char*)pOut + nOutStride);
        }
    }
}

// The cosine of each component of a stream of 3-float vectors, each side with its own byte stride; packed streams go four at a time.
// 0x0000000140E41EF0
void sub_0000000140E41EF0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    Stream<Cos, 3>(pOut, nOutStride, pIn, nInStride, nCount);
}
