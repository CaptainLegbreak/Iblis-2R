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
    int FindCell(const CellKey_14102AF00& tKey, unsigned int nMask) const;
};

struct Vec_1410310C0
{
    union { float a[2]; long long n; };

    Vec_1410310C0() {}
    Vec_1410310C0(const Vec_1410310C0& t) : n(t.n) {}
    Vec_1410310C0& operator=(const Vec_1410310C0& t) { n = t.n; return *this; }
};
// An index into an array; the shared invalid one means "none".
struct Index_1410310C0
{
    int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// Where an element lives: which storage, and its place there.
struct Place_1410310C0
{
    unsigned int nPacked;

    unsigned int GetElement() const { return nPacked & 0xFFFF; }
    unsigned int GetStorage() const { return nPacked >> 16; }
};

struct Slot_1410310C0
{
    unsigned int n00;                       // 0x00
    Place_1410310C0 tPlace;                 // 0x04
};

struct Handles_1410310C0
{
    char aPad00[0x28];
    Slot_1410310C0** ppPages;               // 0x28: 128 slots each

    inline const Place_1410310C0& Find(unsigned int nHandle) const { return ppPages[nHandle >> 7][nHandle & 0x7F].tPlace; }
};

template<class T>
struct View_1410310C0
{
    const char* pData;
    unsigned int nStride;

    inline View_1410310C0() : pData(nullptr), nStride(0) {}
    inline View_1410310C0(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {}
    inline T operator[](unsigned int nIndex) const { return *(const T*)(pData + nStride * nIndex); }
};

__forceinline bool IsStrideOk(unsigned int n, unsigned int nSize) { return !n || n >= nSize; }
struct Stream_1410310C0
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    void* p10;                              // 0x10

    template<class T>
    inline View_1410310C0<T> As() const
    {
        if (pData && IsStrideOk(nStride, sizeof(T)) && nCount)
            return View_1410310C0<T>(pData, nCount, nStride);
        return View_1410310C0<T>();
    }
};

struct Storage_1410310C0
{
    char aPad00[0x28];
    Stream_1410310C0* pStreams;             // 0x28
};

struct Storages_1410310C0
{
    char aPad00[0x38];
    Storage_1410310C0** ppStorages;         // 0x38

    template<class T>
    inline View_1410310C0<T> GetStream(int nStorage, Index_1410310C0 tStream) const
    {
        if (tStream.nValue != g_0000000141D38140)
            return ppStorages[nStorage]->pStreams[(unsigned int)tStream.nValue].template As<T>();
        return View_1410310C0<T>();
    }
};

struct Decoded_1410310C0 { unsigned int nElement; unsigned int nStorage; };
inline Decoded_1410310C0 Decode(const Place_1410310C0& p) { return Decoded_1410310C0{p.GetElement(), p.GetStorage()}; }


struct Object_1410322D0
{
    float fRadiusSq;                        // 0x00
    float fScale;                           // 0x04
    char unk0x08[0x18];
    const Handles_1410310C0* pRefs;         // 0x20
    char unk0x38[0x10];
    const Storages_1410310C0* pSource;      // 0x38
    Index_1410310C0 tStream;                // 0x40
    char unk0x54[4];
    Vec_1410310C0* pPositions;              // 0x48
    float* pDistances;                      // 0x50
    unsigned int nPending;                  // 0x58

    __forceinline void Add(const Vec_1410310C0& tPosition, __m128 vDistanceSq, unsigned int& nPending)
    {
        // The distance is worked out on splatted values; only the first lane is stored.
        const __m128 vFirst = _mm_load_ss(&fScale);
        const __m128 vScale = _mm_shuffle_ps(vFirst, vFirst, 0);
        const size_t n = nPending;
        pPositions[n] = tPosition;
        nPending = (unsigned int)n + 1;
        pDistances[n] = _mm_cvtss_f32(_mm_mul_ss(_mm_sqrt_ss(_mm_shuffle_ps(vDistanceSq, vDistanceSq, 0)), vFirst));
    }
};
void sub_0000000141032F50(Object_1410322D0* pObject, int nPending);   // 0x0000000141032F50
void sub_00000001410322D0(Object_1410322D0* pObject);   // 0x00000001410322D0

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
};

