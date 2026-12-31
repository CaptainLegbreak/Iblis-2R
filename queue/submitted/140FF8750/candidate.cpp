#include <xmmintrin.h>

struct Matrix_140FF8750
{
    float a[4][4];                          // 0x00
};

// Turns an array of vectors by a matrix without its last row: a single one first when their number is odd, then two at a time with a
// prefetch ahead.
// 0x0000000140FF8750
void sub_0000000140FF8750(const Matrix_140FF8750* pMatrix, float* pVectors, unsigned int nCount)
{
    const __m128 vRow0 = _mm_load_ps(pMatrix->a[0]);
    const __m128 vRow1 = _mm_load_ps(pMatrix->a[1]);
    const __m128 vRow2 = _mm_load_ps(pMatrix->a[2]);
    if (nCount & 1)
    {
        const __m128 v = _mm_loadu_ps(pVectors);
        const __m128 vResult = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), vRow2), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), vRow0)),
            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), vRow1));
        _mm_storel_pi((__m64*)pVectors, vResult);
        _mm_store_ss(pVectors + 2, _mm_movehl_ps(vResult, vResult));
        pVectors += 4;
    }
    for (unsigned int nPairs = nCount >> 1; nPairs; --nPairs)
    {
        __m128 a = _mm_load_ss(pVectors);
        __m128 b = _mm_load_ss(pVectors + 4);
        _mm_prefetch((const char*)(pVectors + 12), _MM_HINT_NTA);
        __m128 c = _mm_load_ss(pVectors + 1);
        __m128 d = _mm_load_ss(pVectors + 5);
        a = _mm_shuffle_ps(a, a, 0);
        b = _mm_shuffle_ps(b, b, 0);
        a = _mm_mul_ps(a, vRow0);
        b = _mm_mul_ps(b, vRow0);
        c = _mm_shuffle_ps(c, c, 0);
        d = _mm_shuffle_ps(d, d, 0);
        c = _mm_mul_ps(c, vRow1);
        d = _mm_mul_ps(d, vRow1);
        c = _mm_add_ps(c, a);
        d = _mm_add_ps(d, b);
        a = _mm_load_ss(pVectors + 2);
        b = _mm_load_ss(pVectors + 6);
        a = _mm_shuffle_ps(a, a, 0);
        b = _mm_shuffle_ps(b, b, 0);
        a = _mm_mul_ps(a, vRow2);
        b = _mm_mul_ps(b, vRow2);
        a = _mm_add_ps(a, c);
        b = _mm_add_ps(b, d);
        pVectors += 8;
        _mm_storeu_ps(pVectors - 8, a);
        _mm_storeu_ps(pVectors - 4, b);
    }
}
