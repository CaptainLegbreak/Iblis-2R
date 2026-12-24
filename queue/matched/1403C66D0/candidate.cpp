struct Allocator_1403C66D0;
typedef void* (*AllocFn_1403C66D0)(Allocator_1403C66D0* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_1403C66D0
{
    void* pfnSlot0;
    AllocFn_1403C66D0 pfnAlloc;             // 0x08
};
struct Allocator_1403C66D0
{
    AllocatorVtbl_1403C66D0* pVtbl;
};

Allocator_1403C66D0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give (as 0x14002CC70)

struct Entry_1403C66D0
{
    unsigned long long a[2];                // 0x00
};

struct Span_1403C66D0
{
    const Entry_1403C66D0* pData;           // 0x00
    unsigned long long nCount;              // 0x08
};

struct Array_1403C66D0
{
    Entry_1403C66D0* pData;                 // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage is not ours)

    Array_1403C66D0(const Span_1403C66D0& tFrom);
};

// Builds the array as a copy of the span's 16-byte entries, in storage from the arena allocator.
// 0x00000001403C66D0
Array_1403C66D0::Array_1403C66D0(const Span_1403C66D0& tFrom)
    : pData(nullptr), nSize(0), nCapacity(0)
{
    const Entry_1403C66D0* pEnd = tFrom.pData + tFrom.nCount;
    const Entry_1403C66D0* pSource = tFrom.pData;
    long long nCount = pEnd - pSource;
    Allocator_1403C66D0* pAllocator = sub_0000000140B3AC60();
    AllocFn_1403C66D0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Entry_1403C66D0* pDest = (Entry_1403C66D0*)pfnAlloc(pAllocator, nCount * sizeof(Entry_1403C66D0), 0x10);
    pData = pDest;
    nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    for (; pSource != pEnd; ++pSource, ++pDest)
        *pDest = *pSource;
    nSize = nCount;
}
