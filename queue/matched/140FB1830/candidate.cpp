struct Entry_140FB1830
{
    char aPad[0x114];
    float f114;                             // 0x114
    float f118;                             // 0x118
    char aRest[0x1F8 - 0x11C];
};

struct __declspec(align(16)) Span_140FB1830
{
    Entry_140FB1830* pData;
    unsigned int nCount;

    __forceinline Span_140FB1830() : pData(nullptr), nCount(0) {}
    __forceinline Span_140FB1830(Entry_140FB1830* p, unsigned int n) : pData(p), nCount(n) {}
};

struct Owner_140FB1830
{
    char aPad[0x2B0];
    struct
    {
        Entry_140FB1830* pData;
        unsigned int nCount;
    } tEntries;                             // 0x2B0
};

struct Handle_140FB1830
{
    void* pUnused;
    Owner_140FB1830* pOwner;                // 0x08
};

struct Out_140FB1830
{
    float* pData;
    unsigned int nCount;
};

struct Index_140FB1830
{
    const unsigned char* pData;
    unsigned int nUnused;
    unsigned int nStride;                   // 0x0C
};

__forceinline Span_140FB1830 GetEntries_140FB1830(Handle_140FB1830* pHandle)
{
    if (pHandle && pHandle->pOwner)
        return Span_140FB1830(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    return Span_140FB1830();
}

#include <xmmintrin.h>
__forceinline float Larger_140FB1830(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// Fills each output with the larger angle of the entry its index names, or a quarter turn when there is none.
// 0x0000000140FB1830
void sub_0000000140FB1830(Out_140FB1830* pOut, Index_140FB1830* pIndex, Handle_140FB1830* pHandle)
{
    Span_140FB1830 tSpan;
    if (pHandle && pHandle->pOwner)
        tSpan = Span_140FB1830(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    float* pTo = pOut->pData;
    float* pEnd = pTo + pOut->nCount;
    const unsigned char* pFrom = pIndex->pData;
    const unsigned int& nEntries = tSpan.nCount;
    while (pTo < pEnd)
    {
        unsigned int n = *(const unsigned int*)pFrom;
        *pTo = n < nEntries ? Larger_140FB1830(tSpan.pData[n].f114, tSpan.pData[n].f118) : 1.5707964f;
        pFrom += pIndex->nStride;
        ++pTo;
    }
}


