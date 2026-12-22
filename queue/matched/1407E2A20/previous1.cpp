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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

inline void FreeIf_1407E2A20(void* const& rMemory)
{
    void* pMemory = rMemory;
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

struct Block_1407E2A20
{
    void* unk00;
    void* pFirst;                       // 0x08
    void* unk10;
    void* pSecond;                      // 0x18
    void* unk20;
    void* pThird;                       // 0x28
};

// Frees the three blocks the object owns and then the object itself, through the default allocator.
// 0x00000001407E2A20
Block_1407E2A20* sub_00000001407E2A20(Block_1407E2A20* pThis)
{
    FreeIf_1407E2A20(pThis->pFirst);
    FreeIf_1407E2A20(pThis->pSecond);
    FreeIf_1407E2A20(pThis->pThird);
    GetAllocator()->Free(pThis);
    return pThis;
}
