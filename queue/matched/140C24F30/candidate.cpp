// Waits until the worker's busy count drops to zero, then shuts the module down and frees its buffer.

struct Allocator_0000000140C24F30;

struct AllocatorVtbl_0000000140C24F30
{
    void* aSlots[4];
    void (*Free)(Allocator_0000000140C24F30* pThis, void* pMemory);
};

struct Allocator_0000000140C24F30
{
    const AllocatorVtbl_0000000140C24F30* pVtbl;
};

struct List_0000000140C281F0
{
    void* pUnknown00;
    int nBusy;
};

extern List_0000000140C281F0 g_0000000141E69C30;   // 0x0000000141E69C30
extern void* g_0000000141E69C40;   // 0x0000000141E69C40
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Node_0000000140C281F0;
void Worker_0000000140C24F30_Wait(List_0000000140C281F0* pCache, Node_0000000140C281F0* pEntry);   // 0x0000000140C28110
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

// 0x0000000140C24F30
void sub_0000000140C24F30()
{
    while (g_0000000141E69C30.nBusy != 0)
        Worker_0000000140C24F30_Wait(&g_0000000141E69C30, 0);
    if (g_0000000141E69C40)
    {
        sub_000000014075F1C0();
        if (g_0000000141E69C40)
            {
            Allocator_0000000140C24F30* pAllocator = reinterpret_cast<Allocator_0000000140C24F30*>((char*)&allocator);
            pAllocator->pVtbl->Free(pAllocator, g_0000000141E69C40);
        }
        g_0000000141E69C40 = 0;
    }
}
