struct Entry_140FB1B40
{
    char aPad[0x114];
    float f114;                             // 0x114
    float f118;                             // 0x118
    char aRest[0x1F8 - 0x11C];
};

struct __declspec(align(16)) Span_140FB1B40
{
    Entry_140FB1B40* pData;
    unsigned int nCount;

    __forceinline Span_140FB1B40() : pData(nullptr), nCount(0) {}
    __forceinline Span_140FB1B40(Entry_140FB1B40* p, unsigned int n) : pData(p), nCount(n) {}
};

struct Owner_140FB1B40
{
    char aPad[0x2B0];
    struct
    {
        Entry_140FB1B40* pData;
        unsigned int nCount;
    } tEntries;                             // 0x2B0
};

struct Handle_140FB1B40
{
    void* pUnused;
    Owner_140FB1B40* pOwner;                // 0x08
};

struct Out_140FB1B40
{
    float* pData;
    unsigned int nCount;
};

struct Index_140FB1B40
{
    const unsigned char* pData;
    unsigned int nUnused;
    unsigned int nStride;                   // 0x0C
};

__forceinline Span_140FB1B40 GetEntries_140FB1B40(Handle_140FB1B40* pHandle)
{
    if (pHandle && pHandle->pOwner)
        return Span_140FB1B40(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    return Span_140FB1B40();
}

// Fills each output with the angle of the entry its index names, or a quarter turn when there is none.
// 0x0000000140FB1B40
void sub_0000000140FB1B40(Out_140FB1B40* pOut, Index_140FB1B40* pIndex, Handle_140FB1B40* pHandle)
{
    Span_140FB1B40 tSpan;
    if (pHandle && pHandle->pOwner)
        tSpan = Span_140FB1B40(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    const unsigned char* pFrom = pIndex->pData;
    float* pTo = pOut->pData;
    float* pEnd = pTo + pOut->nCount;
    const unsigned int& nEntries = tSpan.nCount;
    while (pTo < pEnd)
    {
        unsigned int n = *(const unsigned int*)pFrom;
        *pTo = n < nEntries ? tSpan.pData[n].f118 : 1.5707964f;
        pFrom += pIndex->nStride;
        ++pTo;
    }
}

