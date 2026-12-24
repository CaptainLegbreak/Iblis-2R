// 0x0000000140042800  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

#include <cstring>

#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140042800_Allocator;
typedef void* (*sub_0000000140042800_AllocFn)(sub_0000000140042800_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140042800_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140042800_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140042800_Allocator
{
    sub_0000000140042800_AllocatorVtbl* pVtbl;
};

sub_0000000140042800_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_000000014152E1C0();   // 0x000000014152E1C0

extern void* g_0000000141D614F8;   // 0x0000000141D614F8
extern unsigned long long g_0000000141D61500;   // 0x0000000141D61500
extern unsigned long long g_0000000141D61508;   // 0x0000000141D61508

// 0x0000000140042800
void sub_0000000140042800()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_0000000140042800_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140042800_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141D614F8 = pData;
    g_0000000141D61508 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141D61500 = 3;
    atexit(sub_000000014152E1C0);
}
