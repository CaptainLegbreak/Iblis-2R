// 0x0000000140040200  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

#include <cstring>

#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140040200_Allocator;
typedef void* (*sub_0000000140040200_AllocFn)(sub_0000000140040200_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140040200_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140040200_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140040200_Allocator
{
    sub_0000000140040200_AllocatorVtbl* pVtbl;
};

sub_0000000140040200_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_000000014152C990();   // 0x000000014152C990

extern void* g_0000000141D5CC80;   // 0x0000000141D5CC80
extern unsigned long long g_0000000141D5CC88;   // 0x0000000141D5CC88
extern unsigned long long g_0000000141D5CC90;   // 0x0000000141D5CC90

// 0x0000000140040200
void sub_0000000140040200()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_0000000140040200_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140040200_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141D5CC80 = pData;
    g_0000000141D5CC90 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141D5CC88 = 3;
    atexit(sub_000000014152C990);
}
