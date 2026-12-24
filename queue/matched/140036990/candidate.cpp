// 0x0000000140036990  dynamic initializer: a global string "MissileSize" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140036990_Allocator;
typedef void* (*sub_0000000140036990_AllocFn)(sub_0000000140036990_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140036990_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140036990_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140036990_Allocator
{
    sub_0000000140036990_AllocatorVtbl* pVtbl;
};

struct Shared_141526960
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140036990_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_0000000141526960();   // 0x0000000141526960

extern Shared_141526960* g_0000000141D27810;   // 0x0000000141D27810

// 0x0000000140036990
void sub_0000000140036990()
{
    sub_0000000140036990_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140036990_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Shared_141526960* pData = (Shared_141526960*)pfnAlloc(pAllocator, 0x18 + 11 + 1, 0x10);
    pData->nLength = 11;
    pData->nCapacity = 11;
    pData->nRefCount = 1;
    g_0000000141D27810 = pData;
    memcpy(g_0000000141D27810->szText, "MissileSize", 11);
    g_0000000141D27810->szText[11] = 0;
    g_0000000141D27810->nLength = 11;
    atexit(sub_0000000141526960);
}
