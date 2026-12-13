// 0x000000014002CC70  dynamic initializer: a global array of three ints {6, 0x18, 0xE0}
// copied from an initializer list into memory from the default allocator, freed at exit.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_000000014002CC70_Allocator;
typedef void* (*sub_000000014002CC70_AllocFn)(sub_000000014002CC70_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_000000014002CC70_AllocatorVtbl
{
    void* pfnSlot0;
    sub_000000014002CC70_AllocFn pfnAlloc;   // 0x08
};
struct sub_000000014002CC70_Allocator
{
    sub_000000014002CC70_AllocatorVtbl* pVtbl;
};

sub_000000014002CC70_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415AD610();   // 0x00000001415AD610

extern void* g_0000000141E11450;   // 0x0000000141E11450
extern unsigned long long g_0000000141E11458;   // 0x0000000141E11458
extern unsigned long long g_0000000141E11460;   // 0x0000000141E11460

// 0x000000014002CC70
void sub_000000014002CC70()
{
    int aInit[3] = { 6, 0x18, 0xE0 };
    sub_000000014002CC70_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_000000014002CC70_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141E11450 = pData;
    g_0000000141E11460 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141E11458 = 3;
    atexit(sub_00000001415AD610);
}
