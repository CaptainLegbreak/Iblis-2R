struct AllocatorObject_14064AB10;
struct AllocatorVtbl_14064AB10
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_14064AB10* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_14064AB10* pThis, void* pMemory);
};
struct AllocatorObject_14064AB10
{
    AllocatorVtbl_14064AB10* pVtbl;
};
AllocatorObject_14064AB10* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct Pair_14064AB10
{
    float fFirst;
    float fSecond;
};

struct GrowArray_14064AB10
{
    Pair_14064AB10* pData;                           // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

// Makes room for at least nMinimum 8-byte pairs: grows the capacity by half (at least to nMinimum), copies the
// pairs into new storage and frees the old storage when the array owned it.
// 0x000000014064AB10
void sub_000000014064AB10(GrowArray_14064AB10* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
        if (nCapacity < nMinimum)
            nCapacity = nMinimum;
        pArray->nCapacity = nCapacity;
        AllocatorObject_14064AB10* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(AllocatorObject_14064AB10*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
        Pair_14064AB10* pNew = (Pair_14064AB10*)pfnAllocate(pAllocator, nCapacity * sizeof(Pair_14064AB10), 0x10);
        Pair_14064AB10* pOut = pNew;
        Pair_14064AB10* pEnd = pArray->pData + pArray->nCount;
        for (Pair_14064AB10* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_14064AB10* pFreeAllocator = sub_0000000140BB4BD0();
            pFreeAllocator->pVtbl->pfnFree(pFreeAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}
