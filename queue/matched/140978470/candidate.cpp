struct IAllocator_140978470
{
    void* pAlloc;                                                // 0x00
    void* pRealloc;                                              // 0x08
    void (*pFree)(IAllocator_140978470* pAllocator, void* pMemory);   // 0x10
};

struct Buffer_140978470
{
    char pad0[0x2C];
    int nSize;                          // 0x2C
    void* pMemory;                      // 0x30
    IAllocator_140978470* pAllocator;   // 0x38
};

// 0x0000000140978470
void sub_0000000140978470(Buffer_140978470* pBuffer)
{
    pBuffer->nSize = 0;
    if (pBuffer->pAllocator && pBuffer->pMemory)
    {
        pBuffer->pAllocator->pFree(pBuffer->pAllocator, pBuffer->pMemory);
        pBuffer->pMemory = nullptr;
    }
}
