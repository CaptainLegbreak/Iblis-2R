// Frees an owned buffer through the default allocator (inlined).
struct DefaultAllocator
{
    const void* pVtbl;
};
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

struct sub_0000000140C9FAB0_Owner
{
    char unk0x00[0x10];   // +0x00
    void* pMemory;        // +0x10
};

// 0x0000000140C9FAB0
void sub_0000000140C9FAB0(sub_0000000140C9FAB0_Owner* pOwner)
{
    void* pMemory = pOwner->pMemory;
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    if (pMemory)
        pAllocator->Free(pMemory);
}
