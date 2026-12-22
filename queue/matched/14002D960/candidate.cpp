// 0x000000014002D430  dynamic initializer: a global array of 6 four-int entries
// copied from an initializer list into memory from the default allocator, freed at exit.

#include <cstring>

#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_000000014002D960_Allocator;
typedef void* (*sub_000000014002D960_AllocFn)(sub_000000014002D960_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_000000014002D960_AllocatorVtbl
{
    void* pfnSlot0;
    sub_000000014002D960_AllocFn pfnAlloc;   // 0x08
};
struct sub_000000014002D960_Allocator
{
    sub_000000014002D960_AllocatorVtbl* pVtbl;
};

sub_000000014002D960_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415AE320();   // 0x00000001415AE320

struct Range_00000001400A50B0 { int nBase; int nUnused; int nStep; int nStart; };
extern Range_00000001400A50B0* g_0000000141E119A8;   // 0x0000000141E119A8
extern unsigned long long g_0000000141E119B0;   // 0x0000000141E119B0
extern unsigned long long g_0000000141E119B8;   // 0x0000000141E119B8

// 0x000000014002D960
void sub_000000014002D960()
{
    Range_00000001400A50B0 aInit[6] = {
        { 216, 15, 6, 86 },
        { 144, 18, 4, 68 },
        { 72, 24, 3, 44 },
        { 30, 21, 2, 23 },
        { 8, 22, 1, 1 },
        { 0, 1, 8, 0 },
    };
    sub_000000014002D960_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_000000014002D960_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Range_00000001400A50B0* pData = (Range_00000001400A50B0*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141E119A8 = pData;
    g_0000000141E119B8 = 6;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141E119B0 = 6;
    atexit(sub_00000001415AE320);
}
