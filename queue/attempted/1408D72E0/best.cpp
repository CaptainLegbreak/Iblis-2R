// iblis: std:c++17
#include <emmintrin.h>
__forceinline float SquareRoot_1408D72E0(float f) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(f))); }
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// The position of an array element.
struct Index
{
    int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Vector3_1408D72E0
{
    float a[3];

    __forceinline Vector3_1408D72E0 operator-(const Vector3_1408D72E0& t) const
    {
        return Vector3_1408D72E0{ a[0] - t.a[0], a[1] - t.a[1], a[2] - t.a[2] };
    }
    __forceinline float Dot(const Vector3_1408D72E0& t) const
    {
        float fSum = 0.0f;
        for (int i = 0; i < 3; ++i)
            fSum += a[i] * t.a[i];
        return fSum;
    }
    __forceinline float Length() const { return SquareRoot_1408D72E0(Dot(*this)); }
};
// The distance a sort key stands for: the farthest has the smallest key.
__forceinline float KeyToFloat_1408D72E0(unsigned int nKey)
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128((int)~nKey)));
}
struct Box_1408D72E0
{
    Vector3_1408D72E0 vMin;                 // 0x00
    Vector3_1408D72E0 vMax;                 // 0x0C
};

struct Buffer_14077C8A0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407736C0(Buffer_14077C8A0* pArray, unsigned int nCount);   // 0x00000001407736C0

struct UIntArray_1408D72E0 : Buffer_14077C8A0
{
    // Makes room for nCount values.
    __forceinline bool Reserve(unsigned int nCount) { return nCount <= nCapacity || sub_00000001407736C0(this, nCount); }
    // Appends a value and returns its position, or the invalid one when the storage can't grow.
    __forceinline Index Add(const unsigned int& nValue)
    {
        const unsigned int nIndex = nSize;
        const unsigned int nNewSize = nIndex + 1;
        if (nIndex >= nCapacity)
        {
            unsigned int nNewCapacity;
            if (!nNewSize)
                nNewCapacity = 8;
            else
            {
                nNewCapacity = nNewSize + nNewSize / 2 + 8;
                if (nNewCapacity < nNewSize)
                    return (*(Index*)&g_0000000141C48F60);
            }
            if (!sub_00000001407736C0(this, nNewCapacity))
                return (*(Index*)&g_0000000141C48F60);
        }
        nSize = nNewSize;
        new ((unsigned int*)pData + nIndex) unsigned int(nValue);
        return Index{ (int)nIndex };
    }
};

struct Span_1408D72E0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};
struct ConstSpan_1408D72E0
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline ConstSpan_1408D72E0() {}
    __forceinline ConstSpan_1408D72E0(const Span_1408D72E0& t) : pData(t.pData), nCount(t.nCount) {}
};
struct Array_1408D72E0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Span_1408D72E0 ToSpan() const { return Span_1408D72E0{ pData, nSize }; }
};

struct Batch_1408D72E0;
struct Entry_1408D72E0
{
    void* pUnknown00;                       // 0x00
    const Batch_1408D72E0* pOwner;          // 0x08
    unsigned int nKind;                     // 0x10
    unsigned int nParticles;                // 0x14
    char aUnknown18[4];
    Box_1408D72E0 tBox;                     // 0x1C
    unsigned int nVertices;                 // 0x34
    unsigned int nIndices;                  // 0x38
    unsigned int nFirstIndex;               // 0x3C
    char aUnknown40[8];
    ConstSpan_1408D72E0 tFirst;             // 0x48
    ConstSpan_1408D72E0 tSecond;            // 0x58
};
struct EntryArray_1408CE160
{
    Entry_1408D72E0* pData;                 // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    Index sub_00000001408CE160();   // 0x00000001408CE160
    __forceinline bool Reserve(unsigned int nCount);
    __forceinline Entry_1408D72E0& Back() { return pData[nSize - 1]; }
};
bool sub_00000001408D2CC0(EntryArray_1408CE160* pArray, unsigned int nCount);   // 0x00000001408D2CC0
__forceinline bool EntryArray_1408CE160::Reserve(unsigned int nCount) { return nCount <= nCapacity || sub_00000001408D2CC0(this, nCount); }

