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
    const int* p = &a.x;
    const int* q = &b.x;
    for (unsigned int i = 0; i < 3; ++i, ++p, ++q)
    {
        if (*p != *q)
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

    int FindCell(const CellKey_14102AF00& tKey, unsigned int nMask) const;
};

struct Vec_14102FB40
{
    float a[1];
};
extern float g_0000000142068548;   // 0x0000000142068548

// 0x000000014102A520
static __declspec(noinline) float* sub_000000014102A520(float* pResult)
{
    *pResult = g_0000000142068548;
    return pResult;
}
__forceinline Vec_14102FB40 Default()
{
    Vec_14102FB40 t;
    return *(const Vec_14102FB40*)sub_000000014102A520((float*)&t);
}

// An index into an array; the shared invalid one means "none".
struct Index_14102FB40
{
    int nValue;
};
extern Index_14102FB40 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

// Where an element lives: which storage, and its place there.
struct Place_14102FB40
{
    unsigned int nPacked;

    unsigned int GetElement() const { return nPacked & 0xFFFF; }
    unsigned int GetStorage() const { return nPacked >> 16; }
};

struct Slot_14102FB40
{
    unsigned int n00;                       // 0x00
    Place_14102FB40 tPlace;                 // 0x04
};

struct Handles_14102FB40
{
    char aPad00[0x28];
    Slot_14102FB40** ppPages;               // 0x28: 128 slots each

    inline const Place_14102FB40& Find(unsigned int nHandle) const { return ppPages[nHandle >> 7][nHandle & 0x7F].tPlace; }
};

template<class T>
struct View_14102FB40
{
    const char* pData;
    unsigned int nStride;

    inline View_14102FB40() : pData(nullptr), nStride(0) {}
    inline View_14102FB40(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {}
    inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }
};

__forceinline bool IsStrideOk(unsigned int n, unsigned int nSize) { return !n || n >= nSize; }

struct Stream_14102FB40
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    void* p10;                              // 0x10

    template<class T>
    inline View_14102FB40<T> As() const
    {
        if (pData && IsStrideOk(nStride, sizeof(T)) && nCount)
            return View_14102FB40<T>(pData, nCount, nStride);
        return View_14102FB40<T>();
    }
};

struct Storage_14102FB40
{
    char aPad00[0x28];
    Stream_14102FB40* pStreams;             // 0x28
};

struct Storages_14102FB40
{
    char aPad00[0x38];
    Storage_14102FB40** ppStorages;         // 0x38

    template<class T>
    inline View_14102FB40<T> GetStream(int nStorage, Index_14102FB40 tStream) const
    {
        if (tStream.nValue != g_0000000141D38140.nValue)
            return ppStorages[nStorage]->pStreams[(unsigned int)tStream.nValue].template As<T>();
        return View_14102FB40<T>();
    }
};

struct Decoded_14102FB40 { unsigned int nElement; unsigned int nStorage; };
inline Decoded_14102FB40 Decode(const Place_14102FB40& p) { return Decoded_14102FB40{p.GetElement(), p.GetStorage()}; }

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

struct CellCorner_14102FB40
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
__forceinline void Store(CellCorner_14102FB40* p, const Int4& n) { _mm_storeu_ps((float*)p, _mm_castsi128_ps(n.m)); }
__forceinline Float4 Clamp(const PointGrid_14102AF00* pGrid, const Float4& v) { return v.Max(LoadFloat4(pGrid->aMinimum)).Min(LoadFloat4(pGrid->aMaximum)); }

struct Weighted_14102FB40
{
    float fRadiusSq;                        // 0x00
    float fScale;                           // 0x04
    Vec_14102FB40 tTotal;                   // 0x08
    Vec_14102FB40 tAverage;                 // 0x0C
    float fWeight;                          // 0x10
    int nTotal;                             // 0x14
    const Handles_14102FB40* pRefs;         // 0x18
    char unk0x20[0x10];
    const Storages_14102FB40* pSource;      // 0x30
    Index_14102FB40 tStream;                // 0x38
    char unk0x3C[4];
    Vec_14102FB40* pValues;                 // 0x40
    float* pDistances;                      // 0x48
    unsigned int nPending;                  // 0x50

