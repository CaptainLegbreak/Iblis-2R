struct AllocatorObject_14088CB40;
struct AllocatorVtbl_14088CB40
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_14088CB40* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_14088CB40* pThis, void* pMemory);
};
struct AllocatorObject_14088CB40
{
    AllocatorVtbl_14088CB40* pVtbl;
};
AllocatorObject_14088CB40* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct Element_14088CB40
{
    unsigned char nFirst;                          // 0x00
    unsigned char nSecond;                         // 0x01
    int nValue;                                    // 0x04
};

struct GrowArray_14088CB40
{
    Element_14088CB40* pData;                      // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_14088CB40(GrowArray_14088CB40* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_14088CB40* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(AllocatorObject_14088CB40*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * sizeof(Element_14088CB40), 4);
}

inline void Reserve_14088CB40(GrowArray_14088CB40* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Element_14088CB40* pNew = (Element_14088CB40*)Allocate_14088CB40(pArray, nMinimum);
        Element_14088CB40* pOut = pNew;
        Element_14088CB40* pEnd = pArray->pData + pArray->nCount;
        for (Element_14088CB40* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_14088CB40* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}

// Appends { *pFirst, *pSecond, *pValue }, growing the storage by half when full, and returns the new element.
// 0x000000014088CB40
Element_14088CB40* sub_000000014088CB40(GrowArray_14088CB40* pArray, const unsigned char* pFirst, const unsigned char* pSecond, const int* pValue)
{
    if (pArray->nCount == pArray->nCapacity)
        Reserve_14088CB40(pArray, pArray->nCapacity + 1);
    Element_14088CB40* pDest = &pArray->pData[pArray->nCount];
    unsigned char b = *pSecond; unsigned char a = *pFirst;
    pDest->nFirst = a;
    pDest->nSecond = b;
    pDest->nValue = *pValue;
    ++pArray->nCount;
    return pDest;
}
