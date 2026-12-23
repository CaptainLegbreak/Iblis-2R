#include <emmintrin.h>

extern float g_0000000142068548;   // 0x0000000142068548
extern const __m128 g_00000001416CEA90;   // 0x00000001416CEA90

extern const __m128 g_00000001416CEA60;   // 0x00000001416CEA60

static __forceinline __m128 Set(float f)
{
    return _mm_set_ss(f);
}

static __forceinline __m128 Ld(float f)
{
    return _mm_load_ss(&f);
}

// The swizzle keeps x, y, z, w where they are: inferred from the operand order it gives in six functions of this family, no
// direct evidence.
static __forceinline __m128 IsInf(__m128 v)
{
    const __m128 vInf = Set(g_0000000142068548);
    return _mm_cmpeq_ss(_mm_and_ps(_mm_shuffle_ps(v, v, 0xE4), vInf), vInf);
}

static __forceinline __m128 IsZero(__m128 v, __m128 vZero)
{
    return _mm_cmpeq_ss(_mm_shuffle_ps(v, v, 0xE4), vZero);
}

// Fast cube root: a third of the exponent bits as the first guess, one Newton step; 0 and infinity handled apart.
struct FastCbrt
{
    __m128i vMagic;
    __m128i vMul;
    __m128 vThird;
    __m128 vOnes;
    __m128 vZero;

    __forceinline FastCbrt()
        : vMagic(_mm_set1_epi32(0x2A508935)), vMul(_mm_set1_epi32(0xAAABAAAB)), vThird(Set(0.333333343f)), vOnes(_mm_castsi128_ps(_mm_set1_epi32(-1))), vZero(Set(0.0f))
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
        return _mm_or_ps(_mm_and_ps(r, mSpecial), _mm_and_ps(mInf, g_00000001416CEA90));
    }
};

struct Block
{
    __m128 v[4];
};

static __forceinline __m128 CbrtP(__m128 v)
{
    __m128 x, inf[1], y[1], r[1], m, s;
    x = _mm_and_ps(v, g_00000001416CEA60);
    inf[0] = g_00000001416CEA90;
    y[0] = _mm_castsi128_ps(_mm_add_epi32(_mm_srli_epi32(_mm_mulhi_epu16(_mm_set1_epi32(0xAAABAAAB), _mm_castps_si128(x)), 1), _mm_set1_epi32(0x2A508935)));
    m = _mm_cmpeq_ps(_mm_and_ps(x, inf[0]), inf[0]);
    s = _mm_or_ps(_mm_cmpeq_ps(x, _mm_setzero_ps()), m);
    r[0] = _mm_mul_ps(_mm_rcp_ps(_mm_mul_ps(y[0], y[0])), x);
    r[0] = _mm_mul_ps(_mm_add_ps(r[0], _mm_add_ps(y[0], y[0])), _mm_set1_ps(0.333333343f));
    return _mm_or_ps(_mm_andnot_ps(s, r[0]), _mm_and_ps(inf[0], m));
}

static __forceinline __m128 CbrtQ(const float* v)
{
    __m128 x, inf[1], y[1], r[1], m, s;
    x = _mm_loadu_ps(v);
    x = _mm_and_ps(x, g_00000001416CEA60);
    inf[0] = g_00000001416CEA90;
    y[0] = _mm_castsi128_ps(_mm_add_epi32(_mm_srli_epi32(_mm_mulhi_epu16(_mm_set1_epi32(0xAAABAAAB), _mm_castps_si128(x)), 1), _mm_set1_epi32(0x2A508935)));
    m = _mm_cmpeq_ps(_mm_and_ps(x, inf[0]), inf[0]);
    s = _mm_or_ps(_mm_cmpeq_ps(x, _mm_setzero_ps()), m);
    r[0] = _mm_mul_ps(_mm_rcp_ps(_mm_mul_ps(y[0], y[0])), x);
    r[0] = _mm_mul_ps(_mm_add_ps(r[0], _mm_add_ps(y[0], y[0])), _mm_set1_ps(0.333333343f));
    return _mm_or_ps(_mm_andnot_ps(s, r[0]), _mm_and_ps(inf[0], m));
}

struct One
{
    float f;
};

static __forceinline void Cbrt1(float& f)
{
    f = _mm_cvtss_f32(FastCbrt()(_mm_set_ss(f)));
}

static __forceinline void CbrtSt(float* pTo, One tOne)
{
    Cbrt1(tOne.f);
    *(One*)pTo = tOne;
}

static __forceinline void CbrtStream(float* pDst, const float* pSrc, unsigned int nCount)
{
    const float* pEnd16 = pDst + nCount;
    const float* pEnd = pEnd16;
    if ((((unsigned char)(unsigned long long)pSrc | (unsigned char)(unsigned long long)pDst) & 0xF) == 0)
    {
        pEnd16 -= 16;
        while (pDst <= pEnd16)
        {
            __m128 r[4];
            for (int i = 0; i < 4; ++i)
            {
                r[i] = CbrtQ(pSrc);
                pSrc += 4;
            }
            for (int i = 0; i < 4; ++i)
            {
                _mm_store_ps(pDst, r[i]);
                pDst += 4;
            }
        }
    }
    const float* pEnd4 = pEnd - 4;
    while (pDst <= pEnd4)
    {
        _mm_storeu_ps(pDst, CbrtP(_mm_loadu_ps(pSrc)));
        pSrc += 4;
        pDst += 4;
    }
    while (pDst < pEnd)
    {
        One tOne = *(const One*)pSrc;
        ++pSrc;
        One* pTo = (One*)pDst;
        ++pDst;
        Cbrt1(tOne.f);
        *pTo = tOne;
    }
}

// The quick cube root of nCount values.
// 0x0000000140ED2B70
void sub_0000000140ED2B70(float* pDst, const float* pSrc, unsigned int nCount)
{
    CbrtStream(pDst, pSrc, nCount);
}
