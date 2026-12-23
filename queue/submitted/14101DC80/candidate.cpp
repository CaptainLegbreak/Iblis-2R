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

    const CellSlot_14102AF00* FindCell(const CellKey_14102AF00& tKey, unsigned int nMask) const;
};

struct Vec_14101DC80
{
    float n;
};
struct V3
{
    float x;
    float y;
    float z;
};
extern const __m128 g_00000001418247D0;   // 0x00000001418247D0
V3* sub_0000000141022680(V3* p);   // 0x0000000141022680

// An index into an array; the shared invalid one means "none".
struct Index_14101DC80
{
    int nValue;
};
extern Index_14101DC80 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

// Where an element lives: which storage, and its place there.
struct Place_14101DC80
{
    unsigned int nPacked;

    unsigned int GetElement() const { return nPacked & 0xFFFF; }
    unsigned int GetStorage() const { return nPacked >> 16; }
};

struct Slot_14101DC80
{
    unsigned int n00;                       // 0x00
    Place_14101DC80 tPlace;                 // 0x04
};

struct Handles_14101DC80
{
    char aPad00[0x28];
    Slot_14101DC80** ppPages;               // 0x28: 128 slots each

    inline const Place_14101DC80& Find(unsigned int nHandle) const { return ppPages[nHandle >> 7][nHandle & 0x7F].tPlace; }
};

template<class T>
struct View_14101DC80
{
    const char* pData;
    unsigned int nStride;

    inline View_14101DC80() : pData(nullptr), nStride(0) {}
    inline View_14101DC80(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {}
    inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }
};

__forceinline bool IsStrideOk(unsigned int n, unsigned int nSize) { return !n || n >= nSize; }

struct Stream_14101DC80
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    void* p10;                              // 0x10

    template<class T>
    inline View_14101DC80<T> As() const
    {
        if (pData && IsStrideOk(nStride, sizeof(T)) && nCount)
            return View_14101DC80<T>(pData, nCount, nStride);
        return View_14101DC80<T>();
    }
};

struct Storage_14101DC80
{
    char aPad00[0x28];
    Stream_14101DC80* pStreams;             // 0x28
};

struct Storages_14101DC80
{
    char aPad00[0x38];
    Storage_14101DC80** ppStorages;         // 0x38

    template<class T>
    inline View_14101DC80<T> GetStream(int nStorage, Index_14101DC80 tStream) const
    {
        if (tStream.nValue != g_0000000141D38140.nValue)
            return ppStorages[nStorage]->pStreams[(unsigned int)tStream.nValue].template As<T>();
        return View_14101DC80<T>();
    }
};

struct Decoded_14101DC80 { unsigned int nElement; unsigned int nStorage; };
inline Decoded_14101DC80 Decode(const Place_14101DC80& p) { return Decoded_14101DC80{p.GetElement(), p.GetStorage()}; }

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

struct CellCorner_14101DC80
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
__forceinline void Store(CellCorner_14101DC80* p, const Int4& n) { _mm_storeu_ps((float*)p, _mm_castsi128_ps(n.m)); }
__forceinline Float4 Clamp(const PointGrid_14102AF00* pGrid, const Float4& v) { return v.Max(LoadFloat4(pGrid->aMinimum)).Min(LoadFloat4(pGrid->aMaximum)); }

struct Directions_14101DC80
{
    float fRadiusSq;                        // 0x00
    float fScale;                           // 0x04
    V3 tTotal;                              // 0x08
    int nTotal;                             // 0x14
    const Handles_14101DC80* pRefs;         // 0x18
    char unk0x20[0x10];
    const Storages_14101DC80* pSource;      // 0x30
    Index_14101DC80 tStream;                // 0x38
    char unk0x3C[4];
    V3* pDirections;                        // 0x40
    float* pDistances;                      // 0x48
    unsigned int nPending;                  // 0x50

    __forceinline void Add(const Float4& vOffset, const Float4& vSquare, float fValue, unsigned int& nPending, __m128 vTiny)
    {
        const __m128 vFirst = _mm_load_ss(&fScale);
        const __m128 vScale = _mm_shuffle_ps(vFirst, vFirst, 0);
        const __m128 vLength = _mm_sqrt_ps(vSquare.m);
        const __m128 vDirection = _mm_mul_ps(_mm_and_ps(_mm_div_ps(vOffset.m, vLength), _mm_cmplt_ps(vTiny, vSquare.m)), _mm_set1_ps(fValue));
        const size_t n = nPending;
        Store3(&pDirections[n], vDirection);
        nPending = (unsigned int)n + 1;
        pDistances[n] = _mm_cvtss_f32(_mm_mul_ss(vLength, _mm_shuffle_ps(_mm_set_ss(_mm_cvtss_f32(vScale)), _mm_set_ss(_mm_cvtss_f32(vScale)), 0)));
    }
    void Flush(unsigned int nPending);   // 0x00000001410226A0

    __forceinline void Finish()
    {
        if (nPending != 0)
        {
            Flush(nPending);
            nPending = 0;
        }
        if (nTotal == 0)
        {
            V3 tDefault;
            tTotal = *sub_0000000141022680(&tDefault);
        }
    }
};
// Adds up the directions away from every point inside a radius of a position, weighted by its value, 64 at a time.
// 0x000000014101DC80
void sub_000000014101DC80(const PointGrid_14102AF00* pGrid, const Vector3_140932EE0* pPosition, float fRadius, Directions_14101DC80* pSink)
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
        CellCorner_14101DC80 tLow;
        CellCorner_14101DC80 tHigh;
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
                    unsigned int nPending = pSink->nPending;
                    for (unsigned int i = 0; i != nPoints; ++i, ++pPoint)
                    {
                        const Float4 vOffset = vPosition - Float4(_mm_and_ps(_mm_loadu_ps((const float*)pPoint), Mask3_14102AF00()));
                        const Float4 vSquares = vOffset * vOffset;
                        const Float4 vSquare(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(vSquares.m, vSquares.m, 0), _mm_shuffle_ps(vSquares.m, vSquares.m, 0x55)), _mm_shuffle_ps(vSquares.m, vSquares.m, 0xAA)));
                        if (_mm_ucomigt_ss(vRadiusSq, vSquare.m))
                        {
                            const unsigned int nPoint = ((const unsigned int*)pPoint)[3];
                            const Decoded_14101DC80 t = Decode(pSink->pRefs->Find(nPoint));
                            const unsigned int nElement = t.nElement;
                            const unsigned int nStorage = t.nStorage;
                            const View_14101DC80<Vec_14101DC80> tView = pSink->pSource->GetStream<Vec_14101DC80>(nStorage, pSink->tStream);
                            pSink->Add(vOffset, vSquare, tView[nElement].n, nPending, vTiny);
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
