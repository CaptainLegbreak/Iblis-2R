extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct BlockAllocator_14097ED30;
struct BlockAllocatorVtbl_14097ED30
{
    void* pfnSlot0;                                                         // 0x00
    char* (*pfnAlloc)(BlockAllocator_14097ED30* pThis, int nSize);          // 0x08
    void (*pfnFree)(BlockAllocator_14097ED30* pThis, char* pMemory);        // 0x10
};
struct BlockAllocator_14097ED30
{
    BlockAllocatorVtbl_14097ED30* pVtbl;    // 0x00
};

struct SlotBuffer_14097ED30
{
    char* pData;                            // 0x00
    unsigned long long nUsed;               // 0x08
    unsigned long long nCapacity;           // 0x10
    int unk18;                              // 0x18
    int nSlots;                             // 0x1C
    char unk20[0x28 - 0x20];
    char** ppSlotData;                      // 0x28
    int* pSlotSizes;                        // 0x30
    BlockAllocator_14097ED30* pAllocator;   // 0x38
};

// Appends nSize bytes as the contents of slot nSlot, growing the buffer in 1 KB steps (by a quarter each time) when
// needed and moving every slot pointer with it; the source may lie inside the buffer. Returns 0, 6 for a bad slot or
// size, or 0x40 when the allocation fails.
// 0x000000014097ED30
int sub_000000014097ED30(SlotBuffer_14097ED30* pBuffer, int nSlot, const char* pSrc, unsigned int nSize)
{
    if (nSlot < 0 || nSlot >= pBuffer->nSlots)
        return 6;
    unsigned long long nNeed = nSize + pBuffer->nUsed;
    unsigned long long nCapacity = pBuffer->nCapacity;
    if (nNeed > nCapacity)
    {
        char* pOld = pBuffer->pData;
        long long nOffset = pSrc - pOld;
        if (nOffset < 0 || (unsigned long long)nOffset >= nCapacity)
            nOffset = -1;
        do
            nCapacity = (nCapacity + 0x400 + (nCapacity >> 2)) & ~0x3FFull;
        while (nCapacity < nNeed);
        BlockAllocator_14097ED30* pAllocator = pBuffer->pAllocator;
        char* pNew = nullptr;
        if ((int)nCapacity > 0)
        {
            pNew = pAllocator->pVtbl->pfnAlloc(pAllocator, (int)nCapacity);
            if (!pNew)
            {
                pBuffer->pData = pOld;
                return 0x40;
            }
        }
        else if ((int)nCapacity < 0)
        {
            pBuffer->pData = pOld;
            return 6;
        }
        if ((int)nCapacity > 0)
            memset(pNew, 0, (int)nCapacity);
        pBuffer->pData = pNew;
        if (pOld)
        {
            memcpy(pNew, pOld, pBuffer->nCapacity);
            long long nDelta = pBuffer->pData - pOld;
            for (char** ppSlot = pBuffer->ppSlotData; ppSlot < pBuffer->ppSlotData + pBuffer->nSlots; ++ppSlot)
            {
                if (*ppSlot)
                    *ppSlot += nDelta;
            }
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
        }
        pBuffer->nCapacity = nCapacity;
        if (nOffset >= 0)
            pSrc = pBuffer->pData + nOffset;
    }
    pBuffer->ppSlotData[nSlot] = pBuffer->pData + pBuffer->nUsed;
    pBuffer->pSlotSizes[nSlot] = nSize;
    memcpy(pBuffer->pData + pBuffer->nUsed, pSrc, nSize);
    pBuffer->nUsed += nSize;
    return 0;
}
