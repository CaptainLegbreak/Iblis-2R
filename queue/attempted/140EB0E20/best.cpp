#include <xmmintrin.h>

struct Vector3_140EB0E20
{
    float x, y, z;
};

// Gathers pSource[pIndices[i]] into [pDest, pDestEnd): four at a time through SSE (three loads repacked into three
// 16-byte stores), then one at a time.
// 0x0000000140EB0E20
void sub_0000000140EB0E20(const Vector3_140EB0E20* pSource, Vector3_140EB0E20* pDest, Vector3_140EB0E20* pDestEnd,
                          const unsigned int* pIndices)
{
    for (; pDest <= pDestEnd - 4; pDest += 4, pIndices += 4)
    {
        __m128 a = _mm_loadu_ps((const float*)pSource + (int)pIndices[0] * 3);
        __m128 b = _mm_loadu_ps((const float*)pSource + (int)pIndices[1] * 3);
        __m128 c = _mm_loadu_ps((const float*)pSource + (int)pIndices[2] * 3);
        __m128 d = _mm_loadu_ps((const float*)pSource + (int)pIndices[3] * 3);
        __m128 ab = _mm_shuffle_ps(a, b, 0x0A);
        _mm_storeu_ps(&pDest[0].x, _mm_shuffle_ps(a, ab, 0x94));
        _mm_storeu_ps(&pDest[0].x + 4, _mm_shuffle_ps(b, c, 0x49));
        __m128 cd = _mm_shuffle_ps(c, d, 0x0A);
        _mm_storeu_ps(&pDest[0].x + 8, _mm_shuffle_ps(cd, d, 0x99));
    }
    for (; pDest < pDestEnd; ++pDest, ++pIndices)
        *pDest = pSource[*pIndices];
}
