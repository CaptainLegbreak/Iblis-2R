// 0x0000000140036B60  dynamic initializer: a global string "MissileWallShift" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140036B60_Allocator;
typedef void* (*sub_0000000140036B60_AllocFn)(sub_0000000140036B60_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140036B60_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140036B60_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140036B60_Allocator
{
    sub_0000000140036B60_AllocatorVtbl* pVtbl;
};

struct Shared_1415B5160
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140036B60_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415B5160();   // 0x00000001415B5160

extern Shared_1415B5160* g_0000000141E16A88;   // 0x0000000141E16A88

// 0x0000000140036B60
void sub_0000000140036B60()
{
    sub_0000000140036B60_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_0000000140036B60_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Shared_1415B5160* pData = (Shared_1415B5160*)pfnAlloc(pAllocator, 0x18 + 16 + 1, 0x10);
    pData->nLength = 16;
    pData->nCapacity = 16;
    pData->nRefCount = 1;
    g_0000000141E16A88 = pData;
    memcpy(g_0000000141E16A88->szText, "MissileWallShift", 16);
    g_0000000141E16A88->szText[16] = 0;
    g_0000000141E16A88->nLength = 16;
    atexit(sub_00000001415B5160);
}
