struct AllocatorObject_1400EDA80;
struct AllocatorVtbl_1400EDA80
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1400EDA80* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorObject_1400EDA80
{
    AllocatorVtbl_1400EDA80* pVtbl;
};
AllocatorObject_1400EDA80* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out so the slot is loaded into a register before the tail call

struct GrowArray_1400EDA80
{
    void* pData;                                   // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

// Grows the capacity by half (at least to the requested count) and allocates storage for that many 4-byte
// elements; the caller moves the elements over.
// 0x00000001400EDA80
void* sub_00000001400EDA80(GrowArray_1400EDA80* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_1400EDA80* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(AllocatorObject_1400EDA80*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * 4, 16);
}
