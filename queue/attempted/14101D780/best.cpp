// Hands every point inside a radius of a position to a sink, 64 at a time: walks the grid cells the radius touches and
// looks each up in the hash of cells.
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include <immintrin.h>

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

    const CellSlot_14102AF00* FindCell(const CellKey_14102AF00& tKey, unsigned int nMask) const;
};

struct Vec_14101D780
{
    float n;
};
struct V3
{
    float x;
    float y;
    float z;
};
extern const __m128 g_00000001416CEA90;   // 0x00000001416CEA90  infinity, four times
extern const __m128 g_00000001416CEAA0;   // 0x00000001416CEAA0  0.5, four times
extern const __m128 g_00000001418247D0;   // 0x00000001418247D0
V3* sub_0000000141022680(V3* p);   // 0x0000000141022680

// An index into an array; the shared invalid one means "none".
struct Index_14101D780
{
    int nValue;
};
extern Index_14101D780 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

// Where an element lives: which storage, and its place there.
struct Place_14101D780
{
    unsigned int nPacked;

    unsigned int GetElement() const { return nPacked & 0xFFFF; }
    unsigned int GetStorage() const { return nPacked >> 16; }
};

struct Slot_14101D780
{
    unsigned int n00;                       // 0x00
    Place_14101D780 tPlace;                 // 0x04
};

struct Handles_14101D780
{
    char aPad00[0x28];
    Slot_14101D780** ppPages;               // 0x28: 128 slots each

    inline const Place_14101D780& Find(unsigned int nHandle) const { return ppPages[nHandle >> 7][nHandle & 0x7F].tPlace; }
};

template<class T>
struct View_14101D780
{
    const char* pData;
    unsigned int nStride;

    inline View_14101D780() : pData(nullptr), nStride(0) {}
    inline View_14101D780(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {}
    inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }
};

__forceinline bool IsStrideOk(unsigned int n, unsigned int nSize) { return !n || n >= nSize; }

struct Stream_14101D780
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    void* p10;                              // 0x10

    template<class T>
    inline View_14101D780<T> As() const
    {
        if (pData && IsStrideOk(nStride, sizeof(T)) && nCount)
            return View_14101D780<T>(pData, nCount, nStride);
        return View_14101D780<T>();
    }
};

struct Storage_14101D780
{
    char aPad00[0x28];
    Stream_14101D780* pStreams;             // 0x28
};

struct Storages_14101D780
{
    char aPad00[0x38];
    Storage_14101D780** ppStorages;         // 0x38

    template<class T>
    inline View_14101D780<T> GetStream(int nStorage, Index_14101D780 tStream) const
    {
        if (tStream.nValue != g_0000000141D38140.nValue)
            return ppStorages[nStorage]->pStreams[(unsigned int)tStream.nValue].template As<T>();
        return View_14101D780<T>();
    }
};

struct Decoded_14101D780 { unsigned int nElement; unsigned int nStorage; };
inline Decoded_14101D780 Decode(const Place_14101D780& p) { return Decoded_14101D780{p.GetElement(), p.GetStorage()}; }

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

struct CellCorner_14101D780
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
__forceinline void Store3(V3* p, __m128 v)
{
    _mm_storel_pi((__m64*)p, v);
    _mm_store_ss(&p->z, _mm_movehl_ps(v, v));
}
__forceinline Float4 Load3(const V3* p) { return Float4(_mm_movelh_ps(_mm_loadl_pi(_mm_setzero_ps(), (const __m64*)p), _mm_load_ss(&p->z))); }
// One over the square root, from the estimate and one Newton step; 0 and infinity keep the estimate's own result.
__forceinline Float4 InverseSqrt(const Float4& v)
{
    const __m128 vEstimate = _mm_rsqrt_ps(v.m);
    const __m128 vUsable = _mm_and_ps(_mm_cmp_ps(v.m, g_00000001416CEA90, _CMP_NEQ_UQ), _mm_cmp_ps(v.m, _mm_setzero_ps(), _CMP_NEQ_UQ));
    const __m128 vRaw = _mm_mul_ps(_mm_mul_ps(v.m, vEstimate), vEstimate);
    const __m128 vProduct = _mm_and_ps(vUsable, vRaw);
    return Float4(_mm_mul_ps(_mm_sub_ps(_mm_set1_ps(3.0f), vProduct), _mm_mul_ps(vEstimate, g_00000001416CEAA0)));
}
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
__forceinline void Store(CellCorner_14101D780* p, const Int4& n) { _mm_storeu_ps((float*)p, _mm_castsi128_ps(n.m)); }
__forceinline Float4 Clamp(const PointGrid_14102AF00* pGrid, const Float4& v) { return v.Max(LoadFloat4(pGrid->aMinimum)).Min(LoadFloat4(pGrid->aMaximum)); }

