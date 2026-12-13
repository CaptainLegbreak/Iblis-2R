struct Allocator_1401048D0;
struct AllocatorVtbl_1401048D0
{
    void* pSlot0;
    void* (*Alloc)(Allocator_1401048D0* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_1401048D0
{
    AllocatorVtbl_1401048D0* pVtbl;
};
Allocator_1401048D0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is seen here through its raw vtable, because the retail code loads the slot into a register before the tail jump

struct Array_1401048D0
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the capacity by half (at least to the requested count) and allocates that many bytes.
// 0x00000001401048D0
void* sub_00000001401048D0(Array_1401048D0* pArray, unsigned long long nRequired)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pArray->nCapacity = nCapacity;
    Allocator_1401048D0* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(Allocator_1401048D0*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nCapacity, 0x10);
}