// A view of the scene.
struct View_1408D72E0
{
    char aUnknown00[8];
    char aMatrix[0x20];                     // 0x08
    Vector3_1408D72E0 vForward;             // 0x28
    char aUnknown34[4];
    Vector3_1408D72E0 vOrigin;              // 0x38
    char aUnknown44[8];
    unsigned int nMaxSlices;                // 0x4C
};
struct Views_1408D72E0
{
    const View_1408D72E0* pData;            // 0x00
    unsigned int nCount;                    // 0x08
};

// What a triangle is sorted by, with its bits turned over, and which triangle it is.
struct SortKey_1408D72E0
{
    unsigned int nKey;
    unsigned int nTriangle;
};
typedef unsigned int Corner_1408D72E0;
// The buffers of one view: the sort keys, then the sorted indices.
struct Sorted_1408D72E0
{
    int nState;                             // 0x000
    char aUnknown004[0x15C];
    unsigned char* pMemory;                 // 0x160
};

void sub_0000000140E56AB0(unsigned int nMaxSlices, float fMinStep, const Box_1408D72E0* pBox, const Vector3_1408D72E0* pOrigin,
                          const Vector3_1408D72E0* pAxis, unsigned int* pSlices, float* pStep);   // 0x0000000140E56AB0
const Vector3_1408D72E0* sub_0000000140E56940(unsigned int nVertex, unsigned int nQuads, unsigned int nPerParticle, const ConstSpan_1408D72E0* pPositions,
                                              const ConstSpan_1408D72E0* pEnabled, const ConstSpan_1408D72E0* pCounts);   // 0x0000000140E56940
Box_1408D72E0* sub_0000000140E56C40(Box_1408D72E0* pResult, const Box_1408D72E0* pBox, const void* pMatrix, float fNear, float fFar);   // 0x0000000140E56C40

struct Batch_1408D72E0
{
    char aUnknown000[0x270];
    Array_1408D72E0 tFirst;                 // 0x270
    Array_1408D72E0 tSecond;                // 0x280
    char aUnknown290[0x80];
    unsigned int nKind;                     // 0x310
    unsigned int nParticles;                // 0x314
    Box_1408D72E0 tBox;                     // 0x318
    char aUnknown330[0x10];
    unsigned int nIndices;                  // 0x340
    char aUnknown344[0x8D];
    bool bSorted;                           // 0x3D1
    bool bReady;                            // 0x3D2
    char aUnknown3D3[0x31];
    unsigned int nQuads;                    // 0x404
    Array_1408D72E0 tPositions;             // 0x408
    char aUnknown418[0x18];
    Array_1408D72E0 tEnabled;               // 0x430
    Array_1408D72E0 tCounts;                // 0x440
    char aUnknown450[0x28];
    unsigned int nCorners;                  // 0x478
    float fMinStep;                         // 0x47C

    __forceinline bool HasKeys(const Sorted_1408D72E0& t) const { bool bHas = t.nState != 0; if (t.nState < 0) bHas = bReady; return bHas; }
    bool AddSlices(const Views_1408D72E0& tViews, unsigned int nView, const Sorted_1408D72E0& tSorted, EntryArray_1408CE160& tEntries,
                   UIntArray_1408D72E0& tMasks) const;
};

