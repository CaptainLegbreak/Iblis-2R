// Builds an owned array of 0x58-byte polymorphic records by copying a span of them into new storage of exactly their
// count.
#include <new>

struct IAllocator_415AEB00;
typedef void* (*AllocFn_140D1F390)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140D1F390
{
    void* pfnSlot0;
    AllocFn_140D1F390 pfnAlloc;             // 0x08
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_140D1F390* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

extern void* g_000000014179CD28[];   // 0x000000014179CD28
extern void* g_000000014179CDF8[];   // 0x000000014179CDF8

struct Record_140D1F390
{
    void** pVtbl;                           // 0x00
    bool b08;                               // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    bool b28;                               // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    bool b48;                               // 0x48
    int n4C;                                // 0x4C
    bool b50;                               // 0x50

    Record_140D1F390(const Record_140D1F390& other)
    {
        pVtbl = g_000000014179CD28;
        b08 = other.b08;
        p10 = other.p10;
        p18 = other.p18;
        p20 = other.p20;
        b28 = other.b28;
        p30 = other.p30;
        p38 = other.p38;
        pVtbl = g_000000014179CDF8;
        p40 = other.p40;
        b48 = other.b48;
        n4C = other.n4C;
        b50 = other.b50;
    }
};

struct Span_140D1F390
{
    const Record_140D1F390* pData;          // 0x00
    unsigned long long nCount;              // 0x08
};

struct Array_140D1F390
{
    Record_140D1F390* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_140D1F390(const Span_140D1F390& tSpan);
};

// 0x0000000140D1F390
Array_140D1F390::Array_140D1F390(const Span_140D1F390& tSpan)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    const Record_140D1F390* pFirst = tSpan.pData;
    const Record_140D1F390* pLast = pFirst + tSpan.nCount;
    long long nCount = pLast - pFirst;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocFn_140D1F390 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Record_140D1F390* pNew = (Record_140D1F390*)pfnAlloc(pAllocator, nCount * sizeof(Record_140D1F390), 16);
    pData = pNew;
    nCapacity = nCount;
    bNotOwned = 0;
    for (; pFirst != pLast; ++pNew, ++pFirst)
        new (pNew) Record_140D1F390(*pFirst);
    nSize = nCount;
}
