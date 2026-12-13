// 0x00000001400455C0  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_00000001400455C0_Allocator;
typedef void* (*sub_00000001400455C0_AllocFn)(sub_00000001400455C0_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_00000001400455C0_AllocatorVtbl
{
    void* pfnSlot0;
    sub_00000001400455C0_AllocFn pfnAlloc;   // 0x08
};
struct sub_00000001400455C0_Allocator
{
    sub_00000001400455C0_AllocatorVtbl* pVtbl;
};

sub_00000001400455C0_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415BE0E0();   // 0x00000001415BE0E0

extern void* g_0000000141E53600;   // 0x0000000141E53600
extern unsigned long long g_0000000141E53608;   // 0x0000000141E53608
extern unsigned long long g_0000000141E53610;   // 0x0000000141E53610

// 0x00000001400455C0
void sub_00000001400455C0()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_00000001400455C0_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_00000001400455C0_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141E53600 = pData;
    g_0000000141E53610 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141E53608 = 3;
    atexit(sub_00000001415BE0E0);
}
