// iblis: fp:fast
// Finds the smallest and largest value of each component over every point inside a radius of a position:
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
    const int* p = &a.x;
    const int* q = &b.x;
    for (unsigned int i = 0; i < 3; ++i, ++p, ++q)
    {
        if (*p != *q)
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

    const CellSlot_140FA6C30* FindCell(const CellKey_140FA6C30& tKey, unsigned int nMask) const;
};

static __forceinline float MinOf(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float MaxOf(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

struct Vec_140FAA190
{
    float a[4];

    float& operator[](unsigned int i) { return a[i]; }
    const float& operator[](unsigned int i) const { return a[i]; }

    struct Smaller {};
    struct Larger {};

    Vec_140FAA190() {}
    Vec_140FAA190(const Vec_140FAA190& a, const Vec_140FAA190& b, Smaller)
    {
        (*this)[0] = MinOf(a[0], b[0]);
        (*this)[1] = MinOf(a[1], b[1]);
        (*this)[2] = MinOf(a[2], b[2]);
        (*this)[3] = MinOf(a[3], b[3]);
    }
    Vec_140FAA190(const Vec_140FAA190& a, const Vec_140FAA190& b, Larger)
    {
        (*this)[0] = MaxOf(a[0], b[0]);
        (*this)[1] = MaxOf(a[1], b[1]);
        (*this)[2] = MaxOf(a[2], b[2]);
        (*this)[3] = MaxOf(a[3], b[3]);
    }
};
extern float g_0000000141F78F58;   // 0x0000000141F78F58

// 0x0000000140FA6270
static __declspec(noinline) Vec_140FAA190 sub_0000000140FA6270()
{
    Vec_140FAA190 tResult;
    _mm_storeu_ps(tResult.a, _mm_set1_ps(g_0000000141F78F58));
    return tResult;
}

// The component-wise minimum of the two.
// 0x0000000140ED8840
static __declspec(noinline) Vec_140FAA190 sub_0000000140ED8840(const Vec_140FAA190& a, const Vec_140FAA190& b)
{
    return Vec_140FAA190(a, b, Vec_140FAA190::Smaller());
}

// The component-wise maximum of the two.
// 0x0000000140ED8890
static __declspec(noinline) Vec_140FAA190 sub_0000000140ED8890(const Vec_140FAA190& a, const Vec_140FAA190& b)
{
    return Vec_140FAA190(a, b, Vec_140FAA190::Larger());
}

struct Index_140FAA190
{
    int nValue;
};
extern Index_140FAA190 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the invalid index is an index object, not a plain int

// Where an element lives: which storage, and its place there.
struct Place_140FAA190
{
    unsigned int nPacked;

    unsigned int GetElement() const { return nPacked & 0xFFFF; }
    unsigned int GetStorage() const { return nPacked >> 16; }
};

struct Slot_140FAA190
{
    unsigned int n00;                       // 0x00
    Place_140FAA190 tPlace;                 // 0x04
};

struct Handles_140FAA190
{
    char aPad00[0x28];
    Slot_140FAA190** ppPages;               // 0x28: 128 slots each

    inline const Place_140FAA190& Find(unsigned int nHandle) const { return ppPages[nHandle >> 7][nHandle & 0x7F].tPlace; }
};

template<class T>
struct View_140FAA190
{
    const char* pData;
    unsigned int nStride;

    inline View_140FAA190() : pData(nullptr), nStride(0) {}
    inline View_140FAA190(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {}
    inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nStride * nIndex); }
};

__forceinline bool IsStrideOk(unsigned int n, unsigned int nSize) { return !n || n >= nSize; }

struct Stream_140FAA190
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    void* p10;                              // 0x10

    template<class T>
    inline View_140FAA190<T> As() const
    {
        if (pData && IsStrideOk(nStride, sizeof(T)) && nCount)
            return View_140FAA190<T>(pData, nCount, nStride);
        return View_140FAA190<T>();
    }
};

struct Storage_140FAA190
{
    char aPad00[0x28];
    Stream_140FAA190* pStreams;             // 0x28
};

struct Storages_140FAA190
{
    char aPad00[0x38];
    Storage_140FAA190** ppStorages;         // 0x38

    template<class T>
    inline View_140FAA190<T> GetStream(int nStorage, Index_140FAA190 tStream) const
    {
        if (tStream.nValue != g_0000000141C48F60.nValue)
            return ppStorages[nStorage]->pStreams[(unsigned int)tStream.nValue].template As<T>();
        return View_140FAA190<T>();
    }
};

struct Decoded_140FAA190 { unsigned int nElement; unsigned int nStorage; };
inline Decoded_140FAA190 Decode(const Place_140FAA190& p) { return Decoded_140FAA190{p.GetElement(), p.GetStorage()}; }

