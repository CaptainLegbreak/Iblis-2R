struct Allocator_140086020;
typedef void* (*AllocFn_140086020)(Allocator_140086020* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140086020
{
    void* pfnSlot0;
    AllocFn_140086020 pfnAlloc;             // 0x08
};
struct Allocator_140086020
{
    AllocatorVtbl_140086020* pVtbl;
};

Allocator_140086020* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

struct Array_140086020
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};

// Grows the capacity by half (at least to nRequired) and allocates a 16-byte-element block of that size.
// 0x0000000140086020
void* sub_0000000140086020(Array_140086020* pThis, unsigned long long nRequired)
{
    unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    Allocator_140086020* pAllocator = sub_0000000140BB4BD0();
    AllocFn_140086020 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    return pfnAlloc(pAllocator, nCapacity * 16, 16);
}
