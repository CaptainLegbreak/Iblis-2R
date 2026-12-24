// Releases the held block: clears its flag at 0x118, then frees it through the default allocator.
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Block_1408E6D00
{
    char unk0x000[0x118];
    bool bLive;   // 0x118
};

// 0x00000001408E6D00
void sub_00000001408E6D00(Block_1408E6D00** ppBlock)
{
    Block_1408E6D00* pBlock = *ppBlock;
    if (pBlock)
    {
        IAllocator* pAllocator = g_pAllocator;
        pBlock->bLive = false;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
            g_pAllocator = pAllocator;
        }
        pAllocator->Free(pBlock);
    }
}
