struct Ratio_140FB1650
{
    int nNumerator;                         // 0x00
    int nDenominator;                       // 0x04
};
extern const unsigned long long g_0000000141C49150;   // 0x0000000141C49150

#pragma pack(push, 4)
struct Entry_140FB1650
{
    char aPad[0x10C];
    Ratio_140FB1650 tRatio;                 // 0x10C
    char aRest[0x1F8 - 0x114];
};
#pragma pack(pop)

struct __declspec(align(16)) Span_140FB1650
{
    Entry_140FB1650* pData;
    unsigned int nCount;

    __forceinline Span_140FB1650() : pData(nullptr), nCount(0) {}
    __forceinline Span_140FB1650(Entry_140FB1650* p, unsigned int n) : pData(p), nCount(n) {}
};

struct Owner_140FB1650
{
    char aPad[0x2B0];
    struct
    {
        Entry_140FB1650* pData;
        unsigned int nCount;
    } tEntries;                             // 0x2B0
};

struct Handle_140FB1650
{
    void* pUnused;
    Owner_140FB1650* pOwner;                // 0x08
};

struct Out_140FB1650
{
    float* pData;
    unsigned int nCount;
};

struct Index_140FB1650
{
    const unsigned char* pData;
    unsigned int nUnused;
    unsigned int nStride;                   // 0x0C
};

__forceinline Span_140FB1650 GetEntries_140FB1650(Handle_140FB1650* pHandle)
{
    if (pHandle && pHandle->pOwner)
        return Span_140FB1650(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    return Span_140FB1650();
}

// Fills each output with the ratio of the entry its index names, or of the default.
// 0x0000000140FB1650
void sub_0000000140FB1650(Out_140FB1650* pOut, Index_140FB1650* pIndex, Handle_140FB1650* pHandle)
{
    Span_140FB1650 tSpan;
    if (pHandle && pHandle->pOwner)
        tSpan = Span_140FB1650(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    const unsigned char* pFrom = pIndex->pData;
    float* pTo = pOut->pData;
    float* pEnd = pTo + pOut->nCount;
    const unsigned int& nEntries = tSpan.nCount;
    while (pTo < pEnd)
    {
        unsigned int n = *(const unsigned int*)pFrom;
        const Ratio_140FB1650& tRatio = n < nEntries ? tSpan.pData[n].tRatio : (*(const Ratio_140FB1650*)&g_0000000141C49150);
        *pTo = (float)tRatio.nNumerator / (float)tRatio.nDenominator;
        pFrom += pIndex->nStride;
        ++pTo;
    }
}

