// iblis: std:c++17
#include <xmmintrin.h>
#include <emmintrin.h>
// Works out the box around a height field after a transform, made a little larger on every side.

struct Sample_140719FF0
{
    float fHeight;                          // 0x00
    char _unk0x04[0x4];
};

struct HeightField_140719FF0
{
    int nRows;                              // 0x00
    int nColumns;                           // 0x04
    float fScale;                           // 0x08
    char _unk0x0C[0xC];
    Sample_140719FF0* pSamples;             // 0x18
};

struct Matrix_140719FF0
{
    __m128 rows[4];
};

struct Box_140719FF0
{
    __m128 vMin;                            // 0x00
    __m128 vMax;                            // 0x10
};

extern const __m128 g_0000000141578300;     // 0x0000000141578300
extern const __m128 g_0000000141737F70;     // 0x0000000141737F70

inline __m128 Negate(__m128 v)
{
    return _mm_xor_ps(v, _mm_set1_ps(-0.0f));
}

struct alignas(16) Vector_140719FF0
{
    float x, y, z, w;
};

inline __m128 VectorSet(float fX, float fY, float fZ, float fW)
{
    Vector_140719FF0 v;
    v.x = fX;
    v.y = fY;
    v.z = fZ;
    v.w = fW;
    return *(__m128*)&v;
}

inline __m128 Transform(const Matrix_140719FF0* pMatrix, __m128 v)
{
    const __m128 vX = _mm_shuffle_ps(v, v, 0);
    const __m128 vY = _mm_shuffle_ps(v, v, 85);
    const __m128 vZ = _mm_shuffle_ps(v, v, 170);
    __m128 vResult = _mm_add_ps(_mm_mul_ps(pMatrix->rows[0], vX), pMatrix->rows[3]);
    vResult = _mm_add_ps(_mm_mul_ps(pMatrix->rows[1], vY), vResult);
    vResult = _mm_add_ps(_mm_mul_ps(pMatrix->rows[2], vZ), vResult);
    return vResult;
}

// 0x0000000140719FF0
Box_140719FF0* sub_0000000140719FF0(const HeightField_140719FF0* pField, Box_140719FF0* pBox, const Matrix_140719FF0* pMatrix)
{
    __m128 vMin = g_0000000141578300;
    __m128 vMax = Negate(g_0000000141578300);
    for (int nRow = 0; nRow < pField->nRows; ++nRow)
    {
        const float fX = (float)nRow * pField->fScale;
        for (int nColumn = 0; nColumn < pField->nColumns; ++nColumn)
        {
            const float fY = (float)nColumn * pField->fScale;
            const float fZ = pField->pSamples[nRow * pField->nColumns + nColumn].fHeight;
            const __m128 vPoint = Transform(pMatrix, VectorSet(fX, fY, fZ, 0.0f));
            vMin = _mm_min_ps(vMin, vPoint);
            vMax = _mm_max_ps(vMax, vPoint);
        }
    }
    const __m128 vMargin = g_0000000141737F70;
    pBox->vMin = _mm_sub_ps(vMin, vMargin);
    pBox->vMax = _mm_add_ps(vMax, vMargin);
    return pBox;
}
