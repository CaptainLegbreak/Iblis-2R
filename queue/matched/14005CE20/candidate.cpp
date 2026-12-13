struct Allocator_14005CE20;
struct AllocatorVtbl_14005CE20
{
    void* pSlot0;
    void* (*Alloc)(Allocator_14005CE20* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_14005CE20
{
    AllocatorVtbl_14005CE20* pVtbl;
};
Allocator_14005CE20* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is seen here through its raw vtable, because the retail code loads the slot into a register before the tail jump

struct Array_14005CE20
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the capacity by half (at least to the requested count) and allocates that many 0x28-byte elements.
// 0x000000014005CE20
void* sub_000000014005CE20(Array_14005CE20* pArray, unsigned long long nRequired)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pArray->nCapacity = nCapacity;
    Allocator_14005CE20* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(Allocator_14005CE20*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nCapacity * 0x28, 0x10);
}
