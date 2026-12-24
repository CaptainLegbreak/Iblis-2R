// iblis: fp:fast
// Counts the points inside a radius of a position, one grid cell after the other:
// walks the grid cells the radius touches and looks each up in the hash of cells.
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

struct Vector3_1408C1670
{
    float aValues[3];
};

struct CellKey_140FA6C30
{
    int x;                                  // 0x00
    int y;                                  // 0x04
    int z;                                  // 0x08
};

__forceinline bool operator==(const CellKey_140FA6C30& a, const CellKey_140FA6C30& b)
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        if ((&a.x)[i] != (&b.x)[i])
            return false;
    }
    return true;
}

struct CellSlot_140FA6C30
{
    CellKey_140FA6C30 tKey;                 // 0x00
    int nCell;                              // 0x0C
};

struct Cell_140FA6C30
{
    const __m128* pPoints;                  // 0x00  the index of each point is its fourth component
    unsigned int nPoints;                   // 0x08
};

struct PointGrid_140FA6C30
{
    char unk0x00[0x4];
    float fInverseCellSize;                 // 0x04
    float aMinimum[4];                      // 0x08
    float aMaximum[4];                      // 0x18
    char unk0x28[0x30];
    const CellSlot_140FA6C30* pSlots;       // 0x58
    unsigned int nSlots;                    // 0x60
    unsigned int nPoints;                   // 0x64
    const Cell_140FA6C30* pCells;           // 0x68

    int FindCell(const CellKey_140FA6C30& tKey, unsigned int nMask) const;
};

__forceinline unsigned int FloatBits_140FA6C30(float f)
{
    return (unsigned int)_mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f)));
}

namespace {
// 0x0000000140776F10
__declspec(noinline) bool sub_0000000140776F10(float fValue)
{
    if (FloatBits_140FA6C30(fValue) == 0x7F800000)
        return false;
    if (FloatBits_140FA6C30(fValue) == 0xFF800000)
        return false;
    if ((FloatBits_140FA6C30(fValue) & 0x7FFFFFFF) > 0x7F800000)
        return false;
    return true;
}

// 0x00000001408C1670
__declspec(noinline) bool sub_00000001408C1670(const Vector3_1408C1670* pVector)
{
    unsigned int aMask[3];
    aMask[0] = (unsigned int)!sub_0000000140776F10(pVector->aValues[0]) - 1;
    aMask[1] = (unsigned int)!sub_0000000140776F10(pVector->aValues[1]) - 1;
    aMask[2] = (unsigned int)!sub_0000000140776F10(pVector->aValues[2]) - 1;
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (!aMask[i])
            return false;
    }
    return true;
}
}

__forceinline bool IsFinite_140FA6C30(float f)
{
    if (FloatBits_140FA6C30(f) == 0x7F800000)
        return false;
    if (FloatBits_140FA6C30(f) == 0xFF800000)
        return false;
    if ((FloatBits_140FA6C30(f) & 0x7FFFFFFF) > 0x7F800000)
        return false;
    return true;
}

__forceinline __m128 Mask3_140FA6C30()
{
    static const union { unsigned int a[4]; __m128 v; } s_tMask = { { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0 } };
    return s_tMask.v;
}

__forceinline __m128 Mask1_140FA6C30()
{
    static const union { unsigned int a[4]; __m128 v; } s_tMask = { { 0xFFFFFFFF, 0, 0, 0 } };
    return s_tMask.v;
}

__forceinline __m128 Load3_140FA6C30(const Vector3_1408C1670* p)
{
    return _mm_movelh_ps(_mm_loadl_pi(_mm_setzero_ps(), (const __m64*)p), _mm_and_ps(_mm_load_ss(&p->aValues[2]), Mask1_140FA6C30()));
}

__forceinline unsigned int Hash_140FA6C30(CellKey_140FA6C30 tKey)
{
    return ((unsigned int)tKey.y * 0x12740A5u) ^ ((unsigned int)tKey.z * 0x4F9FFB7u) ^ ((unsigned int)tKey.x * 0x466F45Du);
}

__forceinline int PointGrid_140FA6C30::FindCell(const CellKey_140FA6C30& tKey, unsigned int nMask) const
{
    unsigned int nHash = Hash_140FA6C30(tKey);
    nHash &= nMask;
    unsigned int nStep = 0;
    const CellSlot_140FA6C30* pSlot = &pSlots[nHash];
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

struct CellCorner_140F98CF0
{
    int x;
    int y;
    int z;
    int w;
};

struct Float4
{
    __m128 m;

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
__forceinline void Store(CellCorner_140F98CF0* p, const Int4& n) { _mm_storeu_ps((float*)p, _mm_castsi128_ps(n.m)); }
__forceinline Float4 Clamp(const PointGrid_140FA6C30* pGrid, const Float4& v) { return v.Max(LoadFloat4(pGrid->aMinimum)).Min(LoadFloat4(pGrid->aMaximum)); }

struct Points_140F98CF0
{
    const __m128* pPoints;                  // 0x00
    unsigned int nPoints;                   // 0x08

    Points_140F98CF0(const __m128* p, unsigned int n) : pPoints(p), nPoints(n) {}
};
struct Counter_140F98CF0
{
    float fRadiusSq;                        // 0x00
    unsigned int nCount;                    // 0x04
};
void sub_0000000140F95EC0(Counter_140F98CF0* pCounter, Float4 vPosition, const Points_140F98CF0& tPoints);   // 0x0000000140F95EC0
// Counts the points inside a radius of a position, one grid cell after the other.
// 0x0000000140F98CF0
void sub_0000000140F98CF0(const PointGrid_140FA6C30* pGrid, const Vector3_1408C1670* pPosition, float fRadius, Counter_140F98CF0* pCounter)
{
    if (pGrid->nPoints != 0 && sub_00000001408C1670(pPosition) && IsFinite_140FA6C30(fRadius) && fRadius != 0.0f)
    {
        const unsigned int nMask = pGrid->nSlots - 1;
        const Float4 vPosition(Load3_140FA6C30(pPosition));
        const Float4 vCell = Float4(_mm_load1_ps(&pGrid->fInverseCellSize)) * vPosition;
        const Float4 vRadius(pGrid->fInverseCellSize * fRadius);
        CellKey_140FA6C30 tKey;
        CellCorner_140F98CF0 tLow;
        CellCorner_140F98CF0 tHigh;
        const Float4 vLow = Clamp(pGrid, vCell - vRadius);
        const Float4 vHigh = Clamp(pGrid, vRadius + vCell);
        Store(&tLow, FloorToInt(vLow));
        Store(&tHigh, FloorToInt(vHigh));
        for (tKey.z = tLow.z; tKey.z <= tHigh.z && tKey.z >= tLow.z; ++tKey.z)
        {
            for (tKey.y = tLow.y; tKey.y <= tHigh.y && tKey.y >= tLow.y; ++tKey.y)
            {
                for (tKey.x = tLow.x; tKey.x <= tHigh.x && tKey.x >= tLow.x; ++tKey.x)
                {
                    int nCell = pGrid->FindCell(tKey, nMask);
                    if (nCell < 0)
                        continue;
                    const Cell_140FA6C30& tCell = pGrid->pCells[(unsigned int)nCell];
                    sub_0000000140F95EC0(pCounter, vPosition, Points_140F98CF0(tCell.pPoints, tCell.nPoints));
                }
            }
        }
    }
}
