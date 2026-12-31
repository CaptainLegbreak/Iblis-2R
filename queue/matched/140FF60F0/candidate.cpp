// iblis: fp:fast
#include <emmintrin.h>
// The bits of 1.0f in all four lanes, and a random number's top 23 bits as a fraction's.
#define ONE_140FF60F0 _mm_castsi128_ps(_mm_set1_epi32(0x3f800000))
#define BITS_140FF60F0(b) _mm_castsi128_ps(_mm_srli_epi32(_mm_castps_si128(b), 9))

struct List_140F95A80
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct Values_140FF60F0
{
    const float* pData;                     // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0c
};
struct Bounds_140FF60F0
{
    const float* pData;                     // 0x00
    unsigned int nCount;                    // 0x08
};
struct Bits_140FF6480
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct Seeds_140FF6480;
void sub_0000000140FF5800(unsigned int nMethod, const Bits_140FF6480& tOut, const Seeds_140FF6480& tSeeds);   // 0x0000000140FF5800

struct Vector3x4_0000000140FF5770
{
    float a[12];   // three 4-float lanes
};

__forceinline Vector3x4_0000000140FF5770* Repeat_140FF60F0(int nComponents, const float* pSource, Vector3x4_0000000140FF5770* pOut)
{
    if (nComponents == 1)
    {
        __m128 v = _mm_load_ss(pSource);
        v = _mm_shuffle_ps(v, v, 0);
        _mm_storeu_ps(&pOut->a[0], v);
        _mm_storeu_ps(&pOut->a[4], v);
        _mm_storeu_ps(&pOut->a[8], v);
        return pOut;
    }
    if (nComponents == 2)
    {
        __m128 v = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pSource);
        v = _mm_movelh_ps(v, v);
        _mm_storeu_ps(&pOut->a[0], v);
        _mm_storeu_ps(&pOut->a[4], v);
        _mm_storeu_ps(&pOut->a[8], v);
        return pOut;
    }
    if (nComponents == 3)
    {
        __m128 v = _mm_loadu_ps(pSource);
        __m128 v0 = _mm_shuffle_ps(v, v, 0x24);
        __m128 v1 = _mm_shuffle_ps(v, v, 0x49);
        __m128 v2 = _mm_shuffle_ps(v, v, 0x92);
        // non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round
        for (int nOnce = 1; nOnce; --nOnce) {}
        _mm_storeu_ps(&pOut->a[0], v0);
        _mm_storeu_ps(&pOut->a[4], v1);
        _mm_storeu_ps(&pOut->a[8], v2);
        return pOut;
    }
    if (nComponents == 4)
    {
        __m128 v = _mm_loadu_ps(pSource);
        _mm_storeu_ps(&pOut->a[0], v);
        _mm_storeu_ps(&pOut->a[4], v);
        _mm_storeu_ps(&pOut->a[8], v);
    }
    return pOut;
}

// Repeats a 1-, 2-, 3- or 4-float source pattern across 12 floats (three 16-byte stores).
// 0x0000000140FF5770
static __declspec(noinline) Vector3x4_0000000140FF5770* sub_0000000140FF5770(int nComponents, const float* pSource, Vector3x4_0000000140FF5770* pOut)
{
    return Repeat_140FF60F0(nComponents, pSource, pOut);
}

__forceinline bool AreEqual_140FF60F0(const float* p, unsigned int n)
{
    for (unsigned int i = 1; i < n; ++i)
        if (p[0] != p[i])
            return false;
    return true;
}

struct Limit_140FF60F0
{
    const Values_140FF60F0* p;              // 0x00
    __forceinline Limit_140FF60F0(const Values_140FF60F0* t) : p(t) {}
};

