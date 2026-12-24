// 0x0000000140036910  dynamic initializer: a global string "MissileColor" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140036910_Allocator;
typedef void* (*sub_0000000140036910_AllocFn)(sub_0000000140036910_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140036910_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140036910_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140036910_Allocator
{
    sub_0000000140036910_AllocatorVtbl* pVtbl;
};

struct Shared_141526920
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140036910_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_0000000141526920();   // 0x0000000141526920

extern Shared_141526920* g_0000000141D27780;   // 0x0000000141D27780

// 0x0000000140036910
void sub_0000000140036910()
{
    sub_0000000140036910_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140036910_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Shared_141526920* pData = (Shared_141526920*)pfnAlloc(pAllocator, 0x18 + 12 + 1, 0x10);
    pData->nLength = 12;
    pData->nCapacity = 12;
    pData->nRefCount = 1;
    g_0000000141D27780 = pData;
    memcpy(g_0000000141D27780->szText, "MissileColor", 12);
    g_0000000141D27780->szText[12] = 0;
    g_0000000141D27780->nLength = 12;
    atexit(sub_0000000141526920);
}
