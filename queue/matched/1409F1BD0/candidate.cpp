struct Allocator_1409F1BD0
{
    void* p00;
    void* p08;
    void (*pfnFree)(Allocator_1409F1BD0* pAllocator, void* pMemory);   // 0x10
};

struct Buffers_1409F1BD0
{
    void* pFirst;                                  // 0x00
    char pad08[0x10];
    unsigned int nMagic;                           // 0x18, 0xDEADBEEF while live
    char pad1C[0x0C];
    void* pSecond;                                 // 0x28
    void* pThird;                                  // 0x30
    Allocator_1409F1BD0* pAllocator;               // 0x38
};

// Frees the three buffers of a live object through its allocator and marks it dead.
// 0x00000001409F1BD0
void sub_00000001409F1BD0(Buffers_1409F1BD0* pBuffers)
{
    Allocator_1409F1BD0* pAllocator = pBuffers->pAllocator;
    if (pBuffers->nMagic == 0xDEADBEEF)
    {
        if (pBuffers->pFirst)
            pAllocator->pfnFree(pAllocator, pBuffers->pFirst);
        pBuffers->pFirst = 0;
        if (pBuffers->pSecond)
            pAllocator->pfnFree(pAllocator, pBuffers->pSecond);
        pBuffers->pSecond = 0;
        if (pBuffers->pThird)
            pAllocator->pfnFree(pAllocator, pBuffers->pThird);
        pBuffers->pThird = 0;
        pBuffers->nMagic = 0;
    }
}
