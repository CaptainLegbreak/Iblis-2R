#include <xmmintrin.h>

struct Slice_141005740
{
    const unsigned int* pData;      // 0x00
    unsigned int nCount;            // 0x08
};

struct Stream_141005740
{
    unsigned char pad00[0x38];
    const float* pValues;           // 0x38
};

struct Samples_141005740
{
    unsigned char pad00[0x10];
    const Stream_141005740* pStream;    // 0x10
    Slice_141005740 tIndices;           // 0x18
    int nSingle;                        // 0x28, -1 when the list of indices is used
};

struct Evaluator_141005740
{
    unsigned char pad00[0x08];
    const Samples_141005740* pSamples;  // 0x08
};

static __forceinline float MinOf_141005740(const float* pValues, Slice_141005740 tIndices)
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
// 0x0000000141005740
float sub_0000000141005740(const Evaluator_141005740* pThis)
{
    const Samples_141005740* pSamples = pThis->pSamples;
    const float* pValues = pSamples->pStream->pValues;
    const int nSingle = pSamples->nSingle;
    if (nSingle >= 0)
        return pValues[(unsigned int)nSingle];
    return MinOf_141005740(pValues, pSamples->tIndices);
}
