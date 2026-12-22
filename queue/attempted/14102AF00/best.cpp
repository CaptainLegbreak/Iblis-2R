// iblis: fp:fast
// Finds the point nearest to a position inside a radius: walks the grid cells the radius touches, looks each up in the
// hash of cells and compares its points.
#include <xmmintrin.h>
#include <emmintrin.h>

struct Vector3_140932EE0
{
    float aValues[3];
};

struct CellKey_14102AF00
{
    int x;                                  // 0x00
    int y;                                  // 0x04
    int z;                                  // 0x08
};

__forceinline bool operator==(const CellKey_14102AF00& a, const CellKey_14102AF00& b)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        if ((&a.x)[i] != (&b.x)[i])
            return false;
    }
    return true;
}

struct CellSlot_14102AF00
{
    CellKey_14102AF00 tKey;                 // 0x00
    int nCell;                              // 0x0C
};

struct Cell_14102AF00
{
    const __m128* pPoints;                  // 0x00  the index of each point is its fourth component
    unsigned int nPoints;                   // 0x08
};

struct PointGrid_14102AF00
{
    char unk0x00[0x4];
    float fInverseCellSize;                 // 0x04
    float aMinimum[4];                      // 0x08
    float aMaximum[4];                      // 0x18
    char unk0x28[0x30];
    const CellSlot_14102AF00* pSlots;       // 0x58
    unsigned int nSlots;                    // 0x60
    unsigned int nPoints;                   // 0x64
    const Cell_14102AF00* pCells;           // 0x68

    __forceinline __m128 Clamp(__m128 v) const
    {
        return _mm_min_ps(_mm_max_ps(v, _mm_loadu_ps(aMinimum)), _mm_loadu_ps(aMaximum));
    }
    int FindCell(const CellKey_14102AF00& tKey, unsigned int nMask) const;
};

struct Nearest_14102AF00
{
    float fMinimumSq;                       // 0x00
    char unk0x04[0x4];
    float fDistanceSq;                      // 0x08
    int nPoint;                             // 0x0C
    bool bCloser;                           // 0x10  a point came more than a quarter closer
};

__forceinline unsigned int FloatBits_14102AF00(float f)
{
    return (unsigned int)_mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f)));
}

namespace {
// 0x00000001407E8030
__declspec(noinline) bool sub_00000001407E8030(float fValue)
{
    if (FloatBits_14102AF00(fValue) == 0x7F800000)
        return false;
    if (FloatBits_14102AF00(fValue) == 0xFF800000)
        return false;
    if ((FloatBits_14102AF00(fValue) & 0x7FFFFFFF) > 0x7F800000)
        return false;
    return true;
}

// 0x0000000140932EE0
__declspec(noinline) bool sub_0000000140932EE0(const Vector3_140932EE0* pVector)
{
    unsigned int aMask[3];
    aMask[0] = (unsigned int)!sub_00000001407E8030(pVector->aValues[0]) - 1;
    aMask[1] = (unsigned int)!sub_00000001407E8030(pVector->aValues[1]) - 1;
    aMask[2] = (unsigned int)!sub_00000001407E8030(pVector->aValues[2]) - 1;
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (!aMask[i])
            return false;
    }
    return true;
}
}

__forceinline bool IsFinite_14102AF00(float f)
{
    if (FloatBits_14102AF00(f) == 0x7F800000)
        return false;
    if (FloatBits_14102AF00(f) == 0xFF800000)
        return false;
    if ((FloatBits_14102AF00(f) & 0x7FFFFFFF) > 0x7F800000)
        return false;
    return true;
}

__forceinline __m128 Mask3_14102AF00()
{
    static const union { unsigned int a[4]; __m128 v; } s_tMask = { { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0 } };
    return s_tMask.v;
}

__forceinline __m128 Load3_14102AF00(const Vector3_140932EE0* p)
{
    return _mm_movelh_ps(_mm_loadl_pi(_mm_setzero_ps(), (const __m64*)p), _mm_and_ps(_mm_load_ss(&p->aValues[2]), Mask3_14102AF00()));
}

__forceinline __m128i Floor_14102AF00(__m128 v)
{
    __m128i n = _mm_cvttps_epi32(v);
    return _mm_add_epi32(_mm_castps_si128(_mm_cmplt_ps(v, _mm_cvtepi32_ps(n))), n);
}

__forceinline unsigned int Hash_14102AF00(CellKey_14102AF00 tKey)
{
    return ((unsigned int)tKey.y * 0x12740A5u) ^ ((unsigned int)tKey.z * 0x4F9FFB7u) ^ ((unsigned int)tKey.x * 0x466F45Du);
}

__forceinline int PointGrid_14102AF00::FindCell(const CellKey_14102AF00& tKey, unsigned int nMask) const
{
    unsigned int nHash = Hash_14102AF00(tKey);
    unsigned int nStep = 0;
    for (;;)
    {
        nHash &= nMask;
        const CellSlot_14102AF00* pSlot = &pSlots[nHash];
        if (pSlot->tKey == tKey)
            return pSlot->nCell;
        if (pSlot->nCell < 0)
            return -1;
        ++nStep;
        nHash += nStep;
    }
}

struct CellBound_14102AF00
{
    int x;
    int y;
    int z;
    int w;
};

struct CellRange_14102AF00
{
    CellKey_14102AF00 tKey;                 // 0x00
    int nUnused;                            // 0x0C
    CellBound_14102AF00 tLow;               // 0x10
    CellBound_14102AF00 tHigh;              // 0x20
};

