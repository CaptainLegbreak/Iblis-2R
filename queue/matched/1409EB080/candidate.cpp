struct IAllocator_1409EB080
{
    void* pAlloc;                                                // 0x00
    void* pRealloc;                                              // 0x08
    void (*pFree)(IAllocator_1409EB080* pAllocator, void* pMemory);   // 0x10
};

struct Buffer_1409EB080
{
    char pad0[0x2C];
    int nSize;                          // 0x2C
    void* pMemory;                      // 0x30
    IAllocator_1409EB080* pAllocator;   // 0x38
};

// 0x00000001409EB080
void sub_00000001409EB080(Buffer_1409EB080* pBuffer)
{
    pBuffer->nSize = 0;
    if (pBuffer->pAllocator && pBuffer->pMemory)
    {
        pBuffer->pAllocator->pFree(pBuffer->pAllocator, pBuffer->pMemory);
        pBuffer->pMemory = nullptr;
    }
}
