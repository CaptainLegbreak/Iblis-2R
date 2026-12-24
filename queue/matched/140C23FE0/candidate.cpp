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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

struct sub_0000000140C23FE0_Owner
{
    char unk0x00[0x10];   // +0x00
    void* pMemory;        // +0x10
};

// 0x0000000140C23FE0
void sub_0000000140C23FE0(sub_0000000140C23FE0_Owner* pOwner)
{
    void* pMemory = pOwner->pMemory;
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    if (pMemory)
        pAllocator->Free(pMemory);
}
