struct AllocatorObject_14061CD50;
struct AllocatorVtbl_14061CD50
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_14061CD50* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_14061CD50* pThis, void* pMemory);
};
struct AllocatorObject_14061CD50
{
    AllocatorVtbl_14061CD50* pVtbl;
};
AllocatorObject_14061CD50* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct __declspec(align(16)) Quad_14061CD50
{
    float f[4];
};

struct Element_14061CD50
{
    Quad_14061CD50 v0;
    Quad_14061CD50 v1;
    Quad_14061CD50 v2;
    Quad_14061CD50 v3;
    Quad_14061CD50 v4;

};

struct GrowArray_14061CD50
{
    Element_14061CD50* pData;                      // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_14061CD50(GrowArray_14061CD50* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_14061CD50* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(AllocatorObject_14061CD50*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * sizeof(Element_14061CD50), 16);
}

inline void Reserve_14061CD50(GrowArray_14061CD50* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Element_14061CD50* pNew = (Element_14061CD50*)Allocate_14061CD50(pArray, nMinimum);
        Element_14061CD50* pOut = pNew;
        Element_14061CD50* pEnd = pArray->pData + pArray->nCount;
        for (Element_14061CD50* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_14061CD50* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}

// Appends a copy of one 0x50-byte element, growing the storage by half when full, and returns the new element.
// 0x000000014061CD50
Element_14061CD50* sub_000000014061CD50(GrowArray_14061CD50* pArray, const Element_14061CD50* pValue)
{
    if (pArray->nCount == pArray->nCapacity)
        Reserve_14061CD50(pArray, pArray->nCapacity + 1);
    Element_14061CD50* pDest = &pArray->pData[pArray->nCount];
    *pDest = *pValue;
    ++pArray->nCount;
    return pDest;
}
