// 0x0000000140044350  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140044350_Allocator;
typedef void* (*sub_0000000140044350_AllocFn)(sub_0000000140044350_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140044350_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140044350_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140044350_Allocator
{
    sub_0000000140044350_AllocatorVtbl* pVtbl;
};

sub_0000000140044350_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415BD6F0();   // 0x00000001415BD6F0

extern void* g_0000000141E52D28;   // 0x0000000141E52D28
extern unsigned long long g_0000000141E52D30;   // 0x0000000141E52D30
extern unsigned long long g_0000000141E52D38;   // 0x0000000141E52D38

// 0x0000000140044350
void sub_0000000140044350()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_0000000140044350_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_0000000140044350_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141E52D28 = pData;
    g_0000000141E52D38 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141E52D30 = 3;
    atexit(sub_00000001415BD6F0);
}
