// 0x00000001400381B0  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

#include <cstring>

#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_00000001400381B0_Allocator;
typedef void* (*sub_00000001400381B0_AllocFn)(sub_00000001400381B0_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_00000001400381B0_AllocatorVtbl
{
    void* pfnSlot0;
    sub_00000001400381B0_AllocFn pfnAlloc;   // 0x08
};
struct sub_00000001400381B0_Allocator
{
    sub_00000001400381B0_AllocatorVtbl* pVtbl;
};

sub_00000001400381B0_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_0000000141527790();   // 0x0000000141527790

extern void* g_0000000141D39C20;   // 0x0000000141D39C20
extern unsigned long long g_0000000141D39C28;   // 0x0000000141D39C28
extern unsigned long long g_0000000141D39C30;   // 0x0000000141D39C30

// 0x00000001400381B0
void sub_00000001400381B0()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_00000001400381B0_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_00000001400381B0_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141D39C20 = pData;
    g_0000000141D39C30 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141D39C28 = 3;
    atexit(sub_0000000141527790);
}
