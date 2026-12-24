struct Allocator_1400E8220;
struct AllocatorVtbl_1400E8220
{
    void* pSlot0;
    void* (*Alloc)(Allocator_1400E8220* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_1400E8220
{
    AllocatorVtbl_1400E8220* pVtbl;
};
Allocator_1400E8220* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator is seen here through its raw vtable, because the retail code loads the slot into a register before the tail jump

struct Array_1400E8220
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the capacity by half (at least to the requested count) and allocates that many bytes.
// 0x00000001400E8220
void* sub_00000001400E8220(Array_1400E8220* pArray, unsigned long long nRequired)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pArray->nCapacity = nCapacity;
    Allocator_1400E8220* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(Allocator_1400E8220*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nCapacity, 0x10);
}
