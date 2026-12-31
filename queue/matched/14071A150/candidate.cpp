#include <emmintrin.h>

extern "C" float __cdecl floorf(float fValue);   // 0x00000001415199D8

struct Bounds_14071A150
{
    __m128 vLower;                          // 0x00
    __m128 vUpper;                          // 0x10
};
struct Cell_14071A150
{
    float fHeight;                          // 0x00
    char aUnk0x04[3];                       // 0x04
    unsigned char nMaterial;                // 0x07
};
struct HeightField_14071A150
{
    int nColumns;                           // 0x00
    int nRows;                              // 0x04
    float fCellSize;                        // 0x08
    char aUnk0x0C[0xC];                     // 0x0C
    const Cell_14071A150* pCells;           // 0x18

    float GetHeight(int nColumn, int nRow) const { return pCells[(int)((unsigned int)nRows * nColumn + (unsigned int)nRow)].fHeight; }
};
struct InlineIntArray_1407116A0;
void sub_00000001407116A0(InlineIntArray_1407116A0* pArray, const int* pValue);   // 0x00000001407116A0

inline float GetX(__m128 v) { return _mm_cvtss_f32(v); }
inline float GetY(__m128 v) { return _mm_cvtss_f32(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1))); }
inline __m128 VectorSet(float x, float y, float z, float w)
{
    __m128 v;
    v.m128_f32[0] = x;
    v.m128_f32[1] = y;
    v.m128_f32[2] = z;
    v.m128_f32[3] = w;
    return v;
}
inline bool Overlaps(const Bounds_14071A150& a, const Bounds_14071A150& b)
{
    const __m128 v0 = _mm_sub_ps(b.vUpper, a.vLower);
    const __m128 v1 = _mm_sub_ps(a.vUpper, b.vLower);
    return (_mm_movemask_ps(_mm_or_ps(v0, v1)) & 7) == 0;
}
inline void Add(InlineIntArray_1407116A0* p, int n) { sub_00000001407116A0(p, &n); }

// Collects the triangles of a height field that a box touches, two for each cell.
// 0x000000014071A150
void sub_000000014071A150(const HeightField_14071A150* pField, InlineIntArray_1407116A0* pTriangles, const Bounds_14071A150* pBounds, unsigned short nFlags)
{
    // non-original: nothing here reads the last parameter, in the Debug build neither, yet the image stores it to its home slot.
    unsigned short nUnused = nFlags;
    (void)nUnused;
    const __m128 vLower = pBounds->vLower;
    const __m128 vUpper = pBounds->vUpper;
    const int nColumn0 = (int)floorf(GetX(vLower) / pField->fCellSize);
    const int nRow0 = (int)floorf(GetY(vLower) / pField->fCellSize);
    const int nColumn1 = (int)floorf(GetX(vUpper) / pField->fCellSize);
    const int nRow1 = (int)floorf(GetY(vUpper) / pField->fCellSize);
    for (int i = nColumn0; i <= nColumn1; ++i)
    {
        if (i < 0 || pField->nColumns - 2 < i)
            continue;
        const int nBase = 2 * (pField->nRows - 1) * i;
        const int nNextColumn = i + 1;
        for (int j = nRow0; j <= nRow1; ++j)
        {
            if (j < 0 || pField->nRows - 2 < j)
                continue;
            const Cell_14071A150 tCell = pField->pCells[pField->nRows * i + j];
            if (tCell.nMaterial == 4)
                continue;
            const int nNextRow = j + 1;
            const float f00 = pField->GetHeight(i, j);
            const float f01 = pField->GetHeight(i, nNextRow);
            const float f10 = pField->GetHeight(nNextColumn, j);
            const float f11 = pField->GetHeight(nNextColumn, nNextRow);
            const float x0 = (float)i * pField->fCellSize;
            const float y0 = (float)j * pField->fCellSize;
            const float x1 = x0 + pField->fCellSize;
            const float y1 = y0 + pField->fCellSize;
            const __m128 v00 = VectorSet(x0, y0, f00, 0.0f);
            const __m128 v01 = VectorSet(x0, y1, f01, 0.0f);
            const __m128 v10 = VectorSet(x1, y0, f10, 0.0f);
            const __m128 v11 = VectorSet(x1, y1, f11, 0.0f);
            Bounds_14071A150 tBounds;
            tBounds.vLower = _mm_min_ps(_mm_min_ps(v00, v01), _mm_min_ps(v10, v11));
            tBounds.vUpper = _mm_max_ps(_mm_max_ps(v00, v01), _mm_max_ps(v10, v11));
            if (!Overlaps(tBounds, *pBounds))
                continue;
            const int nTriangle = nBase + j * 2;
            Add(pTriangles, nTriangle);
            Add(pTriangles, nTriangle + 1);
        }
    }
}
