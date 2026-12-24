struct Allocator_14081B530;
struct AllocatorFuncs_14081B530
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_14081B530* pAllocator, unsigned long long nSize, unsigned long long nAlign);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_14081B530* pAllocator, void* pMemory);   // 0x20
};
struct Allocator_14081B530
{
    AllocatorFuncs_14081B530* pFuncs;
};
Allocator_14081B530* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator is called through its function table here

struct Array_1407E3E50
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void* sub_000000014081B530(Array_1407E3E50* pArray, unsigned long long nMinCapacity);   // 0x000000014081B530

// reserve(): grows the storage to hold nCapacity entries, moving the entries over and freeing the old block
// when the array owned it.
// 0x000000014081A580
void sub_000000014081A580(Array_1407E3E50* pArray, unsigned long long nCapacity)
{
    if (nCapacity <= pArray->nCapacity)
        return;
    void** pNew = (void**)sub_000000014081B530(pArray, nCapacity);
    void** pDest = pNew;
    void** pEnd = pArray->pData + pArray->nCount;
    for (void** pSrc = pArray->pData; pSrc != pEnd; ++pSrc)
        *pDest++ = *pSrc;
    if (!pArray->bNotOwned)
    {
        void** pOld = pArray->pData;
        Allocator_14081B530* pAllocator = sub_0000000140B3AC60();
        pAllocator->pFuncs->pfnFree(pAllocator, pOld);
    }
    pArray->pData = pNew;
    pArray->bNotOwned = 0;
}
