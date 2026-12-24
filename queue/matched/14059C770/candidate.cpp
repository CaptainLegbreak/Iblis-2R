#include <string.h>

struct Allocator_14059C770;
typedef void* (*AllocFn_14059C770)(Allocator_14059C770* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_14059C770
{
    void* pfnSlot0;
    AllocFn_14059C770 pfnAlloc;             // 0x08
};
struct Allocator_14059C770
{
    AllocatorVtbl_14059C770* pVtbl;
};

Allocator_14059C770* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give (as 0x14002CC70)

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

// A string with 64 bytes of inline storage.
struct String64_14059C770
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x40];                     // 0x18

    String64_14059C770(const String64_14059C770& tFrom)
    {
        nCapacity = 0x800000000000000Full;
        pData = aBuffer;
        nSize = 0;
        *pData = 0;
        unsigned long long n = tFrom.nSize;
        const char* pText = tFrom.pData;
        nCapacity = 0x800000000000003Full;
        (reinterpret_cast<String_1400357E0*>(this))->reserve(n);
        if (n)
            memcpy(pData, pText, n);
        pData[n] = 0;
        nSize = n;
    }
};

#include <new>

struct Span_14059C770
{
    const String64_14059C770* pData;        // 0x00
    unsigned long long nCount;              // 0x08
};

struct Array_14059C770
{
    String64_14059C770* pData;              // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage is not ours)

    Array_14059C770(const Span_14059C770& tFrom);
};

// Builds the array as a copy of the span's strings, in storage from the arena allocator.
// 0x000000014059C770
Array_14059C770::Array_14059C770(const Span_14059C770& tFrom)
    : pData(nullptr), nSize(0), nCapacity(0)
{
    const String64_14059C770* pEnd = tFrom.pData + tFrom.nCount;
    const String64_14059C770* pSourceLocal = tFrom.pData;
    const String64_14059C770*& pSource = pSourceLocal;
    long long nCount = pEnd - pSource;
    Allocator_14059C770* pAllocator = sub_0000000140B3AC60();
    AllocFn_14059C770 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    String64_14059C770* pDest = (String64_14059C770*)pfnAlloc(pAllocator, nCount * sizeof(String64_14059C770), 0x10);
    pData = pDest;
    nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    for (pDest = pData; pSource != pEnd; ++pSource, ++pDest)
        new (pDest) String64_14059C770(*pSource);
    nSize = nCount;
}
