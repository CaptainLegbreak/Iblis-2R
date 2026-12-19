struct Allocator_14024FC60;
typedef void* (*AllocFn14024FC60)(Allocator_14024FC60* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl14024FC60
{
    void* pfnSlot0;
    AllocFn14024FC60 pfnAlloc;   // 0x08
};
struct Allocator_14024FC60
{
    AllocatorVtbl14024FC60* pVtbl;
};
Allocator_14024FC60* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

struct Element_14024D110
{
    int anData[17];
};

struct Array_14024D110
{
    Element_14024D110* pData;               // 0x00
    long long nCount;                       // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;

    // 0x000000014024D110
    void MoveTo(Element_14024D110* pTarget);
    void Reserve(unsigned long long nMinimum);
};

// Grows the array of 0x44-byte elements to at least nMinimum (by half again at a time): allocates the new block,
// moves the elements over, and marks the storage as owned.
// 0x000000014024FC60
void Array_14024D110::Reserve(unsigned long long nMinimum)
{
    if (nMinimum <= nCapacity)
        return;
    unsigned long long nNew = (nCapacity >> 1) + nCapacity;
    if (nNew < nMinimum)
        nNew = nMinimum;
    nCapacity = nNew;
    Allocator_14024FC60* pAllocator = sub_0000000140BB4BD0();
    AllocFn14024FC60 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Element_14024D110* pNew = (Element_14024D110*)pfnAlloc(pAllocator, nNew * sizeof(Element_14024D110), 0x10);
    MoveTo(pNew);
    bBorrowed = 0;
    pData = pNew;
}
