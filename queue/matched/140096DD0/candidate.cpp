struct AllocatorObject_140096DD0;
struct AllocatorVtbl_140096DD0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_140096DD0* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_140096DD0* pThis, void* pMemory);
};
struct AllocatorObject_140096DD0
{
    AllocatorVtbl_140096DD0* pVtbl;
};
AllocatorObject_140096DD0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit


struct Element_140096DD0
{
    void* pValue;
};

struct GrowArray_140096DD0
{
    Element_140096DD0* pData;                      // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_140096DD0(GrowArray_140096DD0* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_140096DD0* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(AllocatorObject_140096DD0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * sizeof(Element_140096DD0), 16);
}

inline void Reserve_140096DD0(GrowArray_140096DD0* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Element_140096DD0* pNew = (Element_140096DD0*)Allocate_140096DD0(pArray, nMinimum);
        Element_140096DD0* pOut = pNew;
        Element_140096DD0* pEnd = pArray->pData + pArray->nCount;
        for (Element_140096DD0* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_140096DD0* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}

// Appends a copy of one 8-byte element, growing the storage by half when full, and returns the new element.
// 0x0000000140096DD0
Element_140096DD0* sub_0000000140096DD0(GrowArray_140096DD0* pArray, const Element_140096DD0* pValue)
{
    if (pArray->nCount == pArray->nCapacity)
        Reserve_140096DD0(pArray, pArray->nCapacity + 1);
    Element_140096DD0* pDest = &pArray->pData[pArray->nCount];
    *pDest = *pValue;
    ++pArray->nCount;
    return pDest;
}