    void Flush(unsigned int nPending);   // 0x0000000141033770

    __forceinline void Finish()
    {
        if (nPending != 0)
        {
            Flush(nPending);
            nPending = 0;
        }
        if (fWeight != 0.0f)
        {
            tAverage.a[0] = tTotal.a[0] / fWeight;
        }
        else
        {
            tAverage = Default();
            if (nTotal == 0)
                tTotal = Default();
        }
    }
};
// Averages the value of every point inside a radius of a position, weighted by a curve over the distance, 64 at a time.
// 0x000000014102FB40
void sub_000000014102FB40(const PointGrid_14102AF00* pGrid, const Vector3_140932EE0* pPosition, float fRadius, Weighted_14102FB40* pSink)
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
        const unsigned int nMask = pGrid->nSlots - 1;
        const Float4 vPosition(Load3_14102AF00(pPosition));
        const Float4 vCell = Float4(_mm_load1_ps(&pGrid->fInverseCellSize)) * vPosition;
        const Float4 vRadius(pGrid->fInverseCellSize * fRadius);
        CellKey_14102AF00 tKey;
        CellCorner_14102FB40 tLow;
        CellCorner_14102FB40 tHigh;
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
                    const int nCell = pGrid->FindCell(tKey, nMask);
                    if (nCell < 0)
                        continue;
                    const Cell_14102AF00& tCell = pGrid->pCells[(unsigned int)nCell];
                    const __m128* pPoint = tCell.pPoints;
                    const unsigned int nPoints = tCell.nPoints;
                    const __m128 vRadiusSq = _mm_load_ss(&pSink->fRadiusSq);
                    unsigned int nPending = pSink->nPending;
                    for (unsigned int i = 0; i != nPoints; ++i, ++pPoint)
                    {
                        __m128 v = _mm_loadu_ps((const float*)pPoint);
                        v = _mm_and_ps(v, Mask3_14102AF00());
                        v = _mm_sub_ps(v, vPosition.m);
                        v = _mm_mul_ps(v, v);
                        const __m128 vDistance = _mm_add_ss(_mm_add_ss(v, _mm_shuffle_ps(v, v, 0x55)), _mm_movehl_ps(v, v));
                        if (_mm_ucomigt_ss(vRadiusSq, vDistance))
                        {
                            const unsigned int nPoint = ((const unsigned int*)pPoint)[3];
                            const Decoded_14102FB40 t = Decode(pSink->pRefs->Find(nPoint));
                            const unsigned int nElement = t.nElement;
                            const unsigned int nStorage = t.nStorage;
                            const View_14102FB40<Vec_14102FB40> tView = pSink->pSource->GetStream<Vec_14102FB40>(nStorage, pSink->tStream);
                            const __m128 vFirst = _mm_load_ss(&pSink->fScale);
                            const __m128 vScale = _mm_shuffle_ps(vFirst, vFirst, 0);
                            Vec_14102FB40* const pValues = pSink->pValues;
                            const Vec_14102FB40 tValue = tView[nElement];
                            const size_t n = nPending;
                            ++nPending;
                            pValues[n] = tValue;
                            pSink->pDistances[n] = _mm_cvtss_f32(_mm_mul_ss(_mm_sqrt_ss(vDistance), _mm_shuffle_ps(_mm_set_ss(_mm_cvtss_f32(vScale)), _mm_set_ss(_mm_cvtss_f32(vScale)), 0)));
                            if (nPending >= 0x40)
                            {
                                pSink->Flush(nPending);
                                nPending = 0;
                            }
                        }
                    }
                    pSink->nPending = nPending;
                }
            }
        }
    }
    pSink->Finish();
}