struct CellRange_14102AF00
{
    CellKey_14102AF00 tKey;                 // 0x00
    int nUnused;                            // 0x0C
    CellBound_14102AF00 tHigh;              // 0x10
    CellBound_14102AF00 tLow;               // 0x20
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
// 0x00000001410310C0
void sub_00000001410310C0(const PointGrid_14102AF00* pGrid, const Vector3_140932EE0* pPosition, float fRadius, Object_1410322D0* pSink)
{
    if (pGrid->nPoints != 0 && sub_0000000140932EE0(pPosition) && IsFinite_14102AF00(fRadius) && fRadius != 0.0f)
    {
        const float fScale = pGrid->fInverseCellSize;
        const unsigned int nMask = pGrid->nSlots - 1;
        const Float4 vPosition(Load3_14102AF00(pPosition));
        const Float4 vCell = Float4(_mm_load1_ps(&pGrid->fInverseCellSize)) * vPosition;
        const Float4 vRadius(pGrid->fInverseCellSize * fRadius);
        CellRange_14102AF00 tRange;
        const Float4 vLow = Clamp(pGrid, vCell - vRadius);
        const Float4 vHigh = Clamp(pGrid, vRadius + vCell);
        Store(&tRange.tLow, FloorToInt(vLow));
        Store(&tRange.tHigh, FloorToInt(vHigh));
        for (tRange.tKey.z = tRange.tLow.a[2]; tRange.tKey.z <= tRange.tHigh.a[2] && tRange.tKey.z >= tRange.tLow.a[2]; ++tRange.tKey.z)
        {
            for (tRange.tKey.y = tRange.tLow.a[1]; tRange.tKey.y <= tRange.tHigh.a[1] && tRange.tKey.y >= tRange.tLow.a[1]; ++tRange.tKey.y)
            {
                for (tRange.tKey.x = tRange.tLow.a[0]; tRange.tKey.x <= tRange.tHigh.a[0] && tRange.tKey.x >= tRange.tLow.a[0]; ++tRange.tKey.x)
                {
                    int nCell = pGrid->FindCell(tRange.tKey, nMask);
                    if (nCell < 0)
                        continue;
                    const Cell_14102AF00& tCell = pGrid->pCells[(unsigned int)nCell];
                    const __m128 vRadiusSq = _mm_load_ss(&pSink->fRadiusSq);
                    unsigned int nPending = pSink->nPending;
                    const __m128* pPoint = tCell.pPoints;
                    const unsigned int nPoints = tCell.nPoints;
                    for (unsigned int i = 0; i < nPoints; ++i, ++pPoint)
                    {
                        __m128 v = _mm_sub_ps(_mm_and_ps(_mm_loadu_ps((const float*)pPoint), Mask3_14102AF00()), vPosition.m);
                        v = _mm_mul_ps(v, v);
                        const __m128 vDistance = _mm_add_ss(_mm_add_ss(v, _mm_shuffle_ps(v, v, 0x55)), _mm_movehl_ps(v, v));
                        if (_mm_ucomigt_ss(vRadiusSq, vDistance))
                        {
                            const unsigned int nPoint = ((const unsigned int*)pPoint)[3];
                            const Decoded_1410310C0 t = Decode(pSink->pRefs->Find(nPoint));
                            const unsigned int nElement = t.nElement;
                            const unsigned int nStorage = t.nStorage;
                            const View_1410310C0<Vec_1410310C0> tView = pSink->pSource->GetStream<Vec_1410310C0>(nStorage, pSink->tStream);
                            pSink->Add(tView[nElement], vDistance, nPending);
                            if (nPending >= 0x40)
                            {
                                sub_0000000141032F50(pSink, nPending);
                                nPending = 0;
                            }
                        }
                    }
                    pSink->nPending = nPending;
                }
            }
        }
    }
    sub_00000001410322D0(pSink);
}