struct Bounds_140FAA190
{
    float fRadiusSq;                        // 0x00
    Vec_140FAA190 tMin;                     // 0x04
    Vec_140FAA190 tMax;                     // 0x14
    unsigned int nCount;                    // 0x24
    const Handles_140FAA190* pRefs;         // 0x28
    const Storages_140FAA190* pSource;      // 0x30
    Index_140FAA190 tStream;                // 0x38

    __forceinline void Finish()
    {
        if (nCount == 0)
        {
            tMin = sub_0000000140FA6270();
            tMax = sub_0000000140FA6270();
        }
    }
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

__forceinline const CellSlot_140FA6C30* PointGrid_140FA6C30::FindCell(const CellKey_140FA6C30& tKey, unsigned int nMask) const
{
    unsigned int nHash = Hash_140FA6C30(tKey);
    nHash &= nMask;
    unsigned int nStep = 0;
    const CellSlot_140FA6C30* pSlot = &pSlots[nHash];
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

struct CellCorner_140FAA190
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
__forceinline void Store(CellCorner_140FAA190* p, const Int4& n) { _mm_storeu_ps((float*)p, _mm_castsi128_ps(n.m)); }
__forceinline Float4 Clamp(const PointGrid_140FA6C30* pGrid, const Float4& v) { return v.Max(LoadFloat4(pGrid->aMinimum)).Min(LoadFloat4(pGrid->aMaximum)); }

// Finds the smallest and largest value of each component over every point inside a radius of a position.
// 0x0000000140FAA190
void sub_0000000140FAA190(const PointGrid_140FA6C30* pGrid, const Vector3_1408C1670* pPosition, float fRadius, Bounds_140FAA190* pSink)
{
    if (pGrid->nPoints == 0)
    {
        pSink->Finish();
        return;
    }
    if (!sub_00000001408C1670(pPosition) || !IsFinite_140FA6C30(fRadius) || fRadius == 0.0f)
    {
        pSink->Finish();
        return;
    }
    {
        const float fScale = pGrid->fInverseCellSize;
        const unsigned int nMask = pGrid->nSlots - 1;
        const Float4 vPosition(Load3_140FA6C30(pPosition));
        const Float4 vCell = Float4(_mm_load1_ps(&pGrid->fInverseCellSize)) * vPosition;
        const Float4 vRadius(fScale * fRadius);
        CellKey_140FA6C30 tKey;
        CellCorner_140FAA190 tLow;
        CellCorner_140FAA190 tHigh;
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
                    const CellSlot_140FA6C30* pSlot = pGrid->FindCell(tKey, nMask);
                    if (!pSlot)
                        continue;
                    const int nCell = pSlot->nCell;
                    // non-original: an empty loop, for the weight of tLow.x in the register choice
                    if ((int)(long long)tLow.x)
                    {
                        for (int nOnce = 1; nOnce; --nOnce)
                        {
                        }
                    }
                    const Cell_140FA6C30& tCell = pGrid->pCells[(unsigned int)nCell];
                    const __m128* pPoint = tCell.pPoints;
                    const unsigned int nPoints = tCell.nPoints;
                    const __m128 vRadiusSq = _mm_load_ss(&pSink->fRadiusSq);
                    Vec_140FAA190 tMin = pSink->tMin;
                    Vec_140FAA190 tMax = pSink->tMax;
                    unsigned int nCount = pSink->nCount;
                    for (unsigned int i = 0; i < nPoints; ++i, ++pPoint)
                    {
                        const Float4 tMask(Mask3_140FA6C30());
                        const __m128& vMask = tMask.m;   // non-original: read through a reference, for the order of the operands below
                        __m128 v = _mm_sub_ps(_mm_and_ps(vMask, *pPoint), vPosition.m);
                        v = _mm_mul_ps(v, v);
                        const __m128 vDistance = _mm_add_ss(_mm_add_ss(v, _mm_shuffle_ps(v, v, 0x55)), _mm_movehl_ps(v, v));
                        if (_mm_ucomigt_ss(vRadiusSq, vDistance))
                        {
                            const unsigned int nPoint = ((const unsigned int*)pPoint)[3];
                            const Decoded_140FAA190 t = Decode(pSink->pRefs->Find(nPoint));
                            const unsigned int nElement = t.nElement;
                            const unsigned int nStorage = t.nStorage;
                            const View_140FAA190<Vec_140FAA190> tView = pSink->pSource->GetStream<Vec_140FAA190>(nStorage, pSink->tStream);
                            const Vec_140FAA190& tValue = tView[nElement];
                            tMin = sub_0000000140ED8840(tMin, tValue);
                            tMax = sub_0000000140ED8890(tMax, tValue);
                            ++nCount;
                        }
                    }
                    pSink->tMin = tMin;
                    pSink->tMax = tMax;
                    pSink->nCount = nCount;
                }
            }
        }
    }
    pSink->Finish();
}
