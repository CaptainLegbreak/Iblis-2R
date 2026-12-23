// iblis: fp:fast
// Hands every point inside a radius of a position to a sink, 64 at a time: walks the grid cells the radius touches and
// looks each up in the hash of cells.
#include <intrin.h>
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
    const CellSlot_14102AF00* FindCell(const CellKey_14102AF00& tKey, unsigned int nMask) const;
};

struct Counter_14101D2E0
{
    float fInnerSq;                         // 0x00
    float fOuterSq;                         // 0x04
    unsigned int nCount;                    // 0x08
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

__forceinline const CellSlot_14102AF00* PointGrid_14102AF00::FindCell(const CellKey_14102AF00& tKey, unsigned int nMask) const
{
    unsigned int nHash = Hash_14102AF00(tKey);
    nHash &= nMask;
    unsigned int nStep = 0;
    const CellSlot_14102AF00* pSlot = &pSlots[nHash];
    while (!(pSlot->tKey == tKey))
    {
        if (pSlot->nCell < 0)
            return nullptr;
        ++nStep;
        nHash += nStep;
        nHash &= nMask;
        pSlot = &pSlots[nHash];
    }
    if (pSlot->nCell < 0)
        return nullptr;
    return pSlot;
}

struct CellBound_14102AF00
{
    int x; int y; int z; int w;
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
// 0x000000014101D2E0
void sub_000000014101D2E0(const PointGrid_14102AF00* pGrid, const Vector3_140932EE0* pPosition, float fRadius, Counter_14101D2E0* pCounter)
{
    if (pGrid->nPoints != 0 && sub_0000000140932EE0(pPosition) && IsFinite_14102AF00(fRadius) && fRadius != 0.0f)
    {
        const float fScale = pGrid->fInverseCellSize;
        const unsigned int nMask = pGrid->nSlots - 1;
        const Float4 vPosition(Load3_14102AF00(pPosition));
        const Float4 vCell = Float4(_mm_load1_ps(&pGrid->fInverseCellSize)) * vPosition;
        const Float4 vRadius(pGrid->fInverseCellSize * fRadius);
        CellKey_14102AF00 tKey;
        CellBound_14102AF00 tLow;
        CellBound_14102AF00 tHigh;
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
                    const CellSlot_14102AF00* pSlot = pGrid->FindCell(tKey, nMask);
                    if (!pSlot)
                        continue;
                    const int nCell = pSlot->nCell;
                    const Cell_14102AF00& tCell = pGrid->pCells[(unsigned int)nCell];
                    const __m128 vInnerSq = _mm_load1_ps(&pCounter->fInnerSq);
                    const __m128 vOuterSq = _mm_load1_ps(&pCounter->fOuterSq);
                    const __m128 vCenter = vPosition.m;
                    const __m128 vX = _mm_shuffle_ps(vCenter, vCenter, 0);
                    const __m128 vY = _mm_shuffle_ps(vCenter, vCenter, 0x55);
                    const __m128 vZ = _mm_shuffle_ps(vCenter, vCenter, 0xAA);
                    __m128i vCount = _mm_castps_si128(_mm_setzero_ps());
                    const __m128* pPoint = tCell.pPoints;
                    const __m128* const pEnd = pPoint + tCell.nPoints;
                    const __m128* const pEnd4 = pEnd - 4;
                    while (pPoint <= pEnd4)
                    {
                        const __m128i n0 = _mm_castps_si128(_mm_load_ps((const float*)&pPoint[0]));
                        const __m128i n1 = _mm_load_si128((const __m128i*)&pPoint[1]);
                        const __m128i n2 = _mm_castps_si128(_mm_load_ps((const float*)&pPoint[2]));
                        const __m128i n3 = _mm_load_si128((const __m128i*)&pPoint[3]);
                        const __m128 vLow01 = _mm_castsi128_ps(_mm_unpacklo_epi32(n0, n1));
                        const __m128 vHigh01 = _mm_castsi128_ps(_mm_unpackhi_epi32(n0, n1));
                        const __m128 vLow23 = _mm_castsi128_ps(_mm_unpacklo_epi32(n2, n3));
                        const __m128 vHigh23 = _mm_castsi128_ps(_mm_unpackhi_epi32(n2, n3));
                        const __m128 vDX = _mm_sub_ps(_mm_movelh_ps(vLow01, vLow23), vX);
                        const __m128 vDY = _mm_sub_ps(_mm_movehl_ps(vLow23, vLow01), vY);
                        const __m128 vDZ = _mm_sub_ps(_mm_movelh_ps(vHigh01, vHigh23), vZ);
                        const __m128 vDistanceSq = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vDX, vDX), _mm_mul_ps(vDY, vDY)), _mm_mul_ps(vDZ, vDZ));
                        vCount = _mm_sub_epi32(vCount, _mm_castps_si128(_mm_and_ps(_mm_cmplt_ps(vDistanceSq, vOuterSq), _mm_cmpge_ps(vDistanceSq, vInnerSq))));
                        pPoint += 4;
                    }
                    unsigned int nCount = _mm_cvtsi128_si32(vCount) + (_mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(vCount), _mm_castsi128_ps(vCount), 0x55))) + (_mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(vCount), _mm_castsi128_ps(vCount), 0xAA))) + _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(vCount), _mm_castsi128_ps(vCount), 0xFF)))));
                    while (pPoint < pEnd)
                    {
                        __m128 v = _mm_sub_ps(_mm_and_ps(Mask3_14102AF00(), *pPoint), vPosition.m);
                        v = _mm_mul_ps(v, v);
                        const __m128 vDistanceSq = _mm_add_ss(_mm_add_ss(v, _mm_shuffle_ps(v, v, 0x55)), _mm_movehl_ps(v, v));
                        nCount -= _mm_cvtsi128_si32(_mm_castps_si128(_mm_and_ps(_mm_cmplt_ss(vDistanceSq, vOuterSq), _mm_cmpge_ss(vDistanceSq, vInnerSq))));
                        ++pPoint;
                    }
                    pCounter->nCount += nCount;
                }
            }
        }
    }
}