// Fills a list with random numbers between a lower and an upper limit: makes random bits, turns them into fractions from 1 to 2 and scales these.
// 0x0000000140FF60F0
void sub_0000000140FF60F0(unsigned int nComponents, const List_140F95A80* pOut, const Values_140FF60F0* pMinIn, const Values_140FF60F0* pMaxIn, const Bounds_140FF60F0* pBounds)
{
    const Values_140FF60F0* const pMax = Limit_140FF60F0(pMaxIn).p;
    const Values_140FF60F0* const pMin = Limit_140FF60F0(pMinIn).p;
    Bits_140FF6480 tBits;
    tBits.pData = pOut->pData;
    tBits.nCount = pOut->nCount;
    sub_0000000140FF5800(nComponents, tBits, *reinterpret_cast<const Seeds_140FF6480*>(pBounds));
    float* pCur = static_cast<float*>(pOut->pData);
    float* pStop = pCur + pOut->nCount;
    const bool bMin = pMin->nStride == 0;
    float* const pEnd = pStop;
    const bool bMax = pMax->nStride == 0;
    if (!((bMax & bMin) && AreEqual_140FF60F0(pMin->pData, nComponents) && AreEqual_140FF60F0(pMax->pData, nComponents)))
    {
        __declspec(align(16)) Vector3x4_0000000140FF5770 tMax;
        __declspec(align(16)) Vector3x4_0000000140FF5770 tMin;
        const float* pFrom = pMin->pData;
        const float* pTo = pMax->pData;
        unsigned int nMaxStride = 0x30;
        unsigned int nMinStride = 0x30;
        if (pMin->nStride == 0)
        {
            pFrom = Repeat_140FF60F0(nComponents, pFrom, &tMin)->a;
            nMinStride = 0;
        }
        if (pMax->nStride == 0)
        {
            pTo = sub_0000000140FF5770(nComponents, pTo, &tMax)->a;
            nMaxStride = 0;
        }
        const __m128i tOne = _mm_set1_epi32(0x3f800000);
        // non-original, no code: a loop of two empty rounds; that the function has one more loop changes how the optimizer goes round
        for (int nTwice = 0; nTwice < 2; ++nTwice) {}
        pStop -= 12;
        for (; pCur <= pStop; pCur += 12)
        {
            __m128 b[3], f[3], d[3], t[3], a[3];
            f[0] = _mm_load_ps(pFrom + 0);
            f[1] = _mm_load_ps(pFrom + 4);
            f[2] = _mm_load_ps(pFrom + 8);
            d[0] = _mm_sub_ps(_mm_load_ps(pTo + 0), f[0]);
            d[1] = _mm_sub_ps(_mm_load_ps(pTo + 4), f[1]);
            d[2] = _mm_sub_ps(_mm_load_ps(pTo + 8), f[2]);
            t[0] = _mm_sub_ps(f[0], d[0]);
            t[1] = _mm_sub_ps(f[1], d[1]);
            t[2] = _mm_sub_ps(f[2], d[2]);
            b[2] = _mm_load_ps(pCur + 8);
            b[0] = _mm_load_ps(pCur + 0);
            b[1] = _mm_load_ps(pCur + 4);
            a[0] = _mm_or_ps(ONE_140FF60F0, BITS_140FF60F0(b[0]));
            a[1] = _mm_or_ps(ONE_140FF60F0, BITS_140FF60F0(b[1]));
            a[2] = _mm_or_ps(ONE_140FF60F0, BITS_140FF60F0(b[2]));
            a[0] = _mm_add_ps(_mm_mul_ps(a[0], d[0]), t[0]);
            a[1] = _mm_add_ps(_mm_mul_ps(a[1], d[1]), t[1]);
            a[2] = _mm_add_ps(_mm_mul_ps(a[2], d[2]), t[2]);
            pFrom = (const float*)((const char*)pFrom + nMinStride);
            pTo = (const float*)((const char*)pTo + nMaxStride);
            _mm_storeu_ps(pCur, a[0]);
            _mm_storeu_ps(pCur + 4, a[1]);
            _mm_storeu_ps(pCur + 8, a[2]);
        }
        for (; pCur < pEnd; ++pCur, ++pFrom, ++pTo)
        {
            const __m128 a = _mm_load_ss(pFrom);
            const __m128 d = _mm_sub_ss(_mm_load_ss(pTo), a);
            __m128 f = _mm_load_ss(pCur);
            f = _mm_shuffle_ps(f, f, 0);
            f = _mm_or_ps(_mm_castsi128_ps(_mm_load_si128(&tOne)), BITS_140FF60F0(f));
            _mm_store_ss(pCur, _mm_add_ss(_mm_mul_ss(f, d), _mm_sub_ss(a, d)));
        }
    }
    else
    {
        __m128 tFrom = _mm_load_ss(pMin->pData);
        tFrom = _mm_shuffle_ps(tFrom, tFrom, 0);
        __m128 tTo = _mm_load_ss(pMax->pData);
        tTo = _mm_shuffle_ps(tTo, tTo, 0);
        const __m128i tOne = _mm_set1_epi32(0x3f800000);
        const __m128 tDelta = _mm_sub_ps(tTo, tFrom);
        const __m128 tBase = _mm_sub_ps(tFrom, tDelta);
        pStop -= 12;
        if (pCur <= pStop)
        {
            do
            {
                __m128 b[3], a[3];
                b[2] = _mm_loadu_ps(pCur + 8);
                b[1] = _mm_loadu_ps(pCur + 4);
                b[0] = _mm_loadu_ps(pCur + 0);
                a[0] = _mm_or_ps(ONE_140FF60F0, BITS_140FF60F0(b[0]));
                a[1] = _mm_or_ps(ONE_140FF60F0, BITS_140FF60F0(b[1]));
                a[2] = _mm_or_ps(ONE_140FF60F0, BITS_140FF60F0(b[2]));
                a[0] = _mm_add_ps(_mm_mul_ps(a[0], tDelta), tBase);
                a[1] = _mm_add_ps(_mm_mul_ps(a[1], tDelta), tBase);
                a[2] = _mm_add_ps(_mm_mul_ps(a[2], tDelta), tBase);
                _mm_storeu_ps(pCur + 0, a[0]);
                _mm_storeu_ps(pCur + 4, a[1]);
                float* const pLast = pCur + 8;
                _mm_storeu_ps(pLast, a[2]);
                pCur += 12;
            } while (pStop >= pCur);
        }
        for (; pCur < pEnd; ++pCur)
        {
            __m128 f = _mm_load_ss(pCur);
            f = _mm_shuffle_ps(f, f, 0);
            f = _mm_or_ps(BITS_140FF60F0(f), _mm_castsi128_ps(tOne));
            _mm_store_ss(pCur, _mm_add_ps(_mm_mul_ps(f, tDelta), tBase));
        }
    }
}
