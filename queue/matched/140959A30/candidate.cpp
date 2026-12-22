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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Block_140959A30
{
    char unk0x000[0x118];
    bool bLive;   // 0x118
};

// 0x0000000140959A30
void sub_0000000140959A30(Block_140959A30** ppBlock)
{
    Block_140959A30* pBlock = *ppBlock;
    if (pBlock)
    {
        IAllocator* pAllocator = g_pAllocator;
        pBlock->bLive = false;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_0000000141788AB8;
            pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
            g_pAllocator = pAllocator;
        }
        pAllocator->Free(pBlock);
    }
}
