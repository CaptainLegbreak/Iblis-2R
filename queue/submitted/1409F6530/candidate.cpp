struct sub_00000001409F6530_Allocator
{
    void* (*pAlloc)(sub_00000001409F6530_Allocator* pSelf, unsigned long long nSize);
    void* (*pRealloc)(sub_00000001409F6530_Allocator* pSelf, void* pMemory, unsigned long long nSize);
    void (*pFree)(sub_00000001409F6530_Allocator* pSelf, void* pMemory);
};

struct sub_00000001409F6530_Buffers
{
    sub_00000001409F6530_Allocator* pAllocator;
    unsigned char pad8[0x70];
    void* pFirst;
    unsigned char pad80[0x8];
    void* pSecond;
};

// 0x00000001409F6530
void sub_00000001409F6530(sub_00000001409F6530_Buffers* pBuffers)
{
    if (!pBuffers)
        return;
    sub_00000001409F6530_Allocator* pAllocator = pBuffers->pAllocator;
    if (pBuffers->pFirst)
        pAllocator->pFree(pAllocator, pBuffers->pFirst);
    pBuffers->pFirst = nullptr;
    if (pBuffers->pSecond)
        pAllocator->pFree(pAllocator, pBuffers->pSecond);
    pBuffers->pSecond = nullptr;
}