// Cuts the batch, sorted for one view, into slices along the view's direction, and adds an entry for each with its own box, so
// that they can be drawn between other things.
// 0x00000001408D72E0
bool Batch_1408D72E0::AddSlices(const Views_1408D72E0& tViews, unsigned int nView, const Sorted_1408D72E0& tSorted,
                                EntryArray_1408CE160& tEntries, UIntArray_1408D72E0& tMasks) const
{
    const unsigned int nTheQuads = nQuads;
    const ConstSpan_1408D72E0 tThePositions = tPositions.ToSpan();
    const ConstSpan_1408D72E0 tTheEnabled = tEnabled.ToSpan();
    const ConstSpan_1408D72E0 tTheCounts = tCounts.ToSpan();
    const unsigned int nPerParticle = nTheQuads ? 4 : 6;

    const SortKey_1408D72E0* pKeys;
    unsigned int nTriangles;
    if (HasKeys(tSorted) && bSorted)
    {
        pKeys = (const SortKey_1408D72E0*)tSorted.pMemory;
        nTriangles = nCorners / 3;
    }
    else
    {
        pKeys = nullptr;
        nTriangles = 0;
    }
    const Corner_1408D72E0* pCorners;
    if (HasKeys(tSorted))
        pCorners = (const Corner_1408D72E0*)(tSorted.pMemory + ((nCorners / 3 + 1) & ~1u) * 16);
    else
        pCorners = nullptr;

    const View_1408D72E0& tView = tViews.pData[nView];
    const Vector3_1408D72E0& vOrigin = tView.vOrigin;
    float fStep = 0.0f;
    unsigned int nSlices = 0;
    const unsigned int nFirst = tEntries.nSize;
    sub_0000000140E56AB0(tView.nMaxSlices < nParticles ? tView.nMaxSlices : nParticles, fMinStep, &tBox, &vOrigin, &tView.vForward, &nSlices, &fStep);
    const unsigned int nRoom = nFirst + nSlices;
    if (!tEntries.Reserve(nRoom) || !tMasks.Reserve(nRoom))
        return false;

    unsigned int nParticle = 0;
    unsigned int nTriangle = 0;
    unsigned int nIndex = 0;
    unsigned int nFirstParticle = 0;
    for (unsigned int nSlice = 0; nParticle < nParticles && nSlice < nSlices; ++nSlice)
    {
        const unsigned int nFirstTriangle = nTriangle;
        const Vector3_1408D72E0& vFar = *sub_0000000140E56940(pCorners[pKeys[nTriangle].nTriangle * 3], nTheQuads, nPerParticle, &tThePositions, &tTheEnabled, &tTheCounts);
        bool bLast = nSlice + 1 >= nSlices;
        const float fLimit = (vFar - vOrigin).Length() - fStep;
        const float fLimitSq = fLimit * fLimit;
        if (!bLast)
        {
            do
            {
                nTriangle += (unsigned int)pCorners[pKeys[nTriangle].nTriangle * 3] / 4 < nTheQuads ? 2 : 4;
                ++nParticle;
            } while (nParticle < nParticles && KeyToFloat_1408D72E0(pKeys[nTriangle].nKey) > fLimitSq);
            bLast = nParticle >= nParticles;
        }
        tEntries.sub_00000001408CE160();
        tMasks.Add(1u << nView);

        const unsigned int nSliceTriangles = nTriangle - nFirstTriangle;
        Entry_1408D72E0& tEntry = tEntries.Back();
        tEntry.pOwner = this;
        tEntry.nKind = nKind;
        tEntry.tBox = tBox;
        tEntry.tFirst = tFirst.ToSpan();
        tEntry.tSecond = tSecond.ToSpan();
        unsigned int nLastTriangle;
        if (bLast)
        {
            tEntry.nParticles = nParticles - nFirstParticle;
            tEntry.nVertices = nPerParticle * tEntry.nParticles;
            tEntry.nIndices = nIndices - nIndex;
            tEntry.nFirstIndex = nIndex;
            nFirstParticle = nParticles;
            nIndex = nIndices;
            nLastTriangle = nTriangles - 1;
        }
        else
        {
            tEntry.nParticles = nParticle - nFirstParticle;
            tEntry.nVertices = nPerParticle * tEntry.nParticles;
            tEntry.nIndices = nSliceTriangles * 3;
            tEntry.nFirstIndex = nIndex;
            nFirstParticle = nParticle;
            nIndex += nSliceTriangles * 3;
            nLastTriangle = nTriangle - 1;
        }
        const Corner_1408D72E0 nCorner = pCorners[pKeys[nLastTriangle].nTriangle * 3];
        const Vector3_1408D72E0& vNear = tEntry.nParticles > 1 ? *sub_0000000140E56940(nCorner, nTheQuads, nPerParticle, &tThePositions, &tTheEnabled, &tTheCounts) : vFar;
        const float fFar = (vFar - vOrigin).Length();
        const float fNear = (vNear - vOrigin).Length();
        Box_1408D72E0 tResult;
        tEntry.tBox = *sub_0000000140E56C40(&tResult, &tBox, tViews.pData[nView].aMatrix, SquareRoot_1408D72E0(fNear * fNear), SquareRoot_1408D72E0(fFar * fFar));
    }
    return true;
}
