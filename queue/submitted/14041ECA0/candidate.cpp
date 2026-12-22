struct Allocator_14041ECA0;
typedef void* (*AllocFn_14041ECA0)(Allocator_14041ECA0* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_14041ECA0
{
    void* pfnSlot0;
    AllocFn_14041ECA0 pfnAlloc;             // 0x08
};
struct Allocator_14041ECA0
{
    AllocatorVtbl_14041ECA0* pVtbl;
};

Allocator_14041ECA0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give (as 0x14002CC70)

struct Entry_14041ECA0
{
    unsigned long long a[2];                // 0x00
};

struct Span_14041ECA0
{
    const Entry_14041ECA0* pData;           // 0x00
    unsigned long long nCount;              // 0x08
};

struct Array_14041ECA0
{
    Entry_14041ECA0* pData;                 // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage is not ours)

    Array_14041ECA0(const Span_14041ECA0& tFrom);
};

// Builds the array as a copy of the span's 16-byte entries, in storage from the arena allocator.
// 0x000000014041ECA0
Array_14041ECA0::Array_14041ECA0(const Span_14041ECA0& tFrom)
    : pData(nullptr), nSize(0), nCapacity(0)
{
    const Entry_14041ECA0* pEnd = tFrom.pData + tFrom.nCount;
    const Entry_14041ECA0* pSource = tFrom.pData;
    long long nCount = pEnd - pSource;
    Allocator_14041ECA0* pAllocator = sub_0000000140BB4BD0();
    AllocFn_14041ECA0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Entry_14041ECA0* pDest = (Entry_14041ECA0*)pfnAlloc(pAllocator, nCount * sizeof(Entry_14041ECA0), 0x10);
    pData = pDest;
    nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    for (; pSource != pEnd; ++pSource, ++pDest)
        *pDest = *pSource;
    nSize = nCount;
}
