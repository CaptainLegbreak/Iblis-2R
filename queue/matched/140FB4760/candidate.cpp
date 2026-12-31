#include <xmmintrin.h>

// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace
{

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

}

struct Cache_140FB4760
{
    char pad00[0x20];
    bool bCached;                           // 0x20
    char pad21[0x3];
    float fCached;                          // 0x24
};

struct Settings_140FB4760 { char pad00[0x78]; float f78; };
struct Holder_140FB4760 { char pad00[0x10]; Settings_140FB4760* pSettings; };

struct Object_140FB4760
{
    char pad00[0x30];
    Cache_140FB4760 tCache;                 // 0x30
    char pad58[0x40];
    Holder_140FB4760* pHolder;              // 0x98
};


__forceinline float GetValue(Cache_140FB4760* pCache)
{
    if (pCache->bCached)
        return pCache->fCached;
    pCache->fCached = sub_0000000140F81470(reinterpret_cast<const Evaluator_140F81470*>(pCache));
    pCache->bCached = true;
    return pCache->fCached;
}
__forceinline float Clamp(float f, float fLow, float fHigh)
{
    if (!(f >= fLow)) return fLow;
    return f < fHigh ? f : fHigh;
}

// 0x0000000140FB4760
float sub_0000000140FB4760(Object_140FB4760* pThis)
{
    const float fOffset = pThis->pHolder->pSettings->f78;
    return Clamp(GetValue(&pThis->tCache) + fOffset, -1.0f, 1.0f);
}
