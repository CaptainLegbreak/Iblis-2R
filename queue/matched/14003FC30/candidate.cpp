// 0x000000014003FC30  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

#include <cstring>

#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_000000014003FC30_Allocator;
typedef void* (*sub_000000014003FC30_AllocFn)(sub_000000014003FC30_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_000000014003FC30_AllocatorVtbl
{
    void* pfnSlot0;
    sub_000000014003FC30_AllocFn pfnAlloc;   // 0x08
};
struct sub_000000014003FC30_Allocator
{
    sub_000000014003FC30_AllocatorVtbl* pVtbl;
};

sub_000000014003FC30_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_000000014152C4F0();   // 0x000000014152C4F0

extern void* g_0000000141D5BE78;   // 0x0000000141D5BE78
extern unsigned long long g_0000000141D5BE80;   // 0x0000000141D5BE80
extern unsigned long long g_0000000141D5BE88;   // 0x0000000141D5BE88

// 0x000000014003FC30
void sub_000000014003FC30()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_000000014003FC30_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_000000014003FC30_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141D5BE78 = pData;
    g_0000000141D5BE88 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141D5BE80 = 3;
    atexit(sub_000000014152C4F0);
}
