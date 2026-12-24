struct AllocatorObject_14081B740;
struct AllocatorVtbl_14081B740
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_14081B740* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_14081B740* pThis, void* pMemory);
};
struct AllocatorObject_14081B740
{
    AllocatorVtbl_14081B740* pVtbl;
};
AllocatorObject_14081B740* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct Element_14081B740
{
    unsigned char nFirst;                          // 0x00
    unsigned char nSecond;                         // 0x01
    int nValue;                                    // 0x04
};

struct GrowArray_14081B740
{
    Element_14081B740* pData;                      // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_14081B740(GrowArray_14081B740* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_14081B740* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(AllocatorObject_14081B740*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * sizeof(Element_14081B740), 4);
}

inline void Reserve_14081B740(GrowArray_14081B740* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Element_14081B740* pNew = (Element_14081B740*)Allocate_14081B740(pArray, nMinimum);
        Element_14081B740* pOut = pNew;
        Element_14081B740* pEnd = pArray->pData + pArray->nCount;
        for (Element_14081B740* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_14081B740* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}

// Appends { *pFirst, *pSecond, *pValue }, growing the storage by half when full, and returns the new element.
// 0x000000014081B740
Element_14081B740* sub_000000014081B740(GrowArray_14081B740* pArray, const unsigned char* pFirst, const unsigned char* pSecond, const int* pValue)
{
    if (pArray->nCount == pArray->nCapacity)
        Reserve_14081B740(pArray, pArray->nCapacity + 1);
    Element_14081B740* pDest = &pArray->pData[pArray->nCount];
    unsigned char b = *pSecond; unsigned char a = *pFirst;
    pDest->nFirst = a;
    pDest->nSecond = b;
    pDest->nValue = *pValue;
    ++pArray->nCount;
    return pDest;
}
