#include <emmintrin.h>

extern __m128 g_00000001415E6BF0;    // 0x00000001415E6BF0
extern const __m128 g_00000001415E6C70;    // 0x00000001415E6C70
extern float g_0000000141F78F58;   // 0x0000000141F78F58

// Four lanes of floats or of 32-bit whole numbers.
struct Vec4
{
    __m128 m_v;
    __forceinline Vec4() {}
    __forceinline Vec4(__m128 v) : m_v(v) {}
    __forceinline Vec4(const Vec4& o) : m_v(o.m_v) {}
};
static __forceinline Vec4 operator+(const Vec4& a, const Vec4& b) { return Vec4(_mm_add_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator*(const Vec4& a, const Vec4& b) { return Vec4(_mm_mul_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator&(const Vec4& a, const Vec4& b) { return Vec4(_mm_and_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator|(Vec4 a, Vec4 b) { return Vec4(_mm_or_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 operator==(const Vec4& a, const Vec4& b) { return Vec4(_mm_cmpeq_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 AndNot(Vec4 a, Vec4 b) { return Vec4(_mm_andnot_ps(a.m_v, b.m_v)); }
static __forceinline Vec4 AddInt(const Vec4& a, const Vec4& b) { return Vec4(_mm_castsi128_ps(_mm_add_epi32(_mm_castps_si128(a.m_v), _mm_castps_si128(b.m_v)))); }
static __forceinline Vec4 MulHigh(const Vec4& a, const Vec4& b) { return Vec4(_mm_castsi128_ps(_mm_mulhi_epu16(_mm_castps_si128(a.m_v), _mm_castps_si128(b.m_v)))); }
static __forceinline Vec4 ShiftRight(Vec4 a, int n) { return Vec4(_mm_castsi128_ps(_mm_srli_epi32(_mm_castps_si128(a.m_v), n))); }
static __forceinline Vec4 Reciprocal(const Vec4& a) { return Vec4(_mm_rcp_ps(a.m_v)); }
static __forceinline Vec4 Same(Vec4 a) { return Vec4(_mm_shuffle_ps(a.m_v, a.m_v, 0xE4)); }
static __forceinline Vec4 IsInf(const Vec4& x, Vec4 vInf) { return vInf == (x & vInf); }
static __forceinline Vec4 Floats(float f) { return Vec4(_mm_set1_ps(f)); }
static __forceinline Vec4 Ints(int n) { return Vec4(_mm_castsi128_ps(_mm_set1_epi32(n))); }

// Sixteen floats, moved as one value.
struct Block
{
    __m128 v[4];
};
struct BlockV
{
    Vec4 v[4];
};
struct BlockN
{
    Vec4 a, b, c, d;
};

struct FastCbrt4
{
    Vec4 vInf, vMul, vMagic, vThird, vZero;
    __forceinline FastCbrt4()
        : vInf(g_00000001415E6C70), vMul(Ints(0xAAABAAAB)), vMagic(Ints(0x2A508935)), vThird(Floats(0.333333343f)), vZero(_mm_setzero_ps())
    {
    }

    __forceinline Vec4 IsInf(Vec4 x, Vec4 vTest) const { return vTest == (x & vTest); }
    __forceinline Vec4 IsZero(Vec4 x) const { return vZero == x; }
    __forceinline Vec4 operator()(const Vec4& v) const { return Apply(v, vInf); }
    __forceinline Vec4 Apply(const Vec4& v, Vec4 vTest) const
    {
        const Vec4 x = Vec4(g_00000001415E6BF0) & v;
        const Vec4 mZero = x == vZero;
        const Vec4 n = MulHigh(x, vMul);
        const Vec4 y = AddInt(ShiftRight(n, 1), vMagic);
        const Vec4 mInf = vTest == (x & vTest);
        Vec4 r = Reciprocal(y * y);
        r = r * x;
        const Vec4 mSpecial = mInf | mZero;
        r = r + (y + y);
        r = r * vThird;
        return AndNot(mSpecial, r) | (mInf & vInf);
    }
};

static __forceinline __m128 Set(float f)
{
    return _mm_load_ss(&f);
}

// The swizzle keeps x, y, z, w where they are: inferred from the operand order it gives in six functions of this family, no
// direct evidence.
static __forceinline __m128 IsInf(const __m128& v)
{
    return _mm_cmpeq_ss(_mm_and_ps(v, _mm_set_ss(g_0000000141F78F58)), _mm_set_ss(g_0000000141F78F58));
}

static __forceinline __m128 IsZero(__m128 v, __m128 vZero)
{
    return _mm_cmpeq_ss(_mm_shuffle_ps(v, v, 0xE4), vZero);
}

// Fast cube root: a third of the exponent bits as the first guess, one Newton step; 0 and infinity handled apart.
struct FastCbrt
{
    __m128i vMul;
    __m128i vMagic;
    __m128 vThird;
    __m128 vZero;
    __m128 vOnes;

    __forceinline FastCbrt()
        : vMul(_mm_set1_epi32(0xAAABAAAB)), vMagic(_mm_set1_epi32(0x2A508935)), vThird(Set(0.333333343f)), vZero(Set(0.0f)), vOnes(_mm_castsi128_ps(_mm_set1_epi32(-1)))
    {
    }

    __forceinline __m128 operator()(__m128 x) const
    {
        x = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
        const __m128i vBits = _mm_castps_si128(_mm_shuffle_ps(x, x, 0));
        const __m128 y = _mm_castsi128_ps(_mm_add_epi32(_mm_srli_epi32(_mm_mulhi_epu16(vMul, vBits), 1), vMagic));
        const __m128 mInf = IsInf(x);
        __m128 r = _mm_mul_ss(_mm_rcp_ss(_mm_mul_ss(y, y)), x);
        const __m128 mSpecial = _mm_xor_ps(_mm_or_ps(IsZero(x, vZero), mInf), vOnes);
        r = _mm_mul_ss(_mm_add_ss(r, _mm_add_ss(y, y)), vThird);
        return _mm_or_ps(_mm_and_ps(r, mSpecial), _mm_and_ps(mInf, g_00000001415E6C70));
    }
};

// The quick cube root of each float of a packed array.
// 0x0000000140E4E8A0
void sub_0000000140E4E8A0(float* pDst, const float* pSrc, unsigned int nCount)
{
    float* pEnd16 = pDst + nCount;
    float* const pEnd = pEnd16;
    if ((((unsigned char)(size_t)pSrc | (unsigned char)(size_t)pDst) & 0xF) == 0)
    {
        pEnd16 -= 16;
        while (pDst <= pEnd16)
        {
            const FastCbrt4 func;
            __m128 r[4];
            r[0] = _mm_load_ps(pSrc + 0);
            r[1] = _mm_load_ps(pSrc + 4);
            r[2] = _mm_load_ps(pSrc + 8);
            r[3] = _mm_load_ps(pSrc + 12);
            r[0] = func.Apply(r[0], g_00000001415E6C70).m_v;
            r[1] = func.Apply(r[1], g_00000001415E6C70).m_v;
            r[2] = func.Apply(r[2], g_00000001415E6C70).m_v;
            r[3] = func.Apply(r[3], g_00000001415E6C70).m_v;
            _mm_store_ps(pDst, r[0]);
            pDst += 4;
            _mm_store_ps(pDst, r[1]);
            pDst += 4;
            _mm_store_ps(pDst, r[2]);
            pDst += 4;
            _mm_store_ps(pDst, r[3]);
            pDst += 4;
            pSrc += 16;
        }
    }
    while (pDst <= pEnd - 4)
    {
        const FastCbrt4 func;
        const __m128 r = func(_mm_loadu_ps(pSrc)).m_v;
        pSrc += 4;
        _mm_storeu_ps(pDst, r);
        pDst += 4;
    }
    while (pDst < pEnd)
    {
        for (unsigned long long nOffset = 0; nOffset < sizeof(float) * 1; nOffset += sizeof(float))
        {
            float* const p = pDst;
            const __m128 x = _mm_load_ss(pSrc);
            ++pSrc;
            ++pDst;
            _mm_store_ss(p, FastCbrt()(x));
        }
    }
}
