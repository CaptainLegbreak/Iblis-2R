// 0x0000000140036CB0  dynamic initializer: a global string "MonsterSize" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140036CB0_Allocator;
typedef void* (*sub_0000000140036CB0_AllocFn)(sub_0000000140036CB0_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140036CB0_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140036CB0_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140036CB0_Allocator
{
    sub_0000000140036CB0_AllocatorVtbl* pVtbl;
};

struct sub_0000000140036CB0_StringData
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140036CB0_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_0000000141526AE0();   // 0x0000000141526AE0

extern long* g_0000000141D27798;   // 0x0000000141D27798

// 0x0000000140036CB0
void sub_0000000140036CB0()
{
    sub_0000000140036CB0_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_0000000140036CB0_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    sub_0000000140036CB0_StringData* pData = (sub_0000000140036CB0_StringData*)pfnAlloc(pAllocator, 0x18 + 11 + 1, 0x10);
    pData->nLength = 11;
    pData->nCapacity = 11;
    pData->nRefCount = 1;
    g_0000000141D27798 = (long*)pData;
    memcpy(((sub_0000000140036CB0_StringData*)g_0000000141D27798)->szText, "MonsterSize", 11);
    ((sub_0000000140036CB0_StringData*)g_0000000141D27798)->szText[11] = 0;
    ((sub_0000000140036CB0_StringData*)g_0000000141D27798)->nLength = 11;
    atexit(sub_0000000141526AE0);
}
