struct Allocator_140845A80;
typedef void* (*AllocFn_140845A80)(Allocator_140845A80* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140845A80
{
    void* pfnSlot0;
    AllocFn_140845A80 pfnAlloc;             // 0x08
};
struct Allocator_140845A80
{
    AllocatorVtbl_140845A80* pVtbl;
};

Allocator_140845A80* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give (as 0x14002CC70)

struct Entry_140845A80
{
    unsigned long long a[4];                // 0x00
};

struct Span_140845A80
{
    const Entry_140845A80* pData;           // 0x00
    unsigned long long nCount;              // 0x08
};

struct Array_140845A80
{
    Entry_140845A80* pData;                 // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage is not ours)

    Array_140845A80(const Span_140845A80& tFrom);
};

// Builds the array as a copy of the span's 32-byte entries, in storage from the arena allocator.
// 0x0000000140845A80
Array_140845A80::Array_140845A80(const Span_140845A80& tFrom)
    : pData(nullptr), nSize(0), nCapacity(0)
{
    const Entry_140845A80* pEnd = tFrom.pData + tFrom.nCount;
    const Entry_140845A80* pSource = tFrom.pData;
    long long nCount = pEnd - pSource;
    Allocator_140845A80* pAllocator = sub_0000000140B3AC60();
    AllocFn_140845A80 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Entry_140845A80* pDest = (Entry_140845A80*)pfnAlloc(pAllocator, nCount * sizeof(Entry_140845A80), 0x10);
    pData = pDest;
    nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    for (; pSource != pEnd; ++pSource, ++pDest)
        *pDest = *pSource;
    nSize = nCount;
}
