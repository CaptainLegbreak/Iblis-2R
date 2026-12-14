// 0x0000000140037B00  dynamic initializer: a global string "intensity" built in memory from the default allocator
// (a reference-counted buffer: count, length, capacity, then the characters), released at exit.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140037B00_Allocator;
typedef void* (*sub_0000000140037B00_AllocFn)(sub_0000000140037B00_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140037B00_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140037B00_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140037B00_Allocator
{
    sub_0000000140037B00_AllocatorVtbl* pVtbl;
};

struct sub_0000000140037B00_StringData
{
    long nRefCount;                  // 0x00
    unsigned long long nLength;     // 0x08
    unsigned long long nCapacity;   // 0x10
    char szText[1];                 // 0x18
};

sub_0000000140037B00_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415B5A10();   // 0x00000001415B5A10

extern sub_0000000140037B00_StringData* g_0000000141E27058;   // 0x0000000141E27058
// iblis: differs the destructor's unit sees only the reference count; this unit builds the whole buffer

// 0x0000000140037B00
void sub_0000000140037B00()
{
    sub_0000000140037B00_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_0000000140037B00_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    sub_0000000140037B00_StringData* pData = (sub_0000000140037B00_StringData*)pfnAlloc(pAllocator, 0x18 + 9 + 1, 0x10);
    pData->nLength = 9;
    pData->nCapacity = 9;
    pData->nRefCount = 1;
    g_0000000141E27058 = pData;
    memcpy(g_0000000141E27058->szText, "intensity", 9);
    g_0000000141E27058->szText[9] = 0;
    g_0000000141E27058->nLength = 9;
    atexit(sub_00000001415B5A10);
}
