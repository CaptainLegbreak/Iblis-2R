// iblis: fp:fast
// Finds the point nearest to a position inside a radius: walks the grid cells the radius touches, looks each up in the
// hash of cells and compares its points.
#include <xmmintrin.h>
#include <emmintrin.h>

struct Vector3_140932EE0
{
    float aValues[3];
};
bool sub_0000000140932EE0(const Vector3_140932EE0* pVector);   // 0x0000000140932EE0

struct CellKey_14102A790
{
    int x;                                  // 0x00
    int y;                                  // 0x04
    int z;                                  // 0x08
};

struct CellSlot_14102A790
{
    CellKey_14102A790 tKey;                 // 0x00
    int nCell;                              // 0x0C
};

struct Cell_14102A790
{
    const __m128* pPoints;                  // 0x00  the index of each point is its fourth component
    unsigned int nPoints;                   // 0x08
};

struct PointGrid_14102A790
{
    char unk0x00[0x4];
    float fInverseCellSize;                 // 0x04
    float aMinimum[4];                      // 0x08
    float aMaximum[4];                      // 0x18
    char unk0x28[0x30];
    const CellSlot_14102A790* pSlots;       // 0x58
    unsigned int nSlots;                    // 0x60
    unsigned int nPoints;                   // 0x64
    const Cell_14102A790* pCells;           // 0x68

    int FindCell(const CellKey_14102A790& tKey) const;
};

struct Nearest_14102A790
{
    char unk0x00[0x4];
    float fDistanceSq;                      // 0x04
    int nPoint;                             // 0x08
    bool bCloser;                           // 0x0C  a point came more than a quarter closer
};

__forceinline unsigned int FloatBits_14102A790(float f)
{
    return (unsigned int)_mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f)));
}

__forceinline bool IsFinite_14102A790(float f)
{
    if (FloatBits_14102A790(f) == 0x7F800000)
        return false;
    if (FloatBits_14102A790(f) == 0xFF800000)
        return false;
    if ((FloatBits_14102A790(f) & 0x7FFFFFFF) > 0x7F800000)
        return false;
    return true;
}

__forceinline __m128 Mask3_14102A790()
{
    return _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, -1));
}

__forceinline __m128 Load3_14102A790(const Vector3_140932EE0* p)
{
    return _mm_movelh_ps(_mm_loadl_pi(_mm_setzero_ps(), (const __m64*)p), _mm_and_ps(_mm_load_ss(&p->aValues[2]), Mask3_14102A790()));
}

__forceinline __m128i Floor_14102A790(__m128 v)
{
    __m128i n = _mm_cvttps_epi32(v);
    return _mm_add_epi32(_mm_castps_si128(_mm_cmplt_ps(v, _mm_cvtepi32_ps(n))), n);
}

__forceinline int PointGrid_14102A790::FindCell(const CellKey_14102A790& tKey) const
{
    unsigned int nHash = ((unsigned int)tKey.y * 0x12740A5u) ^ ((unsigned int)tKey.z * 0x4F9FFB7u) ^ ((unsigned int)tKey.x * 0x466F45Du);
    const unsigned int nMask = nSlots - 1;
    unsigned int nStep = 0;
    for (;;)
    {
        nHash &= nMask;
        const CellSlot_14102A790* pSlot = &pSlots[nHash];
        const int* pLeft = &pSlot->tKey.x;
        const int* pRight = &tKey.x;
        unsigned int i = 0;
        for (; i < 3; ++i)
        {
            if (pLeft[i] != pRight[i])
                break;
        }
        if (i == 3)
            return pSlot->nCell;
        if (pSlot->nCell < 0)
            return -1;
        ++nStep;
        nHash += nStep;
    }
}

struct CellRange_14102A790
{
    __m128i vLow;
    __m128i vHigh;
};

// 0x000000014102A790
void sub_000000014102A790(const PointGrid_14102A790* pGrid, const Vector3_140932EE0* pPosition, float fRadius, Nearest_14102A790* pNearest)
{
    if (pGrid->nPoints == 0 || !sub_0000000140932EE0(pPosition) || !IsFinite_14102A790(fRadius) || fRadius == 0.0f)
        return;
    __m128 vPosition = Load3_14102A790(pPosition);
    __m128 vCell = _mm_mul_ps(_mm_set1_ps(pGrid->fInverseCellSize), vPosition);
    __m128 vRadius = _mm_set1_ps(pGrid->fInverseCellSize * fRadius);
    __m128 vMinimum = _mm_loadu_ps(pGrid->aMinimum);
    __m128 vMaximum = _mm_loadu_ps(pGrid->aMaximum);
    int aLow[4];
    int aHigh[4];
    _mm_storeu_si128((__m128i*)aLow, Floor_14102A790(_mm_min_ps(_mm_max_ps(_mm_sub_ps(vCell, vRadius), vMinimum), vMaximum)));
    _mm_storeu_si128((__m128i*)aHigh, Floor_14102A790(_mm_min_ps(_mm_max_ps(_mm_add_ps(vRadius, vCell), vMinimum), vMaximum)));
    CellKey_14102A790 tKey;
    for (tKey.z = aLow[2]; tKey.z <= aHigh[2] && tKey.z >= aLow[2]; ++tKey.z)
    {
        for (tKey.y = aLow[1]; tKey.y <= aHigh[1] && tKey.y >= aLow[1]; ++tKey.y)
        {
            for (tKey.x = aLow[0]; tKey.x <= aHigh[0] && tKey.x >= aLow[0]; ++tKey.x)
            {
                int nCell = pGrid->FindCell(tKey);
                if (nCell < 0)
                    continue;
                const Cell_14102A790& tCell = pGrid->pCells[nCell];
                float fBest = pNearest->fDistanceSq;
                int nBest = pNearest->nPoint;
                const __m128* pPoint = tCell.pPoints;
                for (unsigned int i = 0; i < tCell.nPoints; ++i, ++pPoint)
                {
                    __m128 v = _mm_sub_ps(_mm_and_ps(_mm_loadu_ps((const float*)pPoint), Mask3_14102A790()), vPosition);
                    v = _mm_mul_ps(v, v);
                    float fDistanceSq = _mm_cvtss_f32(_mm_add_ss(_mm_add_ss(v, _mm_shuffle_ps(v, v, 0x55)), _mm_movehl_ps(v, v)));
                    if (fDistanceSq < fBest)
                    {
                        if (fDistanceSq < _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(fBest), _mm_set_ss(0.75f))))
                            pNearest->bCloser = true;
                        nBest = ((const int*)pPoint)[3];
                        fBest = fDistanceSq;
                    }
                }
                pNearest->fDistanceSq = fBest;
                pNearest->nPoint = nBest;
            }
        }
    }
}
