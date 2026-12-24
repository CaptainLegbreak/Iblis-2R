#include <emmintrin.h>

// A sort key: a float turned into an unsigned integer that sorts in the same order, and the item it belongs to.
struct SortKey_140E96040
{
    unsigned int nKey;      // 0x00
    int nIndex;             // 0x04
};

struct SortKeyArray_140E96040
{
    SortKey_140E96040* pKeys;   // 0x00
    unsigned int nCount;        // 0x08
};

// Floats read with a byte stride.
struct FloatStream_140E96040
{
    const float* pData;         // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

// One byte per float: nonzero keeps it.
struct ByteMask_140E96040
{
    const unsigned char* pData; // 0x00
    void* pReserved;            // 0x08
};

// Fills the key array from the stream, numbering the items nFirst, nFirst + nStep, ... When the stream holds more
// floats than there are keys, the masked ones are first packed into the upper half of the key array.
// 0x0000000140E96040
void sub_0000000140E96040(SortKeyArray_140E96040* pArray, const FloatStream_140E96040* pStream,
                          const ByteMask_140E96040* pMask, int nFirst, int nStep)
{
    union
    {
        float fValue;
        int nBits;
    } tValue;

    unsigned int nCount = pArray->nCount;
    const float* pSource = pStream->pData;
    unsigned int nStride = pStream->nStride;
    SortKey_140E96040* pKey = pArray->pKeys;

    if (nCount < pStream->nCount)
    {
        const unsigned char* pKeep = pMask->pData;
        float* pPacked = (float*)(pKey + nCount / 2);
        float* pPackedEnd = (float*)((char*)pPacked + nCount * 4);
        for (float* pOut = pPacked; pOut < pPackedEnd; ++pKeep, pSource = (const float*)((const char*)pSource + nStride))
        {
            if (*pKeep)
                *pOut++ = *pSource;
        }

        ByteMask_140E96040 tNoMask;
        tNoMask.pData = nullptr;
        tNoMask.pReserved = nullptr;
        FloatStream_140E96040 tPacked;
        tPacked.pData = pPacked;
        tPacked.nCount = nCount;
        tPacked.nStride = 4;
        sub_0000000140E96040(pArray, &tPacked, &tNoMask, nFirst, nStep);
        return;
    }

    const __m128 vSignBit = _mm_castsi128_ps(_mm_set1_epi32((int)0x80000000));
    SortKey_140E96040* pEnd = (SortKey_140E96040*)((char*)pKey + nCount * 8);
    const __m128i vStep = _mm_set1_epi32(nStep * 4);
    __m128i vIndex = _mm_sub_epi32(_mm_add_epi32(_mm_set_epi32(nStep * 3, nStep * 2, nStep, 0), _mm_set1_epi32(nFirst)), vStep);

    unsigned long long nSourceMisalign = (unsigned long long)pSource & 15;
    if (nStride == 4)
    {
        if (nSourceMisalign == 0 && ((unsigned long long)pKey & 15) == 0)
        {
            for (; pKey <= pEnd - 4; pKey += 4)
            {
                __m128 vValue = _mm_load_ps(pSource);
                vIndex = _mm_add_epi32(vIndex, vStep);
                pSource += 4;
                __m128 vKey = _mm_xor_ps(_mm_or_ps(vValue, vSignBit), _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(vValue), 31)));
                _mm_store_ps((float*)pKey, _mm_unpackhi_ps(vKey, _mm_castsi128_ps(vIndex)));
                _mm_store_ps((float*)(pKey + 2), _mm_unpacklo_ps(vKey, _mm_castsi128_ps(vIndex)));
            }
        }
        else
        {
            for (; pKey <= pEnd - 4; pKey += 4)
            {
                __m128 vValue = _mm_loadu_ps(pSource);
                pSource += 4;
                vIndex = _mm_add_epi32(vIndex, vStep);
                __m128 vKey = _mm_xor_ps(_mm_or_ps(vValue, vSignBit), _mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(vValue), 31)));
                _mm_storeu_ps((float*)pKey, _mm_unpackhi_ps(vKey, _mm_castsi128_ps(vIndex)));
                _mm_storeu_ps((float*)(pKey + 2), _mm_unpacklo_ps(vKey, _mm_castsi128_ps(vIndex)));
            }
        }
    }

    int nIndex = (int)(pKey - pArray->pKeys) * nStep + nFirst;
    for (; pKey < pEnd; ++pKey)
    {
        tValue.fValue = *pSource;
        pSource = (const float*)((const char*)pSource + nStride);
        pKey->nIndex = nIndex;
        nIndex += nStep;
        pKey->nKey = tValue.nBits ^ ((tValue.nBits >> 31) | 0x80000000);
    }
}
