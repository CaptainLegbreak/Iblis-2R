// 0x000000014002D090  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

#include <cstring>

#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_000000014002D090_Allocator;
typedef void* (*sub_000000014002D090_AllocFn)(sub_000000014002D090_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_000000014002D090_AllocatorVtbl
{
    void* pfnSlot0;
    sub_000000014002D090_AllocFn pfnAlloc;   // 0x08
};
struct sub_000000014002D090_Allocator
{
    sub_000000014002D090_AllocatorVtbl* pVtbl;
};

sub_000000014002D090_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_000000014151F590();   // 0x000000014151F590

extern void* g_0000000141D226D0;   // 0x0000000141D226D0
extern unsigned long long g_0000000141D226D8;   // 0x0000000141D226D8
extern unsigned long long g_0000000141D226E0;   // 0x0000000141D226E0

// 0x000000014002D090
void sub_000000014002D090()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_000000014002D090_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_000000014002D090_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141D226D0 = pData;
    g_0000000141D226E0 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141D226D8 = 3;
    atexit(sub_000000014151F590);
}
