struct Entry_141035CA0
{
    char aPad[0x114];
    float f114;                             // 0x114
    float f118;                             // 0x118
    char aRest[0x1F8 - 0x11C];
};

struct __declspec(align(16)) Span_141035CA0
{
    Entry_141035CA0* pData;
    unsigned int nCount;

    __forceinline Span_141035CA0() : pData(nullptr), nCount(0) {}
    __forceinline Span_141035CA0(Entry_141035CA0* p, unsigned int n) : pData(p), nCount(n) {}
};

struct Owner_141035CA0
{
    char aPad[0x2B0];
    struct
    {
        Entry_141035CA0* pData;
        unsigned int nCount;
    } tEntries;                             // 0x2B0
};

struct Handle_141035CA0
{
    void* pUnused;
    Owner_141035CA0* pOwner;                // 0x08
};

struct Out_141035CA0
{
    float* pData;
    unsigned int nCount;
};

struct Index_141035CA0
{
    const unsigned char* pData;
    unsigned int nUnused;
    unsigned int nStride;                   // 0x0C
};

__forceinline Span_141035CA0 GetEntries_141035CA0(Handle_141035CA0* pHandle)
{
    if (pHandle && pHandle->pOwner)
        return Span_141035CA0(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    return Span_141035CA0();
}

// Fills each output with the angle of the entry its index names, or a quarter turn when there is none.
// 0x0000000141035CA0
void sub_0000000141035CA0(Out_141035CA0* pOut, Index_141035CA0* pIndex, Handle_141035CA0* pHandle)
{
    Span_141035CA0 tSpan;
    if (pHandle && pHandle->pOwner)
        tSpan = Span_141035CA0(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    const unsigned char* pFrom = pIndex->pData;
    float* pTo = pOut->pData;
    float* pEnd = pTo + pOut->nCount;
    const unsigned int& nEntries = tSpan.nCount;
    while (pTo < pEnd)
    {
        unsigned int n = *(const unsigned int*)pFrom;
        *pTo = n < nEntries ? tSpan.pData[n].f114 : 1.5707964f;
        pFrom += pIndex->nStride;
        ++pTo;
    }
}

