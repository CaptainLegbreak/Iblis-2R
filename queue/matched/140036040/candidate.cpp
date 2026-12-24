// 0x0000000140036040  dynamic initializer: a global string "MonsterState" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140036040_Allocator;
typedef void* (*sub_0000000140036040_AllocFn)(sub_0000000140036040_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140036040_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140036040_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140036040_Allocator
{
    sub_0000000140036040_AllocatorVtbl* pVtbl;
};

struct sub_0000000140036040_StringData
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140036040_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415264E0();   // 0x00000001415264E0

extern sub_0000000140036040_StringData* g_0000000141D27790;   // 0x0000000141D27790

// 0x0000000140036040
void sub_0000000140036040()
{
    sub_0000000140036040_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140036040_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    sub_0000000140036040_StringData* pData = (sub_0000000140036040_StringData*)pfnAlloc(pAllocator, 0x18 + 12 + 1, 0x10);
    pData->nLength = 12;
    pData->nCapacity = 12;
    pData->nRefCount = 1;
    g_0000000141D27790 = pData;
    memcpy(g_0000000141D27790->szText, "MonsterState", 12);
    g_0000000141D27790->szText[12] = 0;
    g_0000000141D27790->nLength = 12;
    atexit(sub_00000001415264E0);
}
