struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct WideBuffer_140267EB0
{
    unsigned short* pData;      // 0x00
    unsigned long long nSize;   // 0x08
    long long nCapacity;        // 0x10
};

// Copies the buffer's characters to pDest, then frees the buffer when it owns its memory.
// 0x0000000140267EB0
void sub_0000000140267EB0(WideBuffer_140267EB0* pBuffer, unsigned short* pDest)
{
    for (unsigned short* pIt = pBuffer->pData, *pEnd = pBuffer->pData + pBuffer->nSize; pIt != pEnd; ++pIt)
        *pDest++ = *pIt;
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pBuffer->pData = 0;
    }
}
