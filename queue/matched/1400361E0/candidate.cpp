// 0x00000001400361E0  dynamic initializer: a global string "DeathState" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_00000001400361E0_Allocator;
typedef void* (*sub_00000001400361E0_AllocFn)(sub_00000001400361E0_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_00000001400361E0_AllocatorVtbl
{
    void* pfnSlot0;
    sub_00000001400361E0_AllocFn pfnAlloc;   // 0x08
};
struct sub_00000001400361E0_Allocator
{
    sub_00000001400361E0_AllocatorVtbl* pVtbl;
};

struct sub_00000001400361E0_StringData
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_00000001400361E0_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415265A0();   // 0x00000001415265A0

extern sub_00000001400361E0_StringData* g_0000000141D276F0;   // 0x0000000141D276F0

// 0x00000001400361E0
void sub_00000001400361E0()
{
    sub_00000001400361E0_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_00000001400361E0_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    sub_00000001400361E0_StringData* pData = (sub_00000001400361E0_StringData*)pfnAlloc(pAllocator, 0x18 + 10 + 1, 0x10);
    pData->nLength = 10;
    pData->nCapacity = 10;
    pData->nRefCount = 1;
    g_0000000141D276F0 = pData;
    memcpy(g_0000000141D276F0->szText, "DeathState", 10);
    g_0000000141D276F0->szText[10] = 0;
    g_0000000141D276F0->nLength = 10;
    atexit(sub_00000001415265A0);
}
