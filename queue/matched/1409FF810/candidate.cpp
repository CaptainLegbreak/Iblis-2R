struct Allocator_1409FF810
{
    void* pContext;                                                  // 0x00
    void* (*pfnAlloc)(Allocator_1409FF810* pThis, unsigned long long nSize);   // 0x08
    void (*pfnFree)(Allocator_1409FF810* pThis, void* pMemory);     // 0x10
};

struct Buffers_1409FF810
{
    void* p00;          // 0x00
    void* p08;          // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    int n20;            // 0x20
    void* p28;          // 0x28
    void* p30;          // 0x30
};

// Frees the three buffers through the allocator's free callback and clears the fields that describe them.
// 0x00000001409FF810
void sub_00000001409FF810(Buffers_1409FF810* pBuffers, Allocator_1409FF810* pAllocator)
{
    if (pBuffers->p28)
        pAllocator->pfnFree(pAllocator, pBuffers->p28);
    pBuffers->p28 = nullptr;
    pBuffers->n20 = 0;
    pBuffers->p30 = nullptr;
    if (pBuffers->p10)
        pAllocator->pfnFree(pAllocator, pBuffers->p10);
    pBuffers->p10 = nullptr;
    if (pBuffers->p08)
        pAllocator->pfnFree(pAllocator, pBuffers->p08);
    pBuffers->p08 = nullptr;
    pBuffers->p00 = nullptr;
    pBuffers->p18 = nullptr;
}
