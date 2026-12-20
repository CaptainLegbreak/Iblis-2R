#include <xmmintrin.h>

// A strided array: its data, how many, the bytes from one to the next.
struct Stream_141005B20
{
    char* pData;                    // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C
};

// A row-major 4x4 matrix, 16-byte aligned.
struct Matrix_141005B20
{
    __m128 aRows[4];
};

// Transforms each vector of pSource by its matrix into pDest (pDest's count): mode 1 translates only, 6 rotates and
// scales without translating, 7 applies the whole matrix. False for any other mode (low three bits).
// 0x0000000141005B20
bool sub_0000000141005B20(Stream_141005B20* pDest, const Stream_141005B20* pSource, const Stream_141005B20* pMatrices,
                          unsigned int nMode)
{
    const char* pFrom = pSource->pData;
    char* pTo = pDest->pData;
    unsigned int nFromStride = pSource->nStride;
    unsigned int nToStride = pDest->nStride;
    switch (nMode & 7)
    {
    case 0:
        return false;
    case 1:
    {
        const char* pMatrix = pMatrices->pData;
        unsigned int nMatrixStride = pMatrices->nStride;
        for (unsigned int n = pDest->nCount; n; --n)
        {
            __m128 v = _mm_loadu_ps((const float*)pFrom);
            pFrom += nFromStride;
            const Matrix_141005B20* m = (const Matrix_141005B20*)pMatrix;
            pMatrix += nMatrixStride;
            _mm_storeu_ps((float*)pTo, _mm_add_ps(m->aRows[3], v));
            pTo += nToStride;
        }
        return true;
    }
    case 6:
    {
        const char* pMatrix = pMatrices->pData;
        unsigned int nMatrixStride = pMatrices->nStride;
        for (unsigned int n = pDest->nCount; n; --n)
        {
            __m128 v = _mm_loadu_ps((const float*)pFrom);
            pFrom += nFromStride;
            const Matrix_141005B20* m = (const Matrix_141005B20*)pMatrix;
            __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), m->aRows[2]);
            __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m->aRows[0]);
            __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m->aRows[1]);
            pMatrix += nMatrixStride;
            _mm_storeu_ps((float*)pTo, _mm_add_ps(_mm_add_ps(z, x), y));
            pTo += nToStride;
        }
        return true;
    }
    case 7:
    {
        const char* pMatrix = pMatrices->pData;
        unsigned int nMatrixStride = pMatrices->nStride;
        for (unsigned int n = pDest->nCount; n; --n)
        {
            __m128 v = _mm_loadu_ps((const float*)pFrom);
            pFrom += nFromStride;
            const Matrix_141005B20* m = (const Matrix_141005B20*)pMatrix;
            __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), m->aRows[2]);
            __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m->aRows[0]);
            __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m->aRows[1]);
            pMatrix += nMatrixStride;
            _mm_storeu_ps((float*)pTo, _mm_add_ps(_mm_add_ps(z, x), _mm_add_ps(y, m->aRows[3])));
            pTo += nToStride;
        }
        return true;
    }
    }
    return false;
}
