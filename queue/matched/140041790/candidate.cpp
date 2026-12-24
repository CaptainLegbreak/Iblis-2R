// 0x0000000140041790  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

#include <cstring>

#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140041790_Allocator;
typedef void* (*sub_0000000140041790_AllocFn)(sub_0000000140041790_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140041790_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140041790_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140041790_Allocator
{
    sub_0000000140041790_AllocatorVtbl* pVtbl;
};

sub_0000000140041790_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_000000014152D880();   // 0x000000014152D880

extern void* g_0000000141D5FCC0;   // 0x0000000141D5FCC0
extern unsigned long long g_0000000141D5FCC8;   // 0x0000000141D5FCC8
extern unsigned long long g_0000000141D5FCD0;   // 0x0000000141D5FCD0

// 0x0000000140041790
void sub_0000000140041790()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_0000000140041790_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140041790_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141D5FCC0 = pData;
    g_0000000141D5FCD0 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141D5FCC8 = 3;
    atexit(sub_000000014152D880);
}
