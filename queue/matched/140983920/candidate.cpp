struct sub_0000000140983920_Allocator
{
    void* (*pAlloc)(sub_0000000140983920_Allocator* pSelf, unsigned long long nSize);
    void* (*pRealloc)(sub_0000000140983920_Allocator* pSelf, void* pMemory, unsigned long long nSize);
    void (*pFree)(sub_0000000140983920_Allocator* pSelf, void* pMemory);
};

struct sub_0000000140983920_Buffers
{
    sub_0000000140983920_Allocator* pAllocator;
    unsigned char pad8[0x70];
    void* pFirst;
    unsigned char pad80[0x8];
    void* pSecond;
};

// 0x0000000140983920
void sub_0000000140983920(sub_0000000140983920_Buffers* pBuffers)
{
    if (!pBuffers)
        return;
    sub_0000000140983920_Allocator* pAllocator = pBuffers->pAllocator;
    if (pBuffers->pFirst)
        pAllocator->pFree(pAllocator, pBuffers->pFirst);
    pBuffers->pFirst = nullptr;
    if (pBuffers->pSecond)
        pAllocator->pFree(pAllocator, pBuffers->pSecond);
    pBuffers->pSecond = nullptr;
}
