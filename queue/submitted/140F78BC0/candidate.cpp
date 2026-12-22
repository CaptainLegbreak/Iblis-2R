#include <xmmintrin.h>

struct Vector_140F16DF0
{
    __declspec(align(16)) float a[4];

    __forceinline void operator=(__m128 v) { _mm_store_ps(a, v); }
    __forceinline operator __m128() const { return _mm_load_ps(a); }
};

void sub_0000000140F16DF0(const Vector_140F16DF0* pAngle, Vector_140F16DF0* pSin, Vector_140F16DF0* pCos);   // 0x0000000140F16DF0
void sub_0000000140F16F20(const float* pAngles, float* pSin, float* pCos, unsigned int nCount);   // 0x0000000140F16F20

// Computes two results for every value: one at a time up to the first aligned one, then the rest in blocks.
// 0x0000000140F78BC0
void sub_0000000140F78BC0(const float* pValues, float* pFirst, float* pSecond, unsigned int nCount)
{
    const unsigned long long nMisaligned = (unsigned long long)pValues & 0xF;
    if (nMisaligned)
    {
        unsigned int nHead = (unsigned int)((0x10 - nMisaligned) / sizeof(float));
        if (nCount < nHead)
            nHead = nCount;
        const float* pEnd = pValues + nHead;
        while (pValues < pEnd)
        {
            Vector_140F16DF0 v, a, b;
            v = _mm_load_ss(pValues);
            sub_0000000140F16DF0(&v, &a, &b);
            ++pValues;
            _mm_store_ss(pFirst, a);
            ++pFirst;
            _mm_store_ss(pSecond, b);
            ++pSecond;
        }
        nCount -= nHead;
    }
    if (nCount)
        sub_0000000140F16F20(pValues, pFirst, pSecond, nCount);
}
