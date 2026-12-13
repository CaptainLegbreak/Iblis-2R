// 0x0000000140539C10  lane 2r-djd1 (same shape as 0x1401048D0)
struct Allocator_140539C10;
struct AllocatorVtbl_140539C10
{
    void* pSlot0;
    void* (*Alloc)(Allocator_140539C10* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_140539C10
{
    AllocatorVtbl_140539C10* pVtbl;
};
Allocator_140539C10* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is seen here through its raw vtable, because the retail code loads the slot into a register before the tail jump

struct Array_140539C10
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the capacity by half (at least to the requested count) and allocates that many 0x20-byte elements.
// 0x0000000140539C10
void* sub_0000000140539C10(Array_140539C10* pArray, unsigned long long nRequired)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pArray->nCapacity = nCapacity;
    Allocator_140539C10* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(Allocator_140539C10*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nCapacity * 0x20, 0x10);
}
