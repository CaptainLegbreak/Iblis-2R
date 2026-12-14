// 0x0000000140036820  dynamic initializer: a global string "MissileSourceIsStatic" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140036820_Allocator;
typedef void* (*sub_0000000140036820_AllocFn)(sub_0000000140036820_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140036820_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140036820_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140036820_Allocator
{
    sub_0000000140036820_AllocatorVtbl* pVtbl;
};

struct Shared_1415B4FE0
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140036820_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415B4FE0();   // 0x00000001415B4FE0

extern Shared_1415B4FE0* g_0000000141E16A80;   // 0x0000000141E16A80

// 0x0000000140036820
void sub_0000000140036820()
{
    sub_0000000140036820_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_0000000140036820_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Shared_1415B4FE0* pData = (Shared_1415B4FE0*)pfnAlloc(pAllocator, 0x18 + 21 + 1, 0x10);
    pData->nLength = 21;
    pData->nCapacity = 21;
    pData->nRefCount = 1;
    g_0000000141E16A80 = pData;
    memcpy(g_0000000141E16A80->szText, "MissileSourceIsStatic", 21);
    g_0000000141E16A80->szText[21] = 0;
    g_0000000141E16A80->nLength = 21;
    atexit(sub_00000001415B4FE0);
}
