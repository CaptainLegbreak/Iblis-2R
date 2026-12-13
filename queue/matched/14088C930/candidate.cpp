struct Allocator_14088C930;
struct AllocatorFuncs_14088C930
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_14088C930* pAllocator, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_14088C930
{
    AllocatorFuncs_14088C930* pFuncs;
};
Allocator_14088C930* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is called through its function table here

struct Array_14088C930
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x000000014088C930
void* sub_000000014088C930(Array_14088C930* pArray, unsigned long long nMinCapacity)
{
    unsigned long long nCapacity = pArray->nCapacity + pArray->nCapacity / 2;
    if (nCapacity < nMinCapacity)
        nCapacity = nMinCapacity;
    pArray->nCapacity = nCapacity;
    Allocator_14088C930* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(Allocator_14088C930*, unsigned long long, unsigned long long) = pAllocator->pFuncs->pfnAlloc;
    return pfnAlloc(pAllocator, nCapacity * 8, 8);
}
