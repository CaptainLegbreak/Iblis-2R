// At exit: when the global buffer at 0x0000000141E4F8B0 is heap-backed, frees it through the allocator
// object at 0x0000000141D0CEA0 and clears the pointer.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern void** g_0000000141D0CEA0;          // 0x0000000141D0CEA0
extern void* g_0000000141E4F8B0;           // 0x0000000141E4F8B0
extern long long g_0000000141E4F8C0;       // 0x0000000141E4F8C0

// 0x00000001415BC710
void sub_00000001415BC710()
{
    if (g_0000000141E4F8C0 >= 0)
    {
        if (g_0000000141E4F8B0)
            reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Free(g_0000000141E4F8B0);
        g_0000000141E4F8B0 = 0;
    }
}
