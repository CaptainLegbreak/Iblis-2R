// 0x000000014053E0A0  lane 2r-djd1 (same shape as 0x1401048D0)
struct Allocator_14053E0A0;
struct AllocatorVtbl_14053E0A0
{
    void* pSlot0;
    void* (*Alloc)(Allocator_14053E0A0* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_14053E0A0
{
    AllocatorVtbl_14053E0A0* pVtbl;
};
Allocator_14053E0A0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is seen here through its raw vtable, because the retail code loads the slot into a register before the tail jump

struct Array_14053E0A0
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the capacity by half (at least to the requested count) and allocates that many 0x40-byte elements.
// 0x000000014053E0A0
void* sub_000000014053E0A0(Array_14053E0A0* pArray, unsigned long long nRequired)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pArray->nCapacity = nCapacity;
    Allocator_14053E0A0* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(Allocator_14053E0A0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nCapacity * 0x40, 0x10);
}
