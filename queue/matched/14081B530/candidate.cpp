struct Allocator_14081B530;
struct AllocatorFuncs_14081B530
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_14081B530* pAllocator, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_14081B530
{
    AllocatorFuncs_14081B530* pFuncs;
};
Allocator_14081B530* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator is called through its function table here

struct Array_14081B530
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x000000014081B530
void* sub_000000014081B530(Array_14081B530* pArray, unsigned long long nMinCapacity)
{
    unsigned long long nCapacity = pArray->nCapacity + pArray->nCapacity / 2;
    if (nCapacity < nMinCapacity)
        nCapacity = nMinCapacity;
    pArray->nCapacity = nCapacity;
    Allocator_14081B530* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(Allocator_14081B530*, unsigned long long, unsigned long long) = pAllocator->pFuncs->pfnAlloc;
    return pfnAlloc(pAllocator, nCapacity * 8, 8);
}
