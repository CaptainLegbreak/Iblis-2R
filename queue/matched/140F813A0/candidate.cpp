union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_max_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_min_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_set_ss(float a);
extern "C" __m128 _mm_setzero_ps();
extern "C" float _mm_cvtss_f32(__m128 tValue);
extern "C" int _mm_cvt_ss2si(__m128 a);
extern "C" __m128 _mm_max_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_load_ps(const float* p);
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" __m128 _mm_load_ss(const float* p);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int nImm);
union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
};
extern "C" __m128i _mm_castps_si128(__m128 a);
extern "C" __m128 _mm_castsi128_ps(__m128i a);

// non-original: local linkage exposes the verified callee's register use, as LTCG does.
namespace {

struct FloatSpan_140F81150
{
    float* pData;                   // 0x00
    int nStride;                    // 0x08
    int nCount;                     // 0x0C
};

__declspec(noinline)
// Returns the largest float in the span (four floats at a time, then one at a time).
// 0x0000000140F81150
float sub_0000000140F81150(FloatSpan_140F81150* pSpan)
{
    const float* p = pSpan->pData;
    unsigned int nBytes = pSpan->nCount ? pSpan->nCount * pSpan->nStride : 4;
    __m128 vMax = _mm_load_ss(p);
    vMax = _mm_shuffle_ps(vMax, vMax, 0);
    // The original copies the first accumulator in the integer domain (movdqa); the casts reproduce that copy.
    __m128 vMax2 = _mm_castsi128_ps(_mm_castps_si128(vMax));
    const char* pEnd = (const char*)p + nBytes;
    const char* pLast = pEnd - 0x20;
    for (; (const char*)p <= pLast; p += 8)
    {
        vMax = _mm_max_ps(vMax, _mm_load_ps(p));
        vMax2 = _mm_max_ps(vMax2, _mm_load_ps(p + 4));
    }
    pLast += 0x10;
    vMax = _mm_max_ps(vMax, vMax2);
    if ((const char*)p <= pLast)
    {
        vMax = _mm_max_ps(vMax, _mm_loadu_ps(p));
        p += 4;
    }
    vMax = _mm_max_ps(vMax, _mm_shuffle_ps(vMax, vMax, 0xB1));
    vMax = _mm_max_ps(vMax, _mm_shuffle_ps(vMax, vMax, 0x4E));
    for (; (const char*)p < pEnd; p++)
        vMax = _mm_max_ss(vMax, _mm_load_ss(p));
    return _mm_cvtss_f32(vMax);
}

}

static inline float Max_140F813A0(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

static inline float Clamp_140F813A0(float x, float lo, float hi)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(hi), _mm_max_ss(_mm_set_ss(lo), _mm_set_ss(x))));
}

static inline int CeilToInt_140F813A0(float f)
{
    return -(_mm_cvt_ss2si(_mm_set_ss(-0.5f - (f + f))) >> 1);
}

struct Object_140F813A0
{
    char _unk0x000[0x146];
    bool bEnabled;                          // 0x146
    char _unk0x147[0x1E0 - 0x147];
    int nMode;                              // 0x1E0
    float fDivisor;                         // 0x1E4
    unsigned nMax;                          // 0x1E8

    unsigned GetCount(FloatSpan_140F81150* pSpan);
};

// Count for the span: ceil(span max / divisor), clamped to [1, nMax]; 1 when disabled or in mode 2.
// 0x0000000140F813A0
unsigned Object_140F813A0::GetCount(FloatSpan_140F81150* pSpan)
{
    unsigned n = 1;
    if (bEnabled && nMode != 2)
    {
        unsigned nLimit = nMax;
        if (n < nLimit)
        {
            float fScale = Max_140F813A0(fDivisor, 1e-12f);
            float f = Clamp_140F813A0(sub_0000000140F81150(pSpan) / fScale, 0.0f, 1073741824.0f);
            n = (unsigned)CeilToInt_140F813A0(f);
            if (n < 1u)
                return 1;
        }
        n = n > nLimit ? nLimit : n;
    }
    return n;
}
