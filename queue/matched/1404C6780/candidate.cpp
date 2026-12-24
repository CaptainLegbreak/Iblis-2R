// Grows an array's capacity by half (at least to nMin), keeping the top flag bit of the capacity word,
// and allocates the new storage of 24-byte elements from the default allocator.

struct Allocator_1404C6780;
typedef void* (*AllocFn_1404C6780)(Allocator_1404C6780* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_1404C6780
{
    void* pfnSlot0;
    AllocFn_1404C6780 pfnAlloc;   // 0x08
};
struct Allocator_1404C6780
{
    AllocatorVtbl_1404C6780* pVtbl;
};

Allocator_1404C6780* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

struct Element_1404C6780
{
    void* p00;
    void* p08;
    void* p10;
};

struct Array_1404C6780
{
    Element_1404C6780* pData;              // 0x00
    unsigned long long nSize;              // 0x08
    unsigned long long nCapacity : 63;     // 0x10
    unsigned long long bFlag : 1;
};

// 0x00000001404C6780
void* sub_00000001404C6780(Array_1404C6780* pArray, unsigned long long nMin)
{
    unsigned long long nNew = pArray->nCapacity / 2 + pArray->nCapacity;
    if (nNew < nMin)
        nNew = nMin;
    pArray->nCapacity = nNew;
    Allocator_1404C6780* pAllocator = sub_0000000140B3AC60();
    AllocFn_1404C6780 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    return pfnAlloc(pAllocator, nNew * sizeof(Element_1404C6780), 0x10);
}
