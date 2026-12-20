struct AllocatorObject_1402DD8A0;
struct AllocatorVtbl_1402DD8A0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1402DD8A0* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_1402DD8A0* pThis, void* pMemory);
};
struct AllocatorObject_1402DD8A0
{
    AllocatorVtbl_1402DD8A0* pVtbl;
};
AllocatorObject_1402DD8A0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct Element_1402DD8A0
{
    unsigned long long aData[0x98 / 8];
};

struct GrowArray_1402DD8A0
{
    Element_1402DD8A0* pData;                      // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_1402DD8A0(GrowArray_1402DD8A0* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_1402DD8A0* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(AllocatorObject_1402DD8A0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * sizeof(Element_1402DD8A0), 16);
}

// Makes room for at least nMinimum elements (growing by half), moving the elements into the new buffer.
// 0x00000001402DD8A0
void sub_00000001402DD8A0(GrowArray_1402DD8A0* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Element_1402DD8A0* pNew = (Element_1402DD8A0*)Allocate_1402DD8A0(pArray, nMinimum);
        Element_1402DD8A0* pOut = pNew;
        Element_1402DD8A0* pEnd = pArray->pData + pArray->nCount;
        for (Element_1402DD8A0* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_1402DD8A0* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}
