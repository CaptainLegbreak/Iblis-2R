struct Allocator_14005CE30;
struct AllocatorVtbl_14005CE30
{
    void* pSlot0;
    void* (*Alloc)(Allocator_14005CE30* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_14005CE30
{
    AllocatorVtbl_14005CE30* pVtbl;
};
Allocator_14005CE30* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator is seen here through its raw vtable, because the retail code loads the slot into a register before the tail jump

struct Array_14005CE30
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the capacity by half (at least to the requested count) and allocates that many 0x28-byte elements.
// 0x000000014005CE30
void* sub_000000014005CE30(Array_14005CE30* pArray, unsigned long long nRequired)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pArray->nCapacity = nCapacity;
    Allocator_14005CE30* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(Allocator_14005CE30*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nCapacity * 0x28, 0x10);
}
