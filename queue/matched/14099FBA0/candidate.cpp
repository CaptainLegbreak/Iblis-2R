// 0x000000014099FBA0  frees the five buffers through the owner's allocator callbacks and detaches the allocator

struct Allocator_14099FBA0
{
    void* pUser;                                                    // 0x00
    void* (*pfnAlloc)(Allocator_14099FBA0* pAllocator, unsigned long long nSize);   // 0x08
    void (*pfnFree)(Allocator_14099FBA0* pAllocator, void* pMemory);  // 0x10
};

struct Buffers_14099FBA0
{
    Allocator_14099FBA0* pAllocator;    // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
};

inline void FreeBuffer_14099FBA0(Allocator_14099FBA0* pAllocator, void*& rpMemory)
{
    if (rpMemory)
        pAllocator->pfnFree(pAllocator, rpMemory);
    rpMemory = 0;
}

// 0x000000014099FBA0
void sub_000000014099FBA0(Buffers_14099FBA0* pBuffers)
{
    Allocator_14099FBA0* pAllocator = pBuffers->pAllocator;
    if (!pAllocator)
        return;
    if (pBuffers->p30)
        pAllocator->pfnFree(pAllocator, pBuffers->p30);
    pBuffers->p30 = 0;
    if (pBuffers->p28)
        pAllocator->pfnFree(pAllocator, pBuffers->p28);
    pBuffers->p28 = 0;
    if (pBuffers->p18)
        pAllocator->pfnFree(pAllocator, pBuffers->p18);
    pBuffers->p18 = 0;
    if (pBuffers->p10)
        pAllocator->pfnFree(pAllocator, pBuffers->p10);
    pBuffers->p10 = 0;
    if (pBuffers->p20)
        pAllocator->pfnFree(pAllocator, pBuffers->p20);
    pBuffers->p20 = 0;
    pBuffers->p08 = 0;
    pBuffers->pAllocator = 0;
}
