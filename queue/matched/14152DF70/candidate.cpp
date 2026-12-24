// At exit: when the global buffer at 0x0000000141D60600 is heap-backed, frees it through the allocator
// object at 0x0000000141C1DCD0 and clears the pointer.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern void** g_0000000141C1DCD0;          // 0x0000000141C1DCD0
extern void* g_0000000141D60600;           // 0x0000000141D60600
extern long long g_0000000141D60610;       // 0x0000000141D60610

// 0x000000014152DF70
void sub_000000014152DF70()
{
    if (g_0000000141D60610 >= 0)
    {
        if (g_0000000141D60600)
            reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Free(g_0000000141D60600);
        g_0000000141D60600 = 0;
    }
}
