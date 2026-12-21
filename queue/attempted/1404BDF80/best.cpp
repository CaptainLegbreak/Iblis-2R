struct AllocatorObject_1404BDF80;
struct AllocatorVtbl_1404BDF80
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1404BDF80* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_1404BDF80* pThis, void* pMemory);
};
struct AllocatorObject_1404BDF80
{
    AllocatorVtbl_1404BDF80* pVtbl;
};
AllocatorObject_1404BDF80* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct Element_1404BDF80
{
    unsigned long long aData[5];
};

struct GrowArray_1404BDF80
{
    Element_1404BDF80* pData;                      // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_1404BDF80(GrowArray_1404BDF80* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_1404BDF80* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(AllocatorObject_1404BDF80*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * sizeof(Element_1404BDF80), 16);
}

inline void Reserve_1404BDF80(GrowArray_1404BDF80* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Element_1404BDF80* pNew = (Element_1404BDF80*)Allocate_1404BDF80(pArray, nMinimum);
        Element_1404BDF80* pOut = pNew;
        Element_1404BDF80* pEnd = pArray->pData + pArray->nCount;
        for (Element_1404BDF80* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_1404BDF80* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}

// Appends a copy of one 0x28-byte element, growing the storage by half when full; the value may live in the array.
// 0x00000001404BDF80
void sub_00000001404BDF80(GrowArray_1404BDF80* pArray, const Element_1404BDF80* pValue)
{
    long long nIndex = pValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        Reserve_1404BDF80(pArray, pArray->nCapacity + 1);
    Element_1404BDF80* pDest = &pArray->pData[pArray->nCount];
    if ((unsigned long long)nIndex < pArray->nCount)
        *pDest = pArray->pData[nIndex];
    else
        *pDest = *pValue;
    ++pArray->nCount;
}
