// 0x0000000140037480  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

#include <cstring>

#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140037480_Allocator;
typedef void* (*sub_0000000140037480_AllocFn)(sub_0000000140037480_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140037480_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140037480_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140037480_Allocator
{
    sub_0000000140037480_AllocatorVtbl* pVtbl;
};

sub_0000000140037480_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415270C0();   // 0x00000001415270C0

extern void* g_0000000141D37888;   // 0x0000000141D37888
extern unsigned long long g_0000000141D37890;   // 0x0000000141D37890
extern unsigned long long g_0000000141D37898;   // 0x0000000141D37898

// 0x0000000140037480
void sub_0000000140037480()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_0000000140037480_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140037480_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141D37888 = pData;
    g_0000000141D37898 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141D37890 = 3;
    atexit(sub_00000001415270C0);
}
