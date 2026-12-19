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

extern sub_000000014002CC70_Allocator* g_0000000141D0B108;        // 0x0000000141D0B108
extern void* g_0000000141D0B110;                                  // 0x0000000141D0B110
extern unsigned long long g_0000000141D0B118;                     // 0x0000000141D0B118
extern void* g_0000000141D0B120;                                  // 0x0000000141D0B120

// An empty object whose constructor takes 50 MB (0x3200000) from the default allocator and sets a heap up in it.
struct HeapInit_1407D0100
{
    HeapInit_1407D0100()
    {
        sub_000000014002CC70_Allocator* pAllocator = sub_0000000140BB4BD0();
        g_0000000141D0B108 = pAllocator;
        sub_000000014002CC70_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        void* pMemory = pfnAlloc(pAllocator, 0x3200000, 0x10);
        g_0000000141D0B110 = pMemory;
        g_0000000141D0B118 = 0x3200000;
        g_0000000141D0B120 = sub_0000000140BBD790(pMemory, 0x3200000);
    }
};

// Sets the 50 MB heap up on first use (thread-safe static) and returns the static.
// 0x00000001407D0100
HeapInit_1407D0100* sub_00000001407D0100()
{
    static HeapInit_1407D0100 s_tHeap;
    return &s_tHeap;
}
