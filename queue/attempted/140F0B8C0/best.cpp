// Walks a paged slot array (pages of 512 pointers): skips forward from *pIndex to the first used slot, then counts
// used slots from there until it has seen as many as the array holds, leaving in *pEnd the index just past the last.
struct PagedArray_140F0B8C0
{
    void*** pppPages;                       // 0x00
    char _pad08[0x08];
    unsigned int nPages;                    // 0x10
    char _pad14[0x04];
    unsigned int nCount;                    // 0x18
};

// 0x0000000140F0B8C0
void sub_0000000140F0B8C0(void* pThis, PagedArray_140F0B8C0* pArray, unsigned int* pIndex, unsigned int* pEnd)
{
    void*** pppPages = pArray->pppPages;
    unsigned int nLimit = pArray->nPages << 9;
    void** ppSlots = *pppPages;
    while (*pIndex < nLimit)
    {
        void** ppSlot = ppSlots;
        for (unsigned int i = 0; i < 0x200; ++i, ++ppSlot)
        {
            if (*ppSlot)
            {
                *pIndex += i;
                goto Found;
            }
        }
        *pIndex += 0x200;
        if (*pIndex < nLimit)
            ppSlots = &pppPages[*pIndex >> 9][*pIndex & 0x1FF];
    }
Found:
    unsigned int nCount = pArray->nCount;
    unsigned int nSlot = *pIndex & 0x1FF;
    unsigned int nFound = 0;
    *pEnd = *pIndex - nSlot;
    for (;;)
    {
        for (; nSlot < 0x200; ++nSlot)
        {
            if (ppSlots[nSlot] && ++nFound == nCount)
            {
                *pEnd += nSlot + 1;
                return;
            }
        }
        nSlot = 0;
        *pEnd += 0x200;
        if (*pIndex < nLimit)
            ppSlots = &pppPages[*pEnd >> 9][*pEnd & 0x1FF];
    }
}
