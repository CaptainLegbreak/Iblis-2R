// 0x0000000140036940  dynamic initializer: a global string "Target" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140036940_Allocator;
typedef void* (*sub_0000000140036940_AllocFn)(sub_0000000140036940_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140036940_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140036940_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140036940_Allocator
{
    sub_0000000140036940_AllocatorVtbl* pVtbl;
};

struct Shared_1415B5060
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140036940_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415B5060();   // 0x00000001415B5060

extern Shared_1415B5060* g_0000000141E16A20;   // 0x0000000141E16A20

// 0x0000000140036940
void sub_0000000140036940()
{
    sub_0000000140036940_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_0000000140036940_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Shared_1415B5060* pData = (Shared_1415B5060*)pfnAlloc(pAllocator, 0x18 + 6 + 1, 0x10);
    pData->nLength = 6;
    pData->nCapacity = 6;
    pData->nRefCount = 1;
    g_0000000141E16A20 = pData;
    memcpy(g_0000000141E16A20->szText, "Target", 6);
    g_0000000141E16A20->szText[6] = 0;
    g_0000000141E16A20->nLength = 6;
    atexit(sub_00000001415B5060);
}
