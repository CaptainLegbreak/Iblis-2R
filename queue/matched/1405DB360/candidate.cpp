struct AllocatorObject_1405DB360;
struct AllocatorVtbl_1405DB360
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1405DB360* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_1405DB360* pThis, void* pMemory);
};
struct AllocatorObject_1405DB360
{
    AllocatorVtbl_1405DB360* pVtbl;
};
AllocatorObject_1405DB360* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct Pair_1405DB360
{
    float fFirst;
    float fSecond;
};

struct GrowArray_1405DB360
{
    Pair_1405DB360* pData;                           // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

// Makes room for at least nMinimum 8-byte pairs: grows the capacity by half (at least to nMinimum), copies the
// pairs into new storage and frees the old storage when the array owned it.
// 0x00000001405DB360
void sub_00000001405DB360(GrowArray_1405DB360* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
        if (nCapacity < nMinimum)
            nCapacity = nMinimum;
        pArray->nCapacity = nCapacity;
        AllocatorObject_1405DB360* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(AllocatorObject_1405DB360*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
        Pair_1405DB360* pNew = (Pair_1405DB360*)pfnAllocate(pAllocator, nCapacity * sizeof(Pair_1405DB360), 0x10);
        Pair_1405DB360* pOut = pNew;
        Pair_1405DB360* pEnd = pArray->pData + pArray->nCount;
        for (Pair_1405DB360* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_1405DB360* pFreeAllocator = sub_0000000140B3AC60();
            pFreeAllocator->pVtbl->pfnFree(pFreeAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}
