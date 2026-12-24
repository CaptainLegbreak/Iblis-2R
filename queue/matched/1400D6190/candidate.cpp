struct AllocatorObject_1400D6190;
struct AllocatorVtbl_1400D6190
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1400D6190* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorObject_1400D6190
{
    AllocatorVtbl_1400D6190* pVtbl;
};
AllocatorObject_1400D6190* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's vtable is spelled out so the slot is loaded into a register before the tail call

struct GrowArray_1400D6190
{
    void* pData;                                   // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

// Grows the capacity by half (at least to the requested count) and allocates storage for that many 4-byte
// elements; the caller moves the elements over.
// 0x00000001400D6190
void* sub_00000001400D6190(GrowArray_1400D6190* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    AllocatorObject_1400D6190* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(AllocatorObject_1400D6190*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    return pfnAllocate(pAllocator, nCapacity * 4, 16);
}
