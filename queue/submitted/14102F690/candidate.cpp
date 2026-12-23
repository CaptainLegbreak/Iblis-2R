// iblis: fp:fast
// Finds the smallest and largest integer of each component over every point inside a radius of a position:
// walks the grid cells the radius touches and looks each up in the hash of cells.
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

    int FindCell(const CellKey_14102AF00& tKey, unsigned int nMask) const;
};

__forceinline const int& MinInt(const int& a, const int& b) { return a >= b ? b : a; }
__forceinline const int& MaxInt(const int& a, const int& b) { return b <= a ? a : b; }
struct Vec_14102F690
{
    int a[4];

    struct Smaller {};
    struct Larger {};

    Vec_14102F690() {}
    Vec_14102F690(const Vec_14102F690& a, const Vec_14102F690& b, Smaller) { for (unsigned int i = 0; i < 4; ++i) (*this)[i] = MinInt(a[i], b[i]); }
    Vec_14102F690(const Vec_14102F690& a, const Vec_14102F690& b, Larger) { for (unsigned int i = 0; i < 4; ++i) (*this)[i] = MaxInt(a[i], b[i]); }
    int& operator[](unsigned int i) { return a[i]; }
    const int& operator[](unsigned int i) const { return a[i]; }
};
__forceinline Vec_14102F690 Min(const Vec_14102F690& a, const Vec_14102F690& b)
{
    return Vec_14102F690(a, b, Vec_14102F690::Smaller());
}
__forceinline Vec_14102F690 Max(const Vec_14102F690& a, const Vec_14102F690& b)
{
    return Vec_14102F690(a, b, Vec_14102F690::Larger());
}
// 0x0000000141032140
static __declspec(noinline) Vec_14102F690* sub_0000000141032140(Vec_14102F690* p)
{
    _mm_storeu_ps((float*)p->a, _mm_setzero_ps());
    return p;
}
__forceinline Vec_14102F690 Default()
{
    Vec_14102F690 t;
    return *sub_0000000141032140(&t);
}

struct Index_14102F690
{
    int nValue;
};
extern Index_14102F690 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

// Where an element lives: which storage, and its place there.
struct Place_14102F690
{
    unsigned int nPacked;

    unsigned int GetElement() const { return nPacked & 0xFFFF; }
    unsigned int GetStorage() const { return nPacked >> 16; }
};

struct Slot_14102F690
{
    unsigned int n00;                       // 0x00
    Place_14102F690 tPlace;                 // 0x04
};

struct Handles_14102F690
{
    char aPad00[0x28];
    Slot_14102F690** ppPages;               // 0x28: 128 slots each

    inline const Place_14102F690& Find(unsigned int nHandle) const { return ppPages[nHandle >> 7][nHandle & 0x7F].tPlace; }
};

// non-original: a sum that the compiler works out late; what is made with it leaves no code but settles the order of things
static __forceinline int VanishingLoop(int n)
{
    int r = 0;
    for (int i = 0; i < n; ++i)
        r += i;
    return r;
}

template<class T>
struct View_14102F690
{
    const char* pData;
    unsigned int nStride;

    inline View_14102F690() : pData(nullptr), nStride(0) {}
    inline View_14102F690(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {}
    inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }
    // non-original: nZero is 0; it settles the order of the product
    inline const T& At(unsigned int nIndex, int nZero) const { return *(const T*)(pData + (nIndex | nZero) * nStride); }
};

__forceinline bool IsStrideOk(unsigned int n, unsigned int nSize) { return !n || n >= nSize; }

struct Stream_14102F690
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    void* p10;                              // 0x10

    template<class T>
    inline View_14102F690<T> As() const
    {
        if (pData && IsStrideOk(nStride, sizeof(T)) && nCount)
            return View_14102F690<T>(pData, nCount, nStride);
        return View_14102F690<T>();
    }
};

