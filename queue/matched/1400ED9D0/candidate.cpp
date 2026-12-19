struct AllocatorObject_1400EDA80;
struct AllocatorVtbl_1400EDA80
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1400EDA80* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_1400EDA80* pThis, void* pMemory);
};
struct AllocatorObject_1400EDA80
{
    AllocatorVtbl_1400EDA80* pVtbl;
};
AllocatorObject_1400EDA80* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct GrowArray_1400EDA80
{
    unsigned int* pData;                           // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

void* sub_00000001400EDA80(GrowArray_1400EDA80* pArray, unsigned long long nMinimum);   // 0x00000001400EDA80

// Makes room for at least nMinimum 4-byte elements: moves them into new storage and frees the old storage when the
// array owned it.
// 0x00000001400ED9D0
void sub_00000001400ED9D0(GrowArray_1400EDA80* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        unsigned int* pNew = (unsigned int*)sub_00000001400EDA80(pArray, nMinimum);
        unsigned int* pOut = pNew;
        unsigned int* pEnd = pArray->pData + pArray->nCount;
        for (unsigned int* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            *pOut = *pIn;
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_1400EDA80* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}
