// 0x0000000140036290  dynamic initializer: a global string "DeathState" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140036290_Allocator;
typedef void* (*sub_0000000140036290_AllocFn)(sub_0000000140036290_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140036290_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140036290_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140036290_Allocator
{
    sub_0000000140036290_AllocatorVtbl* pVtbl;
};

struct sub_0000000140036290_StringData
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140036290_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415B4D20();   // 0x00000001415B4D20

extern sub_0000000140036290_StringData* g_0000000141E16970;   // 0x0000000141E16970
// iblis: differs the destructor's unit sees only the reference count; this unit builds the whole buffer

// 0x0000000140036290
void sub_0000000140036290()
{
    sub_0000000140036290_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_0000000140036290_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    sub_0000000140036290_StringData* pData = (sub_0000000140036290_StringData*)pfnAlloc(pAllocator, 0x18 + 10 + 1, 0x10);
    pData->nLength = 10;
    pData->nCapacity = 10;
    pData->nRefCount = 1;
    g_0000000141E16970 = pData;
    memcpy(g_0000000141E16970->szText, "DeathState", 10);
    g_0000000141E16970->szText[10] = 0;
    g_0000000141E16970->nLength = 10;
    atexit(sub_00000001415B4D20);
}
