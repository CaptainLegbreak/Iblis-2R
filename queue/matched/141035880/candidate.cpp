extern const unsigned long long g_0000000141D38330;   // 0x0000000141D38330

#pragma pack(push, 4)
struct Entry_141035880
{
    char aPad[0x10C];
    unsigned long long tRatio;                 // 0x10C
    char aRest[0x1F8 - 0x114];
};
#pragma pack(pop)

struct __declspec(align(16)) Span_141035880
{
    Entry_141035880* pData;
    unsigned int nCount;

    __forceinline Span_141035880() : pData(nullptr), nCount(0) {}
    __forceinline Span_141035880(Entry_141035880* p, unsigned int n) : pData(p), nCount(n) {}
};

struct Owner_141035880
{
    char aPad[0x2B0];
    struct
    {
        Entry_141035880* pData;
        unsigned int nCount;
    } tEntries;                             // 0x2B0
};

struct Handle_141035880
{
    void* pUnused;
    Owner_141035880* pOwner;                // 0x08
};

struct Out_141035880
{
    unsigned long long* pData;
    unsigned int nCount;
};

struct Index_141035880
{
    const unsigned char* pData;
    unsigned int nUnused;
    unsigned int nStride;                   // 0x0C
};

__forceinline Span_141035880 GetEntries_141035880(Handle_141035880* pHandle)
{
    if (pHandle && pHandle->pOwner)
        return Span_141035880(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    return Span_141035880();
}

// Fills each output with the ratio of the entry its index names, or with the default.
// 0x0000000141035880
void sub_0000000141035880(Out_141035880* pOut, Index_141035880* pIndex, Handle_141035880* pHandle)
{
    Span_141035880 tSpan;
    if (pHandle && pHandle->pOwner)
        tSpan = Span_141035880(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    const unsigned char* pFrom = pIndex->pData;
    unsigned long long* pTo = pOut->pData;
    unsigned long long* pEnd = pTo + pOut->nCount;
    const unsigned int& nEntries = tSpan.nCount;
    while (pTo < pEnd)
    {
        unsigned int n = *(const unsigned int*)pFrom;
        const unsigned long long& tRatio = n < nEntries ? tSpan.pData[n].tRatio : g_0000000141D38330;
        *pTo = tRatio;
        pFrom += pIndex->nStride;
        ++pTo;
    }
}

