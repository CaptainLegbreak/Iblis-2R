// 0x0000000140036770  dynamic initializer: a global string "MissileSourceIsStatic" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140036770_Allocator;
typedef void* (*sub_0000000140036770_AllocFn)(sub_0000000140036770_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140036770_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140036770_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140036770_Allocator
{
    sub_0000000140036770_AllocatorVtbl* pVtbl;
};

struct Shared_141526860
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140036770_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_0000000141526860();   // 0x0000000141526860

extern Shared_141526860* g_0000000141D27800;   // 0x0000000141D27800

// 0x0000000140036770
void sub_0000000140036770()
{
    sub_0000000140036770_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140036770_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Shared_141526860* pData = (Shared_141526860*)pfnAlloc(pAllocator, 0x18 + 21 + 1, 0x10);
    pData->nLength = 21;
    pData->nCapacity = 21;
    pData->nRefCount = 1;
    g_0000000141D27800 = pData;
    memcpy(g_0000000141D27800->szText, "MissileSourceIsStatic", 21);
    g_0000000141D27800->szText[21] = 0;
    g_0000000141D27800->nLength = 21;
    atexit(sub_0000000141526860);
}
