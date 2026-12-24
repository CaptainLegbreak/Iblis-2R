// Sorts one frame's visible items: takes the front buffer and the back buffer of the double-buffered list, lets the
// culler for the view and shadow kinds fill in the keys, then radix-sorts the front one into the back one.
struct RadixItem_140E5B4A0
{
    unsigned int nKey;                      // 0x00
    unsigned int nValue;                    // 0x04
};
void sub_0000000140E5B4A0(RadixItem_140E5B4A0* pBegin, RadixItem_140E5B4A0* pEnd, RadixItem_140E5B4A0* pTemp);   // 0x0000000140E5B4A0

struct Span_140E5B2A0
{
    RadixItem_140E5B4A0* pItems;            // 0x00
    unsigned int nCount;                    // 0x08
};
struct Buffer_140E5B2A0
{
    RadixItem_140E5B4A0* pItems;            // 0x00
    unsigned long long nCapacity;           // 0x08
};
struct Sorter_140E5B2A0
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
struct Job_140E5B2A0
{
    char aUnknown00[0x70];
    unsigned int nFrame;                    // 0x70
    unsigned int nFirst;                    // 0x74
    unsigned int nCount;                    // 0x78
};
void sub_0000000140E94EF0(Sorter_140E5B2A0* pSorter, unsigned int nFirst, unsigned int nCount, const Span_140E5B2A0& tItems);   // 0x0000000140E94EF0
void sub_0000000140E95270(Sorter_140E5B2A0* pSorter, unsigned int nFirst, unsigned int nCount, const Span_140E5B2A0& tItems);   // 0x0000000140E95270
void sub_0000000140E955E0(Sorter_140E5B2A0* pSorter, unsigned int nFirst, unsigned int nCount, const Span_140E5B2A0& tItems);   // 0x0000000140E955E0
void sub_0000000140E958B0(Sorter_140E5B2A0* pSorter, unsigned int nFirst, unsigned int nCount, const Span_140E5B2A0& tItems);   // 0x0000000140E958B0

inline RadixItem_140E5B4A0* GetItems_140E5B2A0(Sorter_140E5B2A0* pSorter, unsigned int nFrame, unsigned int nFirst)
{
    Buffer_140E5B2A0* pBuffers = (Buffer_140E5B2A0*)((unsigned long long)pSorter->aBuffers & ~7ull);
    return &pBuffers[nFrame & 1].pItems[nFirst];
}

inline void Cull_140E5B2A0(Sorter_140E5B2A0* pSorter, unsigned int nFirst, unsigned int nCount, const Span_140E5B2A0& tItems)
{
    if (pSorter->pSource && pSorter->nSource)
    {
        if (pSorter->nKind == 1)
        {
            if (pSorter->nView == 1)
                sub_0000000140E94EF0(pSorter, nFirst, nCount, tItems);
            else if (pSorter->nView == 2)
                sub_0000000140E95270(pSorter, nFirst, nCount, tItems);
        }
        else if (pSorter->nKind == 2)
        {
            if (pSorter->nView == 1)
                sub_0000000140E955E0(pSorter, nFirst, nCount, tItems);
            else if (pSorter->nView == 2)
                sub_0000000140E958B0(pSorter, nFirst, nCount, tItems);
        }
    }
}

// 0x0000000140E5B2A0
void sub_0000000140E5B2A0(Sorter_140E5B2A0* pSorter, Job_140E5B2A0* pJob)
{
    const unsigned int nFrame = pJob->nFrame;
    const unsigned int& nFirst = pJob->nFirst;
    const unsigned int nCount = pJob->nCount;
    RadixItem_140E5B4A0* pItems = GetItems_140E5B2A0(pSorter, nFrame, nFirst);
    RadixItem_140E5B4A0* pTemp = GetItems_140E5B2A0(pSorter, nFrame - 1, nFirst);
    Cull_140E5B2A0(pSorter, nFirst, nCount, Span_140E5B2A0{ pItems, nCount });
    sub_0000000140E5B4A0(pItems, (RadixItem_140E5B4A0*)((char*)pItems + nCount * (unsigned int)sizeof(RadixItem_140E5B4A0)), pTemp);
}