struct Storage_14102F690
{
    char aPad00[0x28];
    Stream_14102F690* pStreams;             // 0x28
};

struct Storages_14102F690
{
    char aPad00[0x38];
    Storage_14102F690** ppStorages;         // 0x38

    template<class T>
    inline View_14102F690<T> GetStream(int nStorage, Index_14102F690 tStream) const
    {
        if (tStream.nValue != g_0000000141D38140.nValue)
            return ppStorages[nStorage]->pStreams[(unsigned int)tStream.nValue].template As<T>();
        return View_14102F690<T>();
    }
};

struct Decoded_14102F690 { unsigned int nElement; unsigned int nStorage; };
inline Decoded_14102F690 Decode(const Place_14102F690& p) { return Decoded_14102F690{p.GetElement(), p.GetStorage()}; }

struct Bounds_14102F690
{
    float fRadiusSq;                        // 0x00
    Vec_14102F690 tMin;                     // 0x04
    Vec_14102F690 tMax;                     // 0x14
    unsigned int nCount;                    // 0x24
    const Handles_14102F690* pRefs;         // 0x28
    const Storages_14102F690* pSource;      // 0x30
    Index_14102F690 tStream;                // 0x38

    __forceinline void Finish()
    {
        if (nCount == 0)
        {
            tMin = Default();
            tMax = Default();
        }
    }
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
        nHash = (nHash + nStep) & nMask;
        pSlot = &pSlots[nHash];
    }
    return pSlot->nCell;
}

struct CellCorner_14102F690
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
__forceinline void Store(CellCorner_14102F690* p, const Int4& n) { _mm_storeu_ps((float*)p, _mm_castsi128_ps(n.m)); }
__forceinline Float4 Clamp(const PointGrid_14102AF00* pGrid, const Float4& v) { return v.Max(LoadFloat4(pGrid->aMinimum)).Min(LoadFloat4(pGrid->aMaximum)); }

// Finds the smallest and largest integer of each component over every point inside a radius of a position.
// 0x000000014102F690
void sub_000000014102F690(const PointGrid_14102AF00* pGrid, const Vector3_140932EE0* pPosition, float fRadius, Bounds_14102F690* pSink)
{
    const int nZero = VanishingLoop(1);   // non-original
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
        CellCorner_14102F690 tLow;
        CellCorner_14102F690 tHigh;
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
                    const Cell_14102AF00& tCell = pGrid->pCells[(unsigned int)nCell];
                    const __m128* pPoint = tCell.pPoints;
                    const unsigned int nPoints = tCell.nPoints;
                    const __m128 vRadiusSq = _mm_load_ss(&pSink->fRadiusSq);
                    Vec_14102F690 tMin = pSink->tMin;
                    Vec_14102F690 tMax = pSink->tMax;
                    unsigned int nCount = pSink->nCount;
                    for (unsigned int i = 0; i < nPoints; ++i, ++pPoint)
                    {
                        __m128 v = _mm_sub_ps(_mm_and_ps(Mask3_14102AF00(), *pPoint), vPosition.m);
                        v = _mm_mul_ps(v, v);
                        const __m128 vDistance = _mm_add_ss(_mm_add_ss(v, _mm_shuffle_ps(v, v, 0x55)), _mm_movehl_ps(v, v));
                        if (_mm_ucomigt_ss(vRadiusSq, vDistance))
                        {
                            const unsigned int nPoint = ((const unsigned int*)pPoint)[3];
                            const Decoded_14102F690 t = Decode(pSink->pRefs->Find(nPoint));
                            const unsigned int nElement = t.nElement;
                            const unsigned int nStorage = t.nStorage;
                            const View_14102F690<Vec_14102F690> tView = pSink->pSource->GetStream<Vec_14102F690>(nStorage, pSink->tStream);
                            tMin = Min(tView.At(nElement, nZero), tMin);
                            tMax = Max(tView.At(nElement, nZero), tMax);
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
