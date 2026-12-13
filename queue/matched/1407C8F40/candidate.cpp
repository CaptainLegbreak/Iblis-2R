struct sub_000000014002CC70_Allocator;
typedef void* (*sub_000000014002CC70_AllocFn)(sub_000000014002CC70_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_000000014002CC70_AllocatorVtbl
{
    void* pfnSlot0;
    sub_000000014002CC70_AllocFn pfnAlloc;   // 0x08
};
struct sub_000000014002CC70_Allocator
{
    sub_000000014002CC70_AllocatorVtbl* pVtbl;
};

sub_000000014002CC70_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void* sub_0000000140BBD790(void* pMemory, unsigned long long nSize);   // 0x0000000140BBD790

extern bool g_0000000141F6FE78;                                   // 0x0000000141F6FE78
extern sub_000000014002CC70_Allocator* g_0000000141D0B0D8;        // 0x0000000141D0B0D8
extern void* g_0000000141D0B0E0;                                  // 0x0000000141D0B0E0
extern unsigned long long g_0000000141D0B0E8;                     // 0x0000000141D0B0E8
extern void* g_0000000141D0B0F0;                                  // 0x0000000141D0B0F0

struct Object_1407C8F40;

// On first use, takes 40 MB (0x2800000) from the default allocator and sets a heap up in it; returns the object.
// 0x00000001407C8F40
Object_1407C8F40* sub_00000001407C8F40(Object_1407C8F40* pThis)
{
    if (!g_0000000141F6FE78)
    {
        sub_000000014002CC70_Allocator* pAllocator = sub_0000000140BB4BD0();
        g_0000000141D0B0D8 = pAllocator;
        sub_000000014002CC70_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        void* pMemory = pfnAlloc(pAllocator, 0x2800000, 0x10);
        g_0000000141D0B0E0 = pMemory;
        g_0000000141D0B0E8 = 0x2800000;
        g_0000000141D0B0F0 = sub_0000000140BBD790(pMemory, 0x2800000);
        g_0000000141F6FE78 = true;
    }
    return pThis;
}
