struct AllocatorObject_140295B30;
struct AllocatorVtbl_140295B30
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_140295B30* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_140295B30* pThis, void* pMemory);
};
struct AllocatorObject_140295B30
{
    AllocatorVtbl_140295B30* pVtbl;
};
AllocatorObject_140295B30* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct Element_140295B30
{
    unsigned long long aData[0x98 / 8];
};

struct GrowArray_140295B30
{
    Element_140295B30* pData;                      // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_140295B30(GrowArray_140295B30* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_140295B30* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(AllocatorObject_140295B30*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * sizeof(Element_140295B30), 16);
}

// Makes room for at least nMinimum elements (growing by half), moving the elements into the new buffer.
// 0x0000000140295B30
void sub_0000000140295B30(GrowArray_140295B30* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Element_140295B30* pNew = (Element_140295B30*)Allocate_140295B30(pArray, nMinimum);
        Element_140295B30* pOut = pNew;
        Element_140295B30* pEnd = pArray->pData + pArray->nCount;
        for (Element_140295B30* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_140295B30* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}
