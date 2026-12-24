// iblis: fp:fast
// The recorded body of 0x140F81470, so that the compiler knows what the call leaves alone.
#include <xmmintrin.h>

struct Slice_140F81470
{
    const unsigned int* pData;      // 0x00
    unsigned int nCount;            // 0x08
};

struct Stream_140F81470
{
    unsigned char pad00[0x38];
    const float* pValues;           // 0x38
};

struct Samples_140F81470
{
    unsigned char pad00[0x10];
    const Stream_140F81470* pStream;    // 0x10
    Slice_140F81470 tIndices;           // 0x18
    int nSingle;                        // 0x28, -1 when the list of indices is used
};

struct Evaluator_140F81470
{
    unsigned char pad00[0x08];
    const Samples_140F81470* pSamples;  // 0x08
};

static __forceinline float MinOf_140F81470(const float* pValues, Slice_140F81470 tIndices)
{
    const unsigned int* p = tIndices.pData;
    const unsigned int* pEnd = p + tIndices.nCount;
    __m128 tMin = _mm_set_ss(1.0f);
    unsigned int nLast[1] = {0xFFFFFFFF};
    for (; p < pEnd; ++p)
    {
        const unsigned int nIndex = *p;
        if (nLast[0] == nIndex)
            continue;
        nLast[0] = nIndex;
        tMin = _mm_min_ss(tMin, _mm_set_ss(pValues[nIndex]));
    }
    return _mm_cvtss_f32(tMin);
}

// The value of the one sample, or the smallest of the values the list of indices picks (1 for an empty list).
// Neighbours in the list with the same index are read once.
// 0x0000000140F81470
static __declspec(noinline) float sub_0000000140F81470(const Evaluator_140F81470* pThis)
{
    const Samples_140F81470* pSamples = pThis->pSamples;
    const float* pValues = pSamples->pStream->pValues;
    const int nSingle = pSamples->nSingle;
    if (nSingle >= 0)
        return pValues[(unsigned int)nSingle];
    return MinOf_140F81470(pValues, pSamples->tIndices);
}

struct Slice_140FB48B0
{
    const void* pData;              // 0x00
    unsigned int nCount;            // 0x08

    __forceinline Slice_140FB48B0() {}
    __forceinline Slice_140FB48B0(const void* p, unsigned int n) : pData(p), nCount(n) {}
    __forceinline bool Aligned() const { return ((unsigned long long)pData & 15) == 0; }
};

template <typename T, unsigned int STRIDE>
struct Strided_140FB48B0
{
    T* pData;                       // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nStride;           // 0x0C

    __forceinline bool Contiguous() const { return ((int)(nStride == STRIDE) | (int)(nCount == 1)) != 0; }
    __forceinline Slice_140FB48B0 ToSlice() const { return Contiguous() ? Slice_140FB48B0(pData, nCount) : Slice_140FB48B0(0, 0); }
    __forceinline unsigned int CoveredBytes() const { return nStride != 0 ? nStride * nCount : (unsigned int)sizeof(T); }
};

struct Float3_140FB48B0 { float x, y, z; };
struct Shape_140FB48B0;

struct SampleArgs_140FB48B0
{
    Slice_140FB48B0 tPositions;     // 0x00
    Slice_140FB48B0 tOut;           // 0x10
    const Shape_140FB48B0* pShape;  // 0x20
};

struct Delegate_140FB48B0
{
    void* pThis;                    // 0x00
    void (*pfn)(void* pThis, SampleArgs_140FB48B0* pArgs, int nUnused);     // 0x08

    __forceinline bool IsSet() const { return pThis != 0 || pfn != 0; }
};

struct Resource_140FB48B0
{
    char pad00[0x78];
    float fOffset;                  // 0x78
    char pad7C[0xB0 - 0x7C];
    Delegate_140FB48B0 tSample;     // 0xB0
};

struct Shape_140FB48B0
{
    char pad00[0x10];
    const Resource_140FB48B0* pResource;    // 0x10
};

void sub_0000000140FB4820(float* pBegin, float* pEnd, float fValue);   // 0x0000000140FB4820

struct Sampler_140FB48B0
{
    char pad00[0x30];
    char tScale[0x20];              // 0x30
    bool bCached;                   // 0x50
    float fCached;                  // 0x54
    char pad58[0x98 - 0x58];
    const Shape_140FB48B0* pShape;  // 0x98

    __forceinline float Scale()
    {
        float f;
        if (bCached)
            f = fCached;
        else
        {
            f = sub_0000000140F81470((const Evaluator_140F81470*)tScale);
            fCached = f;
            bCached = true;
        }
        return f;
    }
};

// Samples a shape at a list of positions through the resource's own callback, or writes zeros when there is none or the
// streams aren't packed and aligned; then adds the resource's offset and the scale's smallest value to every result.
// 0x0000000140FB48B0
void sub_0000000140FB48B0(const Strided_140FB48B0<float, 4>* pOut, const Strided_140FB48B0<const Float3_140FB48B0, 12>* pPositions, Sampler_140FB48B0* pSampler)
{
    const Shape_140FB48B0* pShape = pSampler->pShape;
    const Resource_140FB48B0* pResource = pSampler->pShape->pResource;
    SampleArgs_140FB48B0 tArgs;
    tArgs.pShape = pShape;
    tArgs.tPositions = pPositions->ToSlice();
    const Slice_140FB48B0& tO = tArgs.tOut = pOut->ToSlice();
    if (pShape != 0 && tArgs.tPositions.nCount == tO.nCount && (((unsigned char)(unsigned long long)tO.pData | (unsigned char)(unsigned long long)tArgs.tPositions.pData) & 15) == 0 && pResource->tSample.IsSet())
    {
        pResource->tSample.pfn(pResource->tSample.pThis, &tArgs, 0);
    }
    else
    {
        for (unsigned int i = 0; i < pOut->nCount; ++i)
            *(float*)((char*)pOut->pData + i * pOut->nStride) = 0.0f;
    }
    float fOffset = pSampler->pShape->pResource->fOffset;
    fOffset += pSampler->Scale();
    if (fOffset != 0.0f)
        sub_0000000140FB4820(pOut->pData, (float*)((char*)pOut->pData + pOut->CoveredBytes()), fOffset);
}
