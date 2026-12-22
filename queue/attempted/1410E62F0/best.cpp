// Fills a table from a 32-bit index array and a 16-bit value array: sizes both owned arrays to the sources (growing
// by half plus eight), copies the data, then publishes the pointers, the count, an element size of 2 and the
// stride, and the per-stride count (or the explicit one when set). Returns false when an array cannot grow.
#include <string.h>

struct TripleArray_140F0C4A0;
bool sub_0000000140F0C4A0(TripleArray_140F0C4A0* pArray, unsigned int nCount);   // 0x0000000140F0C4A0
struct TripleArray_1410E6960;
bool sub_00000001410E6960(TripleArray_1410E6960* pArray, unsigned int nCount);   // 0x00000001410E6960

struct Source_1410E62F0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
};

struct Array_1410E62F0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

template <class TArray>
static __forceinline bool Resize_1410E62F0(Array_1410E62F0* pArray, unsigned int nCount, bool (*pfnReserve)(TArray*, unsigned int))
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

struct Table_1410E62F0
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
    Array_1410E62F0 tValues;                // 0x38
    Array_1410E62F0 tIndices;               // 0x48

    bool sub_00000001410E62F0(unsigned int nStride, const Source_1410E62F0& tIndexSource, const Source_1410E62F0& tValueSource);
};

// 0x00000001410E62F0
bool Table_1410E62F0::sub_00000001410E62F0(unsigned int nStride, const Source_1410E62F0& tIndexSource, const Source_1410E62F0& tValueSource)
{
    if (!Resize_1410E62F0(&tIndices, tIndexSource.nCount, sub_0000000140F0C4A0))
        return false;
    if (!Resize_1410E62F0(&tValues, tValueSource.nCount, sub_00000001410E6960))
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
