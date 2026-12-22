// lane 2r-7a4c (same shape as 0x140534FB0, on a global array)
struct Allocator_1401B4590;
struct AllocatorVtbl_1401B4590
{
    void* pSlot0;
    void* (*Alloc)(Allocator_1401B4590* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_1401B4590
{
    AllocatorVtbl_1401B4590* pVtbl;
};
Allocator_1401B4590* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is seen here through its raw vtable, because the retail code loads the slot into a register before the tail jump

// The capacity word of a global growable array; the top bit marks storage the array does not own.
struct Capacity_1401B4590
{
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};

static long long g_0000000141E14A00;   // 0x0000000141E14A00

// Grows the global array's capacity by half (at least to the requested count) and allocates that many 0x28-byte elements.
// 0x00000001401B4590
void* sub_00000001401B4590(void* pUnused, unsigned long long nRequired)
{
    Capacity_1401B4590* pCapacity = (Capacity_1401B4590*)&g_0000000141E14A00;
    unsigned long long nCapacity = (pCapacity->nCapacity >> 1) + pCapacity->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pCapacity->nCapacity = nCapacity;
    Allocator_1401B4590* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(Allocator_1401B4590*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nCapacity * 0x28, 0x10);
}
