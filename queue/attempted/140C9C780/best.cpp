// Builds an owned array of 0x58-byte polymorphic records by copying a span of them into new storage of exactly their
// count.
#include <new>

struct IAllocator_415AEB00;
typedef void* (*AllocFn_140C9C780)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140C9C780
{
    void* pfnSlot0;
    AllocFn_140C9C780 pfnAlloc;             // 0x08
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_140C9C780* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

extern void* g_00000001416AF7B0[];   // 0x00000001416AF7B0
extern void* g_00000001416AF8C8[];   // 0x00000001416AF8C8

struct Record_140C9C780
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

    Record_140C9C780(const Record_140C9C780& other)
    {
        pVtbl = g_00000001416AF7B0;
        b08 = other.b08;
        p10 = other.p10;
        p18 = other.p18;
        p20 = other.p20;
        b28 = other.b28;
        p30 = other.p30;
        p38 = other.p38;
        pVtbl = g_00000001416AF8C8;
        p40 = other.p40;
        b48 = other.b48;
        n4C = other.n4C;
        b50 = other.b50;
    }
};

struct Span_140C9C780
{
    const Record_140C9C780* pData;          // 0x00
    unsigned long long nCount;              // 0x08
};

struct Array_140C9C780
{
    Record_140C9C780* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_140C9C780(const Span_140C9C780& tSpan);
};

// 0x0000000140C9C780
Array_140C9C780::Array_140C9C780(const Span_140C9C780& tSpan)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    const Record_140C9C780* pFirst = tSpan.pData;
    const Record_140C9C780* pLast = pFirst + tSpan.nCount;
    long long nCount = pLast - pFirst;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocFn_140C9C780 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Record_140C9C780* pNew = (Record_140C9C780*)pfnAlloc(pAllocator, nCount * sizeof(Record_140C9C780), 16);
    pData = pNew;
    nCapacity = nCount;
    bNotOwned = 0;
    for (; pFirst != pLast; ++pNew, ++pFirst)
        new (pNew) Record_140C9C780(*pFirst);
    nSize = nCount;
}
