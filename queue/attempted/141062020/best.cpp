// Fills a table from a 32-bit index array and a 16-bit value array: sizes both owned arrays to the sources (growing
// by half plus eight), copies the data, then publishes the pointers, the count, an element size of 2 and the
// stride, and the per-stride count (or the explicit one when set). Returns false when an array cannot grow.
#include <string.h>

struct TripleArray_140E88170;
bool sub_0000000140E88170(TripleArray_140E88170* pArray, unsigned int nCount);   // 0x0000000140E88170
struct TripleArray_141062690;
bool sub_0000000141062690(TripleArray_141062690* pArray, unsigned int nCount);   // 0x0000000141062690

struct Source_141062020
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};

struct Array_141062020
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

template <class TArray>
static __forceinline bool Resize_141062020(Array_141062020* pArray, unsigned int nCount, bool (*pfnReserve)(TArray*, unsigned int))
{
    if (nCount > pArray->nCount)
    {
        if (!pArray->nCapacity)
        {
            if (!pfnReserve((TArray*)pArray, nCount))
                return false;
        }
        else if (nCount > pArray->nCapacity)
        {
            unsigned int nNew = nCount ? nCount + 8 + nCount / 2 : 8;
            if (nNew < nCount)
                return false;
            if (!pfnReserve((TArray*)pArray, nNew))
                return false;
        }
    }
    pArray->nCount = nCount;
    return true;
}

struct Table_141062020
{
    char pad00[0x08];
    void* pIndices;                         // 0x08
    void* pValues;                          // 0x10
    unsigned int nIndices;                  // 0x18
    unsigned int nValueSize;                // 0x1C
    unsigned int nStride;                   // 0x20
    unsigned char nRows;                    // 0x24
    char pad25[0x03];
    void* pRows;                            // 0x28
    unsigned int nRowCount;                 // 0x30
    char pad34[0x04];
    Array_141062020 tValues;                // 0x38
    Array_141062020 tIndices;               // 0x48

    bool sub_0000000141062020(unsigned int nStride, const Source_141062020& tIndexSource, const Source_141062020& tValueSource);
};

// 0x0000000141062020
bool Table_141062020::sub_0000000141062020(unsigned int nStride, const Source_141062020& tIndexSource, const Source_141062020& tValueSource)
{
    if (!Resize_141062020(&tIndices, tIndexSource.nCount, sub_0000000140E88170))
        return false;
    if (!Resize_141062020(&tValues, tValueSource.nCount, sub_0000000141062690))
        return false;

    memcpy(tIndices.pData, tIndexSource.pData, (unsigned long long)tIndices.nCount * 4);
    memcpy(tValues.pData, tValueSource.pData, (unsigned long long)tValues.nCount * 2);
    pIndices = tIndices.pData;
    pValues = tValues.pData;
    nIndices = tIndices.nCount;
    nValueSize = 2;
    this->nStride = nStride;
    if (pRows && nRowCount)
        nRows = *(volatile unsigned char*)&nRowCount;
    else
        nRows = (unsigned char)(nIndices / nStride);
    return true;
}
