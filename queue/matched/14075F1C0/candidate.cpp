struct IAllocator_415AEB00;
typedef void* (*sub_000000014002CC70_AllocFn)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_000000014002CC70_AllocatorVtbl
{
    void* pfnSlot0;
    sub_000000014002CC70_AllocFn pfnAlloc;   // 0x08
};
struct IAllocator_415AEB00
{
    sub_000000014002CC70_AllocatorVtbl* pVtbl;
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void* sub_0000000140B43480(void* pMemory, unsigned long long nSize);   // 0x0000000140B43480

extern IAllocator_415AEB00* g_0000000141C1BEE8;        // 0x0000000141C1BEE8
extern void* g_0000000141C1BEF0;                                  // 0x0000000141C1BEF0
extern unsigned long long g_0000000141C1BEF8;                     // 0x0000000141C1BEF8
extern void* g_0000000141C1BF00;                                  // 0x0000000141C1BF00

// An empty object whose constructor takes 50 MB (0x3200000) from the default allocator and sets a heap up in it.
struct HeapInit_14075F1C0
{
    HeapInit_14075F1C0()
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        g_0000000141C1BEE8 = pAllocator;
        sub_000000014002CC70_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        void* pMemory = pfnAlloc(pAllocator, 0x3200000, 0x10);
        g_0000000141C1BEF0 = pMemory;
        g_0000000141C1BEF8 = 0x3200000;
        g_0000000141C1BF00 = sub_0000000140B43480(pMemory, 0x3200000);
    }
};

// Sets the 50 MB heap up on first use (thread-safe static) and returns the static.
// 0x000000014075F1C0
HeapInit_14075F1C0* sub_000000014075F1C0()
{
    static HeapInit_14075F1C0 s_tHeap;
    return &s_tHeap;
}