struct Float4
{
    __m128 m;

    __forceinline Float4() {}
    __forceinline Float4(__m128 v) : m(v) {}
    __forceinline explicit Float4(float f) : m(_mm_set1_ps(f)) {}
    __forceinline Float4 Min(const Float4& v) const { return Float4(_mm_min_ps(m, v.m)); }
    __forceinline Float4 Max(const Float4& v) const { return Float4(_mm_max_ps(m, v.m)); }
};
__forceinline Float4 operator+(const Float4& a, const Float4& b) { return Float4(_mm_add_ps(a.m, b.m)); }
__forceinline Float4 operator-(const Float4& a, const Float4& b) { return Float4(_mm_sub_ps(a.m, b.m)); }
__forceinline Float4 operator*(const Float4& a, const Float4& b) { return Float4(_mm_mul_ps(a.m, b.m)); }
__forceinline Float4 LoadFloat4(const float* p) { return Float4(_mm_loadu_ps(p)); }
struct Int4
{
    __m128i m;

    __forceinline Int4(__m128i v) : m(v) {}
};
__forceinline Int4 FloorToInt(const Float4& v)
{
    const __m128i n = _mm_cvttps_epi32(v.m);
    return Int4(_mm_add_epi32(_mm_castps_si128(_mm_cmplt_ps(v.m, _mm_cvtepi32_ps(n))), n));
}
__forceinline void Store(CellBound_14102AF00* p, const Int4& n) { _mm_storeu_ps((float*)p, _mm_castsi128_ps(n.m)); }
__forceinline Float4 Clamp(const PointGrid_14102AF00* pGrid, const Float4& v) { return v.Max(LoadFloat4(pGrid->aMinimum)).Min(LoadFloat4(pGrid->aMaximum)); }
__forceinline Int4 ToCell(const PointGrid_14102AF00* pGrid, const Float4& v) { return FloorToInt(v.Max(LoadFloat4(pGrid->aMinimum)).Min(LoadFloat4(pGrid->aMaximum))); }
// 0x000000014102AF00
void sub_000000014102AF00(const PointGrid_14102AF00* pGrid, const Vector3_140932EE0* pPosition, float fRadius, Nearest_14102AF00* pNearest)
{
    if (pGrid->nPoints == 0 || !sub_0000000140932EE0(pPosition) || !IsFinite_14102AF00(fRadius) || fRadius == 0.0f)
        return;
    const unsigned int nMask = pGrid->nSlots - 1;
    const float fScale = pGrid->fInverseCellSize;
    const Float4 vScale(fScale);
    const Float4 vPosition(Load3_14102AF00(pPosition));
    const Float4 vCell = vScale * vPosition;
    const Float4 vRadius = Float4(fRadius) * vScale;
    CellRange_14102AF00 tRange;
    const Float4 vLow = Clamp(pGrid, vCell - vRadius);
    const Float4 vHigh = Clamp(pGrid, vRadius + vCell);
    Store(&tRange.tLow, FloorToInt(vLow));
    Store(&tRange.tHigh, FloorToInt(vHigh));
    for (tRange.tKey.z = tRange.tLow.z; tRange.tKey.z <= tRange.tHigh.z && tRange.tKey.z >= tRange.tLow.z; ++tRange.tKey.z)
    {
        for (tRange.tKey.y = tRange.tLow.y; tRange.tKey.y <= tRange.tHigh.y && tRange.tKey.y >= tRange.tLow.y; ++tRange.tKey.y)
        {
            for (tRange.tKey.x = tRange.tLow.x; tRange.tKey.x <= tRange.tHigh.x && tRange.tKey.x >= tRange.tLow.x; ++tRange.tKey.x)
            {
                int nCell = pGrid->FindCell(tRange.tKey, nMask);
                if (nCell < 0)
                    continue;
                const Cell_14102AF00& tCell = pGrid->pCells[(unsigned int)nCell];
                __m128 vBest = _mm_load_ss(&pNearest->fDistanceSq);
                const __m128 vMinimum2 = _mm_load_ss(&pNearest->fMinimumSq);
                const __m128* pPoint = tCell.pPoints;
                const unsigned int nPoints = tCell.nPoints;
                int nBest = pNearest->nPoint;
                for (unsigned int i = 0; i < nPoints; ++i, ++pPoint)
                {
                    __m128 v = _mm_sub_ps(_mm_and_ps(_mm_loadu_ps((const float*)pPoint), Mask3_14102AF00()), vPosition.m);
                    v = _mm_mul_ps(v, v);
                    __m128 vDistance = _mm_add_ss(_mm_add_ss(v, _mm_shuffle_ps(v, v, 0x55)), _mm_movehl_ps(v, v));
                    const bool bNearer = _mm_ucomigt_ss(vBest, vDistance) != 0;
                    const bool bOutside = _mm_ucomige_ss(vDistance, vMinimum2) != 0;
                    if (bNearer & bOutside)
                    {
                        if (_mm_ucomigt_ss(_mm_mul_ss(vBest, _mm_set_ss(0.75f)), vDistance))
                            pNearest->bCloser = true;
                        nBest = ((const int*)pPoint)[3];
                        vBest = vDistance;
                    }
                }
                _mm_store_ss(&pNearest->fDistanceSq, vBest);
                pNearest->nPoint = nBest;
            }
        }
    }
}
