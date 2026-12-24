struct AllocatorObject_14088B7D0;
struct AllocatorVtbl_14088B7D0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_14088B7D0* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_14088B7D0* pThis, void* pMemory);
};
struct AllocatorObject_14088B7D0
{
    AllocatorVtbl_14088B7D0* pVtbl;
};
AllocatorObject_14088B7D0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct Element_14088B7D0
{
    int nFirst;                                    // 0x00
    int nSecond;                                   // 0x04
    void* pValue;                                  // 0x08
};

struct GrowArray_14088B7D0
{
    Element_14088B7D0* pData;                      // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_14088B7D0(GrowArray_14088B7D0* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_14088B7D0* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(AllocatorObject_14088B7D0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * sizeof(Element_14088B7D0), 8);
}

inline void Reserve_14088B7D0(GrowArray_14088B7D0* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Element_14088B7D0* pNew = (Element_14088B7D0*)Allocate_14088B7D0(pArray, nMinimum);
        Element_14088B7D0* pOut = pNew;
        Element_14088B7D0* pEnd = pArray->pData + pArray->nCount;
        for (Element_14088B7D0* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_14088B7D0* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}

// Appends { *pFirst, *pSecond, *pValue }, growing the storage by half when full, and returns the new element.
// 0x000000014088B7D0
Element_14088B7D0* sub_000000014088B7D0(GrowArray_14088B7D0* pArray, const int* pSecond, const int* pFirst, void* const* pValue)
{
    if (pArray->nCount == pArray->nCapacity)
        Reserve_14088B7D0(pArray, pArray->nCapacity + 1);
    void* pItem = *pValue;
    Element_14088B7D0* pDest = &pArray->pData[pArray->nCount];
    pDest->nFirst = *pFirst;
    pDest->nSecond = *pSecond;
    pDest->pValue = pItem;
    ++pArray->nCount;
    return pDest;
}
