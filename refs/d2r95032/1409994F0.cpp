struct AllocatorObject_1409994F0;
struct AllocatorVtbl_1409994F0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1409994F0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorObject_1409994F0
{
    AllocatorVtbl_1409994F0* pVtbl;
};
AllocatorObject_1409994F0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out so the slot is loaded into a register before the tail call

struct GrowArray_1409994F0
{
    void* pData;                                   // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

// Grows the capacity by half (at least to the requested count) and allocates storage for that many 16-byte
// elements; the caller moves the elements over.
// 0x00000001409994F0
void* sub_00000001409994F0(GrowArray_1409994F0* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_1409994F0* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(AllocatorObject_1409994F0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * 16, 16);
}
