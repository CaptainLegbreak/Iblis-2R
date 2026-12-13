// 0x0000000140534FB0  lane 2r-djd1 (same shape as 0x1401048D0)
struct Allocator_140534FB0;
struct AllocatorVtbl_140534FB0
{
    void* pSlot0;
    void* (*Alloc)(Allocator_140534FB0* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_140534FB0
{
    AllocatorVtbl_140534FB0* pVtbl;
};
Allocator_140534FB0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is seen here through its raw vtable, because the retail code loads the slot into a register before the tail jump

struct Array_140534FB0
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the capacity by half (at least to the requested count) and allocates that many 0x2b0-byte elements.
// 0x0000000140534FB0
void* sub_0000000140534FB0(Array_140534FB0* pArray, unsigned long long nRequired)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pArray->nCapacity = nCapacity;
    Allocator_140534FB0* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(Allocator_140534FB0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nCapacity * 0x2b0, 0x10);
}
