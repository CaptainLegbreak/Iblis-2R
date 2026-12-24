// 0x0000000140036260  dynamic initializer: a global string "HighlightState" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140036260_Allocator;
typedef void* (*sub_0000000140036260_AllocFn)(sub_0000000140036260_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140036260_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140036260_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140036260_Allocator
{
    sub_0000000140036260_AllocatorVtbl* pVtbl;
};

struct sub_0000000140036260_StringData
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140036260_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415265E0();   // 0x00000001415265E0

extern sub_0000000140036260_StringData* g_0000000141D277E0;   // 0x0000000141D277E0

// 0x0000000140036260
void sub_0000000140036260()
{
    sub_0000000140036260_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140036260_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    sub_0000000140036260_StringData* pData = (sub_0000000140036260_StringData*)pfnAlloc(pAllocator, 0x18 + 14 + 1, 0x10);
    pData->nLength = 14;
    pData->nCapacity = 14;
    pData->nRefCount = 1;
    g_0000000141D277E0 = pData;
    memcpy(g_0000000141D277E0->szText, "HighlightState", 14);
    g_0000000141D277E0->szText[14] = 0;
    g_0000000141D277E0->nLength = 14;
    atexit(sub_00000001415265E0);
}
