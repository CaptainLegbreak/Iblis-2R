struct Allocator_1404AF730;
struct AllocatorVtbl_1404AF730
{
    void* pSlot0;
    void* (*Alloc)(Allocator_1404AF730* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct Allocator_1404AF730
{
    AllocatorVtbl_1404AF730* pVtbl;
};
Allocator_1404AF730* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator is seen here through its raw vtable, because the retail code loads the slot into a register before the tail jump

struct Array_1404AF730
{
    void** pData;                               // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the capacity by half (at least to the requested count) and allocates storage for it.
// 0x00000001404AF730
void* sub_00000001404AF730(Array_1404AF730* pArray, unsigned long long nRequired)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pArray->nCapacity = nCapacity;
    Allocator_1404AF730* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(Allocator_1404AF730*, unsigned long long, unsigned long long) = pAllocator->pVtbl->Alloc;
    return pfnAlloc(pAllocator, nCapacity * sizeof(void*), 0x10);
}
