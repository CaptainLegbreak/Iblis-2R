// 0x00000001400366F0  dynamic initializer: a global string "MissileSourceClass" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_00000001400366F0_Allocator;
typedef void* (*sub_00000001400366F0_AllocFn)(sub_00000001400366F0_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_00000001400366F0_AllocatorVtbl
{
    void* pfnSlot0;
    sub_00000001400366F0_AllocFn pfnAlloc;   // 0x08
};
struct sub_00000001400366F0_Allocator
{
    sub_00000001400366F0_AllocatorVtbl* pVtbl;
};

struct SharedBlock
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_00000001400366F0_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_0000000141526820();   // 0x0000000141526820

extern SharedBlock* g_0000000141D27700;   // 0x0000000141D27700

// 0x00000001400366F0
void sub_00000001400366F0()
{
    sub_00000001400366F0_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_00000001400366F0_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    SharedBlock* pData = (SharedBlock*)pfnAlloc(pAllocator, 0x18 + 18 + 1, 0x10);
    pData->nLength = 18;
    pData->nCapacity = 18;
    pData->nRefCount = 1;
    g_0000000141D27700 = pData;
    memcpy(g_0000000141D27700->szText, "MissileSourceClass", 18);
    g_0000000141D27700->szText[18] = 0;
    g_0000000141D27700->nLength = 18;
    atexit(sub_0000000141526820);
}
