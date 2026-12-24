// 0x0000000140037C30  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

#include <cstring>

#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140037C30_Allocator;
typedef void* (*sub_0000000140037C30_AllocFn)(sub_0000000140037C30_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140037C30_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140037C30_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140037C30_Allocator
{
    sub_0000000140037C30_AllocatorVtbl* pVtbl;
};

sub_0000000140037C30_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415273F0();   // 0x00000001415273F0

extern void* g_0000000141D37E10;   // 0x0000000141D37E10
extern unsigned long long g_0000000141D37E18;   // 0x0000000141D37E18
extern unsigned long long g_0000000141D37E20;   // 0x0000000141D37E20

// 0x0000000140037C30
void sub_0000000140037C30()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_0000000140037C30_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140037C30_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141D37E10 = pData;
    g_0000000141D37E20 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141D37E18 = 3;
    atexit(sub_00000001415273F0);
}
