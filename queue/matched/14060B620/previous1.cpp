#include <string.h>

struct Allocator_14060B620;
typedef void* (*AllocFn_14060B620)(Allocator_14060B620* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_14060B620
{
    void* pfnSlot0;
    AllocFn_14060B620 pfnAlloc;             // 0x08
};
struct Allocator_14060B620
{
    AllocatorVtbl_14060B620* pVtbl;
};

Allocator_14060B620* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give (as 0x14002CC70)

struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

// A string with 64 bytes of inline storage.
struct String64_14060B620
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x40];                     // 0x18

    String64_14060B620(const String64_14060B620& tFrom)
    {
        nCapacity = 0x800000000000000Full;
        pData = aBuffer;
        nSize = 0;
        *pData = 0;
        unsigned long long n = tFrom.nSize;
        const char* pText = tFrom.pData;
        nCapacity = 0x800000000000003Full;
        sub_000000014005CEC0(reinterpret_cast<String_140035890*>(this), n);
        if (n)
            memcpy(pData, pText, n);
        pData[n] = 0;
        nSize = n;
    }
};

#include <new>

struct Span_14060B620
{
    const String64_14060B620* pData;        // 0x00
    unsigned long long nCount;              // 0x08
};

struct Array_14060B620
{
    String64_14060B620* pData;              // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage is not ours)

    Array_14060B620(const Span_14060B620& tFrom);
};

// Builds the array as a copy of the span's strings, in storage from the arena allocator.
// 0x000000014060B620
Array_14060B620::Array_14060B620(const Span_14060B620& tFrom)
    : pData(nullptr), nSize(0), nCapacity(0)
{
    const String64_14060B620* pEnd = tFrom.pData + tFrom.nCount;
    const String64_14060B620* pSourceLocal = tFrom.pData;
    const String64_14060B620*& pSource = pSourceLocal;
    long long nCount = pEnd - pSource;
    Allocator_14060B620* pAllocator = sub_0000000140BB4BD0();
    AllocFn_14060B620 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    String64_14060B620* pDest = (String64_14060B620*)pfnAlloc(pAllocator, nCount * sizeof(String64_14060B620), 0x10);
    pData = pDest;
    nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    for (pDest = pData; pSource != pEnd; ++pSource, ++pDest)
        new (pDest) String64_14060B620(*pSource);
    nSize = nCount;
}
