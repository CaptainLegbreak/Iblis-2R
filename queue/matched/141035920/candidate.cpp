struct Ratio_141035920
{
    int nNumerator;                         // 0x00
    int nDenominator;                       // 0x04
};
extern const unsigned long long g_0000000141D38330;   // 0x0000000141D38330

#pragma pack(push, 4)
struct Entry_141035920
{
    char aPad[0x10C];
    Ratio_141035920 tRatio;                 // 0x10C
    char aRest[0x1F8 - 0x114];
};
#pragma pack(pop)

struct __declspec(align(16)) Span_141035920
{
    Entry_141035920* pData;
    unsigned int nCount;

    __forceinline Span_141035920() : pData(nullptr), nCount(0) {}
    __forceinline Span_141035920(Entry_141035920* p, unsigned int n) : pData(p), nCount(n) {}
};

struct Owner_141035920
{
    char aPad[0x2B0];
    struct
    {
        Entry_141035920* pData;
        unsigned int nCount;
    } tEntries;                             // 0x2B0
};

struct Handle_141035920
{
    void* pUnused;
    Owner_141035920* pOwner;                // 0x08
};

struct Out_141035920
{
    float* pData;
    unsigned int nCount;
};

struct Index_141035920
{
    const unsigned char* pData;
    unsigned int nUnused;
    unsigned int nStride;                   // 0x0C
};

__forceinline Span_141035920 GetEntries_141035920(Handle_141035920* pHandle)
{
    if (pHandle && pHandle->pOwner)
        return Span_141035920(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    return Span_141035920();
}

// Fills each output with the ratio of the entry its index names, or of the default.
// 0x0000000141035920
void sub_0000000141035920(Out_141035920* pOut, Index_141035920* pIndex, Handle_141035920* pHandle)
{
    Span_141035920 tSpan;
    if (pHandle && pHandle->pOwner)
        tSpan = Span_141035920(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    const unsigned char* pFrom = pIndex->pData;
    float* pTo = pOut->pData;
    float* pEnd = pTo + pOut->nCount;
    const unsigned int& nEntries = tSpan.nCount;
    while (pTo < pEnd)
    {
        unsigned int n = *(const unsigned int*)pFrom;
        const Ratio_141035920& tRatio = n < nEntries ? tSpan.pData[n].tRatio : (*(const Ratio_141035920*)&g_0000000141D38330);
        *pTo = (float)tRatio.nNumerator / (float)tRatio.nDenominator;
        pFrom += pIndex->nStride;
        ++pTo;
    }
}

