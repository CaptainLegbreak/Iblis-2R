// Waits until the worker's busy count drops to zero, then shuts the module down and frees its buffer.

struct Allocator_0000000140CA0A40;

struct AllocatorVtbl_0000000140CA0A40
{
    void* aSlots[4];
    void (*Free)(Allocator_0000000140CA0A40* pThis, void* pMemory);
};

struct Allocator_0000000140CA0A40
{
    const AllocatorVtbl_0000000140CA0A40* pVtbl;
};

struct Worker_0000000140CA0A40
{
    void* pUnknown00;
    int nBusy;
};

extern Worker_0000000140CA0A40 g_0000000141F58EA0;   // 0x0000000141F58EA0
extern void* g_0000000141F58EB0;   // 0x0000000141F58EB0
extern char g_0000000141D0B100[];   // 0x0000000141D0B100

void Worker_0000000140CA0A40_Wait(Worker_0000000140CA0A40* pWorker, int nArg); // 0x0000000140CA3C20
void sub_00000001407D0100(); // 0x00000001407D0100

// 0x0000000140CA0A40
void sub_0000000140CA0A40()
{
    while (g_0000000141F58EA0.nBusy != 0)
        Worker_0000000140CA0A40_Wait(&g_0000000141F58EA0, 0);
    if (g_0000000141F58EB0)
    {
        sub_00000001407D0100();
        if (g_0000000141F58EB0)
            {
            Allocator_0000000140CA0A40* pAllocator = reinterpret_cast<Allocator_0000000140CA0A40*>(g_0000000141D0B100);
            pAllocator->pVtbl->Free(pAllocator, g_0000000141F58EB0);
        }
        g_0000000141F58EB0 = 0;
    }
}
