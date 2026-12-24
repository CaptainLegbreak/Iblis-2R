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
// iblis: differs the allocator slot is read into a register before the call, which a C++ virtual call does not give

struct Array_1400E8220
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// assign(): replaces the bytes with [pFirst, pLast), taking a fresh block unless the range fits and the
// top capacity bit is set.
// 0x00000001400E8580
void sub_00000001400E8580(Array_1400E8220* pArray, const char* pFirst, const char* pLast)
{
    unsigned long long nCount = pLast - pFirst;
    if (nCount > pArray->nCapacity || !pArray->bNotOwned)
    {
        Allocator_14081B530* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(Allocator_14081B530*, unsigned long long, unsigned long long) = pAllocator->pFuncs->pfnAlloc;
        pArray->pData = (char*)pfnAlloc(pAllocator, nCount, 16);
        pArray->nCapacity = nCount;
        pArray->bNotOwned = 0;
    }
    char* pDest = pArray->pData;
    while (pFirst != pLast)
        *pDest++ = *pFirst++;
    pArray->nCount = nCount;
}
