// 0x0000000140035F30  dynamic initializer: a global string "MissileSlowFactor" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140035F30_Allocator;
typedef void* (*sub_0000000140035F30_AllocFn)(sub_0000000140035F30_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140035F30_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140035F30_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140035F30_Allocator
{
    sub_0000000140035F30_AllocatorVtbl* pVtbl;
};

struct sub_0000000140035F30_StringData
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140035F30_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_0000000141526460();   // 0x0000000141526460

extern sub_0000000140035F30_StringData* g_0000000141D277F8;   // 0x0000000141D277F8

// 0x0000000140035F30
void sub_0000000140035F30()
{
    sub_0000000140035F30_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140035F30_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    sub_0000000140035F30_StringData* pData = (sub_0000000140035F30_StringData*)pfnAlloc(pAllocator, 0x18 + 17 + 1, 0x10);
    pData->nLength = 17;
    pData->nCapacity = 17;
    pData->nRefCount = 1;
    g_0000000141D277F8 = pData;
    memcpy(g_0000000141D277F8->szText, "MissileSlowFactor", 17);
    g_0000000141D277F8->szText[17] = 0;
    g_0000000141D277F8->nLength = 17;
    atexit(sub_0000000141526460);
}
