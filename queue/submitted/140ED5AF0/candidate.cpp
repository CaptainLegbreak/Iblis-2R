#include <emmintrin.h>

// Infinity four times, and once
extern const __m128 g_00000001416CEA90;   // 0x00000001416CEA90
extern float g_0000000142068548;   // 0x0000000142068548

struct Blk3
{
    __m128 v[3];
};

static __forceinline __m128 Value(__m128 v)
{
    __m128 m[1] = {g_00000001416CEA90};
    return _mm_cmpneq_ps(_mm_and_ps(v, m[0]), m[0]);
}

// A mask for each of nCount floats: all bits set where the value is finite.
// 0x0000000140ED5AF0
void sub_0000000140ED5AF0(float* pDst, const float* pSrc, unsigned int nCount)
{
    const float* pEnd16 = pDst + nCount;
    const float* pEnd = pEnd16;
    if ((((unsigned char)(unsigned long long)pSrc | (unsigned char)(unsigned long long)pDst) & 15) == 0)
    {
        pEnd16 -= 16;
        while (pDst <= pEnd16)
        {
            __m128 r[4];
            r[0] = Value(_mm_load_ps(pSrc + 0));
            r[1] = Value(_mm_load_ps(pSrc + 4));
            r[2] = Value(_mm_load_ps(pSrc + 8));
            r[3] = Value(_mm_load_ps(pSrc + 12));
            _mm_store_ps(pDst + 0, r[0]);
            *(Blk3*)(pDst + 4) = *(const Blk3*)&r[1];
            pSrc += 16;
            pDst += 16;
        }
    }
    {
        const float* pEnd4 = pEnd - 4;
        while (pDst <= pEnd4)
        {
            _mm_storeu_ps(pDst, Value(_mm_loadu_ps(pSrc)));
            pSrc += 4;
            pDst += 4;
        }
    }
    while (pDst < pEnd)
    {
        const __m128 inf = _mm_set_ss(g_0000000142068548);
        _mm_store_ss(pDst++, _mm_cmpneq_ss(_mm_and_ps(_mm_load_ss(pSrc++), inf), inf));
    }
}