struct Directions_14101D780
{
    float fRadiusSq;                        // 0x00
    V3 tTotal;                              // 0x04
    int nTotal;                             // 0x10
    const Handles_14101D780* pRefs;         // 0x18
    const Storages_14101D780* pSource;      // 0x20
    Index_14101D780 tStream;                // 0x28

    __forceinline void Finish()
    {
        if (nTotal == 0)
        {
            V3 tDefault;
            tTotal = *sub_0000000141022680(&tDefault);
        }
    }
};
// Adds up the directions away from every point inside a radius of a position, weighted by its value.
// 0x000000014101D780
void sub_000000014101D780(const PointGrid_14102AF00* pGrid, const Vector3_140932EE0* pPosition, float fRadius, Directions_14101D780* pSink)
{
    if (pGrid->nPoints == 0)
    {
        pSink->Finish();
        return;
    }
    if (!sub_0000000140932EE0(pPosition) || !IsFinite_14102AF00(fRadius) || fRadius == 0.0f)
    {
        pSink->Finish();
        return;
    }
    {
        const float fScale = pGrid->fInverseCellSize;
        const unsigned int nMask = pGrid->nSlots - 1;
        const Float4 vPosition(Load3_14102AF00(pPosition));
        const Float4 vCell = Float4(_mm_load1_ps(&pGrid->fInverseCellSize)) * vPosition;
        const Float4 vRadius(fScale * fRadius);
        CellKey_14102AF00 tKey;
        CellCorner_14101D780 tLow;
        CellCorner_14101D780 tHigh;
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
                    const __m128* pPoint = tCell.pPoints;
                    const unsigned int nPoints = tCell.nPoints;
                    const __m128 vRadiusSq = _mm_load_ss(&pSink->fRadiusSq);
                    const __m128 vTiny = g_00000001418247D0;
                    Float4 vTotal = Load3(&pSink->tTotal);
                    int nTotal = pSink->nTotal;
                    for (unsigned int i = 0; i != nPoints; ++i, ++pPoint)
                    {
                        const Float4 vOffset = vPosition - Float4(*pPoint);
                        const Float4 vSquares = vOffset * vOffset;
                        const Float4 vSquare(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(vSquares.m, vSquares.m, 0), _mm_shuffle_ps(vSquares.m, vSquares.m, 0x55)), _mm_shuffle_ps(vSquares.m, vSquares.m, 0xAA)));
                        if (_mm_ucomigt_ss(vRadiusSq, vSquare.m))
                        {
                            const unsigned int nPoint = ((const unsigned int*)pPoint)[3];
                            const Decoded_14101D780 t = Decode(pSink->pRefs->Find(nPoint));
                            const unsigned int nElement = t.nElement;
                            const unsigned int nStorage = t.nStorage;
                            const Float4 vDirection(_mm_and_ps((InverseSqrt(vSquare) * vOffset).m, _mm_cmplt_ps(vTiny, vSquare.m)));
                            const View_14101D780<Vec_14101D780> tView = pSink->pSource->GetStream<Vec_14101D780>(nStorage, pSink->tStream);
                            vTotal = vTotal + vDirection * Float4(_mm_load1_ps(&tView[nElement].n));
                            ++nTotal;
                        }
                    }
                    Store3(&pSink->tTotal, vTotal.m);
                    pSink->nTotal = nTotal;
                }
            }
        }
    }
    pSink->Finish();
}
