extern const unsigned long long g_0000000141C49150;   // 0x0000000141C49150

#pragma pack(push, 4)
struct Entry_140FB15B0
{
    char aPad[0x10C];
    unsigned long long tRatio;                 // 0x10C
    char aRest[0x1F8 - 0x114];
};
#pragma pack(pop)

struct __declspec(align(16)) Span_140FB15B0
{
    Entry_140FB15B0* pData;
    unsigned int nCount;

    __forceinline Span_140FB15B0() : pData(nullptr), nCount(0) {}
    __forceinline Span_140FB15B0(Entry_140FB15B0* p, unsigned int n) : pData(p), nCount(n) {}
};

struct Owner_140FB15B0
{
    char aPad[0x2B0];
    struct
    {
        Entry_140FB15B0* pData;
        unsigned int nCount;
    } tEntries;                             // 0x2B0
};

struct Handle_140FB15B0
{
    void* pUnused;
    Owner_140FB15B0* pOwner;                // 0x08
};

struct Out_140FB15B0
{
    unsigned long long* pData;
    unsigned int nCount;
};

struct Index_140FB15B0
{
    const unsigned char* pData;
    unsigned int nUnused;
    unsigned int nStride;                   // 0x0C
};

__forceinline Span_140FB15B0 GetEntries_140FB15B0(Handle_140FB15B0* pHandle)
{
    if (pHandle && pHandle->pOwner)
        return Span_140FB15B0(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    return Span_140FB15B0();
}

// Fills each output with the ratio of the entry its index names, or with the default.
// 0x0000000140FB15B0
void sub_0000000140FB15B0(Out_140FB15B0* pOut, Index_140FB15B0* pIndex, Handle_140FB15B0* pHandle)
{
    Span_140FB15B0 tSpan;
    if (pHandle && pHandle->pOwner)
        tSpan = Span_140FB15B0(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    const unsigned char* pFrom = pIndex->pData;
    unsigned long long* pTo = pOut->pData;
    unsigned long long* pEnd = pTo + pOut->nCount;
    const unsigned int& nEntries = tSpan.nCount;
    while (pTo < pEnd)
    {
        unsigned int n = *(const unsigned int*)pFrom;
        const unsigned long long& tRatio = n < nEntries ? tSpan.pData[n].tRatio : g_0000000141C49150;
        *pTo = tRatio;
        pFrom += pIndex->nStride;
        ++pTo;
    }
}

