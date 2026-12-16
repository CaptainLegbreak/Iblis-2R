// 0x00000001400414D0  dynamic initializer: a global string "WarlockEffectValue" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_00000001400414D0_Allocator;
typedef void* (*sub_00000001400414D0_AllocFn)(sub_00000001400414D0_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_00000001400414D0_AllocatorVtbl
{
    void* pfnSlot0;
    sub_00000001400414D0_AllocFn pfnAlloc;   // 0x08
};
struct sub_00000001400414D0_Allocator
{
    sub_00000001400414D0_AllocatorVtbl* pVtbl;
};

struct sub_00000001400414D0_StringData
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_00000001400414D0_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415BBE80();   // 0x00000001415BBE80

extern sub_00000001400414D0_StringData* g_0000000141E4EE68;   // 0x0000000141E4EE68
// iblis: differs the destructor's unit sees only the reference count; this unit builds the whole buffer

// 0x00000001400414D0
void sub_00000001400414D0()
{
    sub_00000001400414D0_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_00000001400414D0_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    sub_00000001400414D0_StringData* pData = (sub_00000001400414D0_StringData*)pfnAlloc(pAllocator, 0x18 + 18 + 1, 0x10);
    pData->nLength = 18;
    pData->nCapacity = 18;
    pData->nRefCount = 1;
    g_0000000141E4EE68 = pData;
    memcpy(g_0000000141E4EE68->szText, "WarlockEffectValue", 18);
    g_0000000141E4EE68->szText[18] = 0;
    g_0000000141E4EE68->nLength = 18;
    atexit(sub_00000001415BBE80);
}
