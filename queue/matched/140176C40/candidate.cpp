// lane 2r-7a4c (same shape as 0x1404C6710, on a global array)
struct Allocator_140176C40;
struct AllocatorVtbl_140176C40
{
    void* pSlot0;
    void* (*Alloc)(Allocator_140176C40* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_140176C40
{
    AllocatorVtbl_140176C40* pVtbl;
};
Allocator_140176C40* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator is seen here through its raw vtable, because the retail code loads the slot into a register before the tail jump

// The capacity word of a global growable array; the top bit marks storage the array does not own.
struct Capacity_140176C40
{
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};

static long long g_0000000141D25780;   // 0x0000000141D25780

// Grows the global array's capacity by half (at least to the requested count) and allocates that many 0x28-byte elements.
// 0x0000000140176C40
void* sub_0000000140176C40(void* pUnused, unsigned long long nRequired)
{
    Capacity_140176C40* pCapacity = (Capacity_140176C40*)&g_0000000141D25780;
    unsigned long long nCapacity = (pCapacity->nCapacity >> 1) + pCapacity->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pCapacity->nCapacity = nCapacity;
    Allocator_140176C40* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(Allocator_140176C40*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nCapacity * 0x28, 0x10);
}
