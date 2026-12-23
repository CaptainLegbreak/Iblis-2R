// iblis: fp:fast
// Finds the point nearest to a position inside a radius and outside a minimum distance: walks the grid cells the radius touches, looks each
// up in the hash of cells and compares its points.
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

struct Index_14102AF00
{
    int nValue;
};

struct Point_14102AF00
{
    float aPosition[3];                     // 0x00
    Index_14102AF00 tIndex;                 // 0x0C
};

struct Cell_14102AF00
{
    const Point_14102AF00* pPoints;         // 0x00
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
    float fDistanceSq;
    Index_14102AF00 tPoint;
    bool bCloser;                           // a point came more than a quarter closer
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

__forceinline __m128 Mask1_14102AF00()
{
    static const union { unsigned int a[4]; __m128 v; } s_tMask = { { 0xFFFFFFFF, 0, 0, 0 } };
    return s_tMask.v;
}

__forceinline __m128 Load3_14102AF00(const Vector3_140932EE0* p)
{
    return _mm_movelh_ps(_mm_loadl_pi(_mm_setzero_ps(), (const __m64*)p), _mm_and_ps(_mm_load_ss(&p->aValues[2]), Mask1_14102AF00()));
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
    nHash &= nMask;
    unsigned int nStep = 0;
    const CellSlot_14102AF00* pSlot = &pSlots[nHash];
    while (!(pSlot->tKey == tKey))
    {
        if (pSlot->nCell < 0)
            return -1;
        ++nStep;
        nHash += nStep;
        nHash &= nMask;
        pSlot = &pSlots[nHash];
    }
    return pSlot->nCell;
}

struct CellBound_14102AF00
{
    int a[4];
    __forceinline int operator[](int i) const { return a[i]; }
};

struct CellRange_14102AF00
{
    CellKey_14102AF00 tKey;                 // 0x00
    int nUnused;                            // 0x0C
    CellBound_14102AF00 tLow;               // 0x10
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
struct Float1
{
    __m128 m;

    __forceinline Float1() {}
    __forceinline Float1(__m128 v) : m(v) {}
    __forceinline explicit Float1(float f) : m(_mm_set_ss(f)) {}
};
__forceinline bool operator<(const Float1& a, const Float1& b) { return _mm_ucomilt_ss(a.m, b.m) != 0; }
__forceinline bool operator<=(const Float1& a, const Float1& b) { return _mm_ucomile_ss(a.m, b.m) != 0; }
__forceinline bool operator>(const Float1& a, const Float1& b) { return _mm_ucomigt_ss(a.m, b.m) != 0; }
__forceinline bool operator>=(const Float1& a, const Float1& b) { return _mm_ucomige_ss(a.m, b.m) != 0; }
__forceinline Float1 operator*(const Float1& a, const Float1& b) { return Float1(_mm_mul_ss(a.m, b.m)); }
__forceinline Float1 operator+(const Float1& a, const Float1& b) { return Float1(_mm_add_ss(a.m, b.m)); }
__forceinline Float1 LoadFloat1(const float* p) { return Float1(_mm_load_ss(p)); }
__forceinline void Store(float* p, const Float1& v) { _mm_store_ss(p, v.m); }
__forceinline Float1 LengthSq(const Float4& a)
{
    const Float4 v = a * a;
    return Float1(v.m) + Float1(_mm_shuffle_ps(v.m, v.m, 0x55)) + Float1(_mm_movehl_ps(v.m, v.m));
}
__forceinline Float4 LoadPoint(const Point_14102AF00* p) { return Float4(_mm_and_ps(_mm_loadu_ps(p->aPosition), Mask3_14102AF00())); }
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
    if (pGrid->nPoints != 0 && sub_0000000140932EE0(pPosition) && IsFinite_14102AF00(fRadius) && fRadius != 0.0f)
    {
        const unsigned int nMask = pGrid->nSlots - 1;
        const Float4 vPosition(Load3_14102AF00(pPosition));
        const Float4 vCell = Float4(_mm_load1_ps(&pGrid->fInverseCellSize)) * vPosition;
        const Float4 vRadius(pGrid->fInverseCellSize * fRadius);
        CellRange_14102AF00 tRange;
        CellBound_14102AF00 tHigh;
        const Float4 vLow = Clamp(pGrid, vCell - vRadius);
        const Float4 vHigh = Clamp(pGrid, vRadius + vCell);
        Store(&tRange.tLow, FloorToInt(vLow));
        Store(&tHigh, FloorToInt(vHigh));
        for (tRange.tKey.z = tRange.tLow[2]; tRange.tKey.z <= tHigh[2] && tRange.tKey.z >= tRange.tLow[2]; ++tRange.tKey.z)
        {
            for (tRange.tKey.y = tRange.tLow[1]; tRange.tKey.y <= tHigh[1] && tRange.tKey.y >= tRange.tLow[1]; ++tRange.tKey.y)
            {
                for (tRange.tKey.x = tRange.tLow[0]; tRange.tKey.x <= tHigh[0] && tRange.tKey.x >= tRange.tLow[0]; ++tRange.tKey.x)
                {
                    int nCell = pGrid->FindCell(tRange.tKey, nMask);
                    if (nCell < 0)
                        continue;
                    const Cell_14102AF00& tCell = pGrid->pCells[(unsigned int)nCell];
                    Float1 vBest = LoadFloat1(&pNearest->fDistanceSq);
                    const Float1 vMinimum = LoadFloat1(&pNearest->fMinimumSq);
                    const Point_14102AF00* pPoint = tCell.pPoints;
                    const unsigned int nPoints = tCell.nPoints;
                    Index_14102AF00 tBest = pNearest->tPoint;
                    for (unsigned int i = 0; i < nPoints; ++i, ++pPoint)
                    {
                        const Float1 vDistance = LengthSq(LoadPoint(pPoint) - vPosition);
                        if ((vDistance < vBest) & (vMinimum <= vDistance))
                        {
                            if (vBest * Float1(0.75f) > vDistance)
                                pNearest->bCloser = true;
                            tBest = pPoint->tIndex;
                            vBest = vDistance;
                        }
                    }
                    Store(&pNearest->fDistanceSq, vBest);
                    pNearest->tPoint = tBest;
                }
            }
        }
    }
}
