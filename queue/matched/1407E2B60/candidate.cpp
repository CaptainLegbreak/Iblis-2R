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

inline void FreeIf_1407E2B60(void* const& rMemory)
{
    void* pMemory = rMemory;
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

struct Buffer_1407E29A0;
Buffer_1407E29A0* sub_00000001407E29A0(Buffer_1407E29A0* pBuffer);   // 0x00000001407E29A0
struct Block_1407E2A20;
Block_1407E2A20* sub_00000001407E2A20(Block_1407E2A20* pThis);   // 0x00000001407E2A20

struct Owner_1407E2B60
{
    Buffer_1407E29A0** ppBuffersBegin;  // 0x00
    Buffer_1407E29A0** ppBuffersEnd;    // 0x08
    Block_1407E2A20** ppBlocksBegin;    // 0x10
    Block_1407E2A20** ppBlocksEnd;      // 0x18
};

// Deletes every buffer and block the object lists, frees both lists and then the object itself.
// 0x00000001407E2B60
Owner_1407E2B60* sub_00000001407E2B60(Owner_1407E2B60* pThis)
{
    for (Buffer_1407E29A0** pp = pThis->ppBuffersBegin, **ppEnd = pThis->ppBuffersEnd; pp != ppEnd;)
    {
        Buffer_1407E29A0* pBuffer = *pp++;
        if (pBuffer)
            sub_00000001407E29A0(pBuffer);
    }
    FreeIf_1407E2B60((void* const&)pThis->ppBuffersBegin);
    for (Block_1407E2A20** pp = pThis->ppBlocksBegin, **ppEnd = pThis->ppBlocksEnd; pp != ppEnd;)
    {
        Block_1407E2A20* pBlock = *pp++;
        if (pBlock)
            sub_00000001407E2A20(pBlock);
    }
    FreeIf_1407E2B60((void* const&)pThis->ppBlocksBegin);
    GetAllocator()->Free(pThis);
    return pThis;
}
