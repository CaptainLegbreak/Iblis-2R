// Sorts one frame's visible items: takes the front buffer and the back buffer of the double-buffered list, lets the
// culler for the view and shadow kinds fill in the keys, then radix-sorts the front one into the back one.
struct RadixItem_140EDF770
{
    unsigned int nKey;                      // 0x00
    unsigned int nValue;                    // 0x04
};
void sub_0000000140EDF770(RadixItem_140EDF770* pBegin, RadixItem_140EDF770* pEnd, RadixItem_140EDF770* pTemp);   // 0x0000000140EDF770

struct Span_140EDF570
{
    RadixItem_140EDF770* pItems;            // 0x00
    unsigned int nCount;                    // 0x08
};
struct Buffer_140EDF570
{
    RadixItem_140EDF770* pItems;            // 0x00
    unsigned long long nCapacity;           // 0x08
};
struct Sorter_140EDF570
{
    char aUnknown000[0x30];
    int nView;                              // 0x30
    char aUnknown034[0x70 - 0x34];
    void* pSource;                          // 0x70
    int nSource;                            // 0x78
    char aUnknown07C[0x84 - 0x7C];
    int nKind;                              // 0x84
    char aUnknown088[0xF8 - 0x88];
    char aBuffers[0x28];                    // 0xF8, two buffers at the next 8-byte boundary
};
struct Job_140EDF570
{
    char aUnknown00[0x70];
    unsigned int nFrame;                    // 0x70
    unsigned int nFirst;                    // 0x74
    unsigned int nCount;                    // 0x78
};
void sub_0000000140F19220(Sorter_140EDF570* pSorter, unsigned int nFirst, unsigned int nCount, const Span_140EDF570& tItems);   // 0x0000000140F19220
void sub_0000000140F195A0(Sorter_140EDF570* pSorter, unsigned int nFirst, unsigned int nCount, const Span_140EDF570& tItems);   // 0x0000000140F195A0
void sub_0000000140F19910(Sorter_140EDF570* pSorter, unsigned int nFirst, unsigned int nCount, const Span_140EDF570& tItems);   // 0x0000000140F19910
void sub_0000000140F19BE0(Sorter_140EDF570* pSorter, unsigned int nFirst, unsigned int nCount, const Span_140EDF570& tItems);   // 0x0000000140F19BE0

inline RadixItem_140EDF770* GetItems_140EDF570(Sorter_140EDF570* pSorter, unsigned int nFrame, unsigned int nFirst)
{
    Buffer_140EDF570* pBuffers = (Buffer_140EDF570*)((unsigned long long)pSorter->aBuffers & ~7ull);
    return &pBuffers[nFrame & 1].pItems[nFirst];
}

inline void Cull_140EDF570(Sorter_140EDF570* pSorter, unsigned int nFirst, unsigned int nCount, const Span_140EDF570& tItems)
{
    if (pSorter->pSource && pSorter->nSource)
    {
        if (pSorter->nKind == 1)
        {
            if (pSorter->nView == 1)
                sub_0000000140F19220(pSorter, nFirst, nCount, tItems);
            else if (pSorter->nView == 2)
                sub_0000000140F195A0(pSorter, nFirst, nCount, tItems);
        }
        else if (pSorter->nKind == 2)
        {
            if (pSorter->nView == 1)
                sub_0000000140F19910(pSorter, nFirst, nCount, tItems);
            else if (pSorter->nView == 2)
                sub_0000000140F19BE0(pSorter, nFirst, nCount, tItems);
        }
    }
}

// 0x0000000140EDF570
void sub_0000000140EDF570(Sorter_140EDF570* pSorter, Job_140EDF570* pJob)
{
    const unsigned int nFrame = pJob->nFrame;
    const unsigned int& nFirst = pJob->nFirst;
    const unsigned int nCount = pJob->nCount;
    RadixItem_140EDF770* pItems = GetItems_140EDF570(pSorter, nFrame, nFirst);
    RadixItem_140EDF770* pTemp = GetItems_140EDF570(pSorter, nFrame - 1, nFirst);
    Cull_140EDF570(pSorter, nFirst, nCount, Span_140EDF570{ pItems, nCount });
    sub_0000000140EDF770(pItems, (RadixItem_140EDF770*)((char*)pItems + nCount * (unsigned int)sizeof(RadixItem_140EDF770)), pTemp);
}
