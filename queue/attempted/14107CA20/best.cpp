// 0x000000014107CA20  multiplies an array of 3-float vectors (16-byte slots) by a 3x3 matrix in place: an odd first
// vector alone, then two per pass with a prefetch ahead.

#include <xmmintrin.h>

struct Matrix3_14107CA20
{
    __m128 aRows[3];
};

// 0x000000014107CA20
void sub_000000014107CA20(const float* pMatrix, float* pVectors, unsigned int nCount)
{
    __m128 vRow0 = _mm_loadu_ps(pMatrix);
    __m128 vRow1 = _mm_loadu_ps(pMatrix + 4);
    __m128 vRow2 = _mm_loadu_ps(pMatrix + 8);
    if (nCount & 1)
    {
        __m128 v = _mm_loadu_ps(pVectors);
        __m128 vResult = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), vRow2);
        vResult = _mm_add_ps(vResult, _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), vRow0));
        vResult = _mm_add_ps(vResult, _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), vRow1));
        _mm_storel_pi((__m64*)pVectors, vResult);
        _mm_store_ss(pVectors + 2, _mm_movehl_ps(vResult, vResult));
        pVectors += 4;
    }
    for (unsigned int nPairs = nCount >> 1; nPairs; --nPairs)
    {
        __m128 vX0 = _mm_load_ps1(pVectors);
        __m128 vX1 = _mm_load_ps1(pVectors + 4);
        _mm_prefetch((const char*)(pVectors + 12), _MM_HINT_NTA);
        __m128 vY0 = _mm_load_ps1(pVectors + 1);
        __m128 vY1 = _mm_load_ps1(pVectors + 5);
        vX0 = _mm_mul_ps(vX0, vRow0);
        vX1 = _mm_mul_ps(vX1, vRow0);
        vY0 = _mm_mul_ps(vY0, vRow1);
        vY1 = _mm_mul_ps(vY1, vRow1);
        vY0 = _mm_add_ps(vY0, vX0);
        __m128 vZ0 = _mm_load_ps1(pVectors + 2);
        vY1 = _mm_add_ps(vY1, vX1);
        vZ0 = _mm_mul_ps(vZ0, vRow2);
        __m128 vZ1 = _mm_load_ps1(pVectors + 6);
        vZ1 = _mm_mul_ps(vZ1, vRow2);
        _mm_storeu_ps(pVectors, _mm_add_ps(vZ0, vY0));
        _mm_storeu_ps(pVectors + 4, _mm_add_ps(vZ1, vY1));
        pVectors += 8;
    }
}
