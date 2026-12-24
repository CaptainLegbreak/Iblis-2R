// 0x0000000140041A40  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

#include <cstring>

#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140041A40_Allocator;
typedef void* (*sub_0000000140041A40_AllocFn)(sub_0000000140041A40_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140041A40_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140041A40_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140041A40_Allocator
{
    sub_0000000140041A40_AllocatorVtbl* pVtbl;
};

sub_0000000140041A40_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_000000014152D970();   // 0x000000014152D970

extern void* g_0000000141D5FD08;   // 0x0000000141D5FD08
extern unsigned long long g_0000000141D5FD10;   // 0x0000000141D5FD10
extern unsigned long long g_0000000141D5FD18;   // 0x0000000141D5FD18

// 0x0000000140041A40
void sub_0000000140041A40()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_0000000140041A40_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140041A40_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141D5FD08 = pData;
    g_0000000141D5FD18 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141D5FD10 = 3;
    atexit(sub_000000014152D970);
}
