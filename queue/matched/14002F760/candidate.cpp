// 0x000000014002F760  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

#include <cstring>

#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_000000014002F760_Allocator;
typedef void* (*sub_000000014002F760_AllocFn)(sub_000000014002F760_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_000000014002F760_AllocatorVtbl
{
    void* pfnSlot0;
    sub_000000014002F760_AllocFn pfnAlloc;   // 0x08
};
struct sub_000000014002F760_Allocator
{
    sub_000000014002F760_AllocatorVtbl* pVtbl;
};

sub_000000014002F760_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_0000000141521570();   // 0x0000000141521570

extern void* g_0000000141D23090;   // 0x0000000141D23090
extern unsigned long long g_0000000141D23098;   // 0x0000000141D23098
extern unsigned long long g_0000000141D230A0;   // 0x0000000141D230A0

// 0x000000014002F760
void sub_000000014002F760()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_000000014002F760_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_000000014002F760_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141D23090 = pData;
    g_0000000141D230A0 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141D23098 = 3;
    atexit(sub_0000000141521570);
}
