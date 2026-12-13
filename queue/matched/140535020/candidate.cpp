// Grows an array's capacity by half (at least to nMin), keeping the top flag bit of the capacity word,
// and allocates the new storage of 24-byte elements from the default allocator.

struct Allocator_140535020;
typedef void* (*AllocFn_140535020)(Allocator_140535020* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140535020
{
    void* pfnSlot0;
    AllocFn_140535020 pfnAlloc;   // 0x08
};
struct Allocator_140535020
{
    AllocatorVtbl_140535020* pVtbl;
};

Allocator_140535020* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

struct Element_140535020
{
    void* p00;
    void* p08;
    void* p10;
};

struct Array_140535020
{
    Element_140535020* pData;              // 0x00
    unsigned long long nSize;              // 0x08
    unsigned long long nCapacity : 63;     // 0x10
    unsigned long long bFlag : 1;
};

// 0x0000000140535020
void* sub_0000000140535020(Array_140535020* pArray, unsigned long long nMin)
{
    unsigned long long nNew = pArray->nCapacity / 2 + pArray->nCapacity;
    if (nNew < nMin)
        nNew = nMin;
    pArray->nCapacity = nNew;
    Allocator_140535020* pAllocator = sub_0000000140BB4BD0();
    AllocFn_140535020 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    return pfnAlloc(pAllocator, nNew * sizeof(Element_140535020), 0x10);
}
