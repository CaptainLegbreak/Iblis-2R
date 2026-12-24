struct Allocator_14020A8C0;
typedef void* (*AllocFn14020A8C0)(Allocator_14020A8C0* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl14020A8C0
{
    void* pfnSlot0;
    AllocFn14020A8C0 pfnAlloc;   // 0x08
};
struct Allocator_14020A8C0
{
    AllocatorVtbl14020A8C0* pVtbl;
};
Allocator_14020A8C0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

struct Element_140207DC0
{
    int anData[17];
};

struct Array_140207DC0
{
    Element_140207DC0* pData;               // 0x00
    long long nCount;                       // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;

    // 0x0000000140207DC0
    void MoveTo(Element_140207DC0* pTarget);
    void Reserve(unsigned long long nMinimum);
};

// Grows the array of 0x44-byte elements to at least nMinimum (by half again at a time): allocates the new block,
// moves the elements over, and marks the storage as owned.
// 0x000000014020A8C0
void Array_140207DC0::Reserve(unsigned long long nMinimum)
{
    if (nMinimum <= nCapacity)
        return;
    unsigned long long nNew = (nCapacity >> 1) + nCapacity;
    if (nNew < nMinimum)
        nNew = nMinimum;
    nCapacity = nNew;
    Allocator_14020A8C0* pAllocator = sub_0000000140B3AC60();
    AllocFn14020A8C0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Element_140207DC0* pNew = (Element_140207DC0*)pfnAlloc(pAllocator, nNew * sizeof(Element_140207DC0), 0x10);
    MoveTo(pNew);
    bBorrowed = 0;
    pData = pNew;
}
