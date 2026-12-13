// 0x0000000140037B80  dynamic initializer: a global array of 3 int values
// copied from an initializer list into memory from the default allocator, freed at exit.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_0000000140037B80_Allocator;
typedef void* (*sub_0000000140037B80_AllocFn)(sub_0000000140037B80_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_0000000140037B80_AllocatorVtbl
{
    void* pfnSlot0;
    sub_0000000140037B80_AllocFn pfnAlloc;   // 0x08
};
struct sub_0000000140037B80_Allocator
{
    sub_0000000140037B80_AllocatorVtbl* pVtbl;
};

sub_0000000140037B80_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415B5A50();   // 0x00000001415B5A50

extern void* g_0000000141E27060;   // 0x0000000141E27060
extern unsigned long long g_0000000141E27068;   // 0x0000000141E27068
extern unsigned long long g_0000000141E27070;   // 0x0000000141E27070

// 0x0000000140037B80
void sub_0000000140037B80()
{
    int aInit[3] = { 0x6, 0x18, 0xE0 };
    sub_0000000140037B80_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_0000000140037B80_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    int* pData = (int*)pfnAlloc(pAllocator, sizeof(aInit), 0x10);
    g_0000000141E27060 = pData;
    g_0000000141E27070 = 3;
    memcpy(pData, aInit, sizeof(aInit));
    g_0000000141E27068 = 3;
    atexit(sub_00000001415B5A50);
}
