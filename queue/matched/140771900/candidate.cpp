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

inline void FreeIf_140771900(void* const& rMemory)
{
    void* pMemory = rMemory;
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

struct Block_140771900
{
    void* unk00;
    void* pFirst;                       // 0x08
    void* unk10;
    void* pSecond;                      // 0x18
    void* unk20;
    void* pThird;                       // 0x28
};

// Frees the three blocks the object owns and then the object itself, through the default allocator.
// 0x0000000140771900
Block_140771900* sub_0000000140771900(Block_140771900* pThis)
{
    FreeIf_140771900(pThis->pFirst);
    FreeIf_140771900(pThis->pSecond);
    FreeIf_140771900(pThis->pThird);
    GetAllocator()->Free(pThis);
    return pThis;
}
