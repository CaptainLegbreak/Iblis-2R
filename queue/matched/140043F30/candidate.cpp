// 0x0000000140043F30  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140043F30_Allocator;
typedef void* (*sub_0000000140043F30_AllocFn)(sub_0000000140043F30_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140043F30_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140043F30_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140043F30_Allocator
{
    sub_0000000140043F30_AllocatorVtbl* pVtbl;
};

sub_0000000140043F30_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415BD450();   // 0x00000001415BD450

extern void* g_0000000141E527C8;   // 0x0000000141E527C8
extern unsigned long long g_0000000141E527D0;   // 0x0000000141E527D0
extern unsigned long long g_0000000141E527D8;   // 0x0000000141E527D8

// 0x0000000140043F30
void sub_0000000140043F30()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_0000000140043F30_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_0000000140043F30_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141E527C8 = pData;
    g_0000000141E527D8 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141E527D0 = 3;
    atexit(sub_00000001415BD450);
}
