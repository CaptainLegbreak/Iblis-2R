struct AllocatorObject_1408FCBC0;
struct AllocatorVtbl_1408FCBC0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1408FCBC0* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_1408FCBC0* pThis, void* pMemory);
};
struct AllocatorObject_1408FCBC0
{
    AllocatorVtbl_1408FCBC0* pVtbl;
};
AllocatorObject_1408FCBC0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct Element_1408FCBC0
{
    int nFirst;                                    // 0x00
    int nSecond;                                   // 0x04
    void* pValue;                                  // 0x08
};

struct GrowArray_1408FCBC0
{
    Element_1408FCBC0* pData;                      // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_1408FCBC0(GrowArray_1408FCBC0* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_1408FCBC0* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(AllocatorObject_1408FCBC0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * sizeof(Element_1408FCBC0), 8);
}

inline void Reserve_1408FCBC0(GrowArray_1408FCBC0* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Element_1408FCBC0* pNew = (Element_1408FCBC0*)Allocate_1408FCBC0(pArray, nMinimum);
        Element_1408FCBC0* pOut = pNew;
        Element_1408FCBC0* pEnd = pArray->pData + pArray->nCount;
        for (Element_1408FCBC0* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_1408FCBC0* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}

// Appends { *pFirst, *pSecond, *pValue }, growing the storage by half when full, and returns the new element.
// 0x00000001408FCBC0
Element_1408FCBC0* sub_00000001408FCBC0(GrowArray_1408FCBC0* pArray, const int* pSecond, const int* pFirst, void* const* pValue)
{
    if (pArray->nCount == pArray->nCapacity)
        Reserve_1408FCBC0(pArray, pArray->nCapacity + 1);
    void* pItem = *pValue;
    Element_1408FCBC0* pDest = &pArray->pData[pArray->nCount];
    pDest->nFirst = *pFirst;
    pDest->nSecond = *pSecond;
    pDest->pValue = pItem;
    ++pArray->nCount;
    return pDest;
}
