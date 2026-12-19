struct Allocator_14088C930;
struct AllocatorFuncs_14088C930
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_14088C930* pAllocator, unsigned long long nSize, unsigned long long nAlign);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_14088C930* pAllocator, void* pMemory);   // 0x20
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
void* sub_000000014088C930(Array_14088C930* pArray, unsigned long long nMinCapacity);   // 0x000000014088C930

// reserve(): grows the storage to hold nCapacity entries, moving the entries over and freeing the old block
// when the array owned it.
// 0x000000014088B980
void sub_000000014088B980(Array_14088C930* pArray, unsigned long long nCapacity)
{
    if (nCapacity <= pArray->nCapacity)
        return;
    void** pNew = (void**)sub_000000014088C930(pArray, nCapacity);
    void** pDest = pNew;
    void** pEnd = pArray->pData + pArray->nCount;
    for (void** pSrc = pArray->pData; pSrc != pEnd; ++pSrc)
        *pDest++ = *pSrc;
    if (!pArray->bNotOwned)
    {
        void** pOld = pArray->pData;
        Allocator_14088C930* pAllocator = sub_0000000140BB4BD0();
        pAllocator->pFuncs->pfnFree(pAllocator, pOld);
    }
    pArray->pData = pNew;
    pArray->bNotOwned = 0;
}
