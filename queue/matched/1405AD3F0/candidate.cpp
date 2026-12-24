struct AllocatorObject_1405AD3F0;
struct AllocatorVtbl_1405AD3F0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1405AD3F0* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_1405AD3F0* pThis, void* pMemory);
};
struct AllocatorObject_1405AD3F0
{
    AllocatorVtbl_1405AD3F0* pVtbl;
};
AllocatorObject_1405AD3F0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct __declspec(align(16)) Quad_1405AD3F0
{
    float f[4];
};

struct Element_1405AD3F0
{
    Quad_1405AD3F0 v0;
    Quad_1405AD3F0 v1;
    Quad_1405AD3F0 v2;
    Quad_1405AD3F0 v3;
    Quad_1405AD3F0 v4;

};

struct GrowArray_1405AD3F0
{
    Element_1405AD3F0* pData;                      // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_1405AD3F0(GrowArray_1405AD3F0* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_1405AD3F0* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(AllocatorObject_1405AD3F0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * sizeof(Element_1405AD3F0), 16);
}

inline void Reserve_1405AD3F0(GrowArray_1405AD3F0* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Element_1405AD3F0* pNew = (Element_1405AD3F0*)Allocate_1405AD3F0(pArray, nMinimum);
        Element_1405AD3F0* pOut = pNew;
        Element_1405AD3F0* pEnd = pArray->pData + pArray->nCount;
        for (Element_1405AD3F0* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_1405AD3F0* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}

// Appends a copy of one 0x50-byte element, growing the storage by half when full, and returns the new element.
// 0x00000001405AD3F0
Element_1405AD3F0* sub_00000001405AD3F0(GrowArray_1405AD3F0* pArray, const Element_1405AD3F0* pValue)
{
    if (pArray->nCount == pArray->nCapacity)
        Reserve_1405AD3F0(pArray, pArray->nCapacity + 1);
    Element_1405AD3F0* pDest = &pArray->pData[pArray->nCount];
    *pDest = *pValue;
    ++pArray->nCount;
    return pDest;
}
