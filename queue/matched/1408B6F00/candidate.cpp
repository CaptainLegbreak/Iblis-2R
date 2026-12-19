struct Allocator_1408B6F00;
typedef void* (*AllocFn_1408B6F00)(Allocator_1408B6F00* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_1408B6F00
{
    void* pfnSlot0;
    AllocFn_1408B6F00 pfnAlloc;             // 0x08
};
struct Allocator_1408B6F00
{
    AllocatorVtbl_1408B6F00* pVtbl;
};

Allocator_1408B6F00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give (as 0x14002CC70)

struct Entry_1408B6F00
{
    unsigned long long a[4];                // 0x00
};

struct Span_1408B6F00
{
    const Entry_1408B6F00* pData;           // 0x00
    unsigned long long nCount;              // 0x08
};

struct Array_1408B6F00
{
    Entry_1408B6F00* pData;                 // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage is not ours)

    Array_1408B6F00(const Span_1408B6F00& tFrom);
};

// Builds the array as a copy of the span's 32-byte entries, in storage from the arena allocator.
// 0x00000001408B6F00
Array_1408B6F00::Array_1408B6F00(const Span_1408B6F00& tFrom)
    : pData(nullptr), nSize(0), nCapacity(0)
{
    const Entry_1408B6F00* pEnd = tFrom.pData + tFrom.nCount;
    const Entry_1408B6F00* pSource = tFrom.pData;
    long long nCount = pEnd - pSource;
    Allocator_1408B6F00* pAllocator = sub_0000000140BB4BD0();
    AllocFn_1408B6F00 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Entry_1408B6F00* pDest = (Entry_1408B6F00*)pfnAlloc(pAllocator, nCount * sizeof(Entry_1408B6F00), 0x10);
    pData = pDest;
    nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    for (; pSource != pEnd; ++pSource, ++pDest)
        *pDest = *pSource;
    nSize = nCount;
}
