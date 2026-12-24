// 0x0000000140041420  dynamic initializer: a global string "WarlockEffectValue" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140041420_Allocator;
typedef void* (*sub_0000000140041420_AllocFn)(sub_0000000140041420_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140041420_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140041420_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140041420_Allocator
{
    sub_0000000140041420_AllocatorVtbl* pVtbl;
};

struct sub_0000000140041420_StringData
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140041420_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_000000014152D6E0();   // 0x000000014152D6E0

extern sub_0000000140041420_StringData* g_0000000141D5FBB8;   // 0x0000000141D5FBB8

// 0x0000000140041420
void sub_0000000140041420()
{
    sub_0000000140041420_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140041420_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    sub_0000000140041420_StringData* pData = (sub_0000000140041420_StringData*)pfnAlloc(pAllocator, 0x18 + 18 + 1, 0x10);
    pData->nLength = 18;
    pData->nCapacity = 18;
    pData->nRefCount = 1;
    g_0000000141D5FBB8 = pData;
    memcpy(g_0000000141D5FBB8->szText, "WarlockEffectValue", 18);
    g_0000000141D5FBB8->szText[18] = 0;
    g_0000000141D5FBB8->nLength = 18;
    atexit(sub_000000014152D6E0);
}
