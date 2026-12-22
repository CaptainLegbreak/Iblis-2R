struct Entry_141035B00
{
    char aPad[0x114];
    float f114;                             // 0x114
    float f118;                             // 0x118
    char aRest[0x1F8 - 0x11C];
};

struct __declspec(align(16)) Span_141035B00
{
    Entry_141035B00* pData;
    unsigned int nCount;

    __forceinline Span_141035B00() : pData(nullptr), nCount(0) {}
    __forceinline Span_141035B00(Entry_141035B00* p, unsigned int n) : pData(p), nCount(n) {}
};

struct Owner_141035B00
{
    char aPad[0x2B0];
    struct
    {
        Entry_141035B00* pData;
        unsigned int nCount;
    } tEntries;                             // 0x2B0
};

struct Handle_141035B00
{
    void* pUnused;
    Owner_141035B00* pOwner;                // 0x08
};

struct Out_141035B00
{
    float* pData;
    unsigned int nCount;
};

struct Index_141035B00
{
    const unsigned char* pData;
    unsigned int nUnused;
    unsigned int nStride;                   // 0x0C
};

__forceinline Span_141035B00 GetEntries_141035B00(Handle_141035B00* pHandle)
{
    if (pHandle && pHandle->pOwner)
        return Span_141035B00(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    return Span_141035B00();
}

#include <xmmintrin.h>
__forceinline float Larger_141035B00(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// Fills each output with the larger angle of the entry its index names, or a quarter turn when there is none.
// 0x0000000141035B00
void sub_0000000141035B00(Out_141035B00* pOut, Index_141035B00* pIndex, Handle_141035B00* pHandle)
{
    Span_141035B00 tSpan;
    if (pHandle && pHandle->pOwner)
        tSpan = Span_141035B00(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    float* pTo = pOut->pData;
    float* pEnd = pTo + pOut->nCount;
    const unsigned char* pFrom = pIndex->pData;
    const unsigned int& nEntries = tSpan.nCount;
    while (pTo < pEnd)
    {
        unsigned int n = *(const unsigned int*)pFrom;
        *pTo = n < nEntries ? Larger_141035B00(tSpan.pData[n].f114, tSpan.pData[n].f118) : 1.5707964f;
        pFrom += pIndex->nStride;
        ++pTo;
    }
}


